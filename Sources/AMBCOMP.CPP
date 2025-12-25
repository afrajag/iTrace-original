/* Copyright (c) 1991 Regents of the University of California */

/*
 * Routines to compute "ambient" values using Monte Carlo
 */

#include "tipi.h"
#include  "ambient.h"
#include "itrproto.h"
#include "vettori.h"

typedef struct {
        short  t, p;            /* theta, phi indices */
        Tipocolore  v;               /* value sum */
        DBL  r;               /* 1/distance sum */
        DBL  k;               /* variance for this division */
        int  n;                 /* number of subsamples */
}  AMBSAMP;             /* ambient sample division */

typedef struct {
        Vettore  ux, uy, uz;      /* x, y and z axis directions */
        short  nt, np;          /* number of theta and phi directions */
}  AMBHEMI;             /* ambient sample hemisphere */


extern Mondo *World;
extern long int Numambray;
extern long int Numamb;

static int ambcmp(const void *d1,const void *d2)
{
  if ( ((AMBSAMP *)d1)->k < ((AMBSAMP *)d2)->k)
    return(1);
  if ( ((AMBSAMP *)d1)->k > ((AMBSAMP *)d2)->k)
    return(-1);
  return(0);
}


static int ambnorm(const void *d1,const void *d2)   /* standard order */
{
register int  c;

  if ( c = ((AMBSAMP *)d1)->t - ((AMBSAMP *)d2)->t )
    return(c);
  return( ((AMBSAMP *)d1)->p - ((AMBSAMP *)d2)->p );
}


int divsample(AMBSAMP *dp,AMBHEMI *h,Raggio *Ray,Intersezione Intersez,DBL intens)   /* sample a division */
{
Raggio Ambray;
Tipocolore Ambcol;
DBL  xd, yd, zd, b2, phi, Dist,s[2];

  if (intens<World->Cutoff)
    return(-1);

  if (World->Actrecur >= World->Maxrecur)
    return(-1);

  Numambray++;
  World->Actrecur++;
  check_max_ricorsione(World->Actrecur);
  Ambray.Tipo=AMBIENT;
  Ambray.Intensita=intens;
  Assvet(Ambray.Start,Intersez.Posizione);

  multisamp(s,2,nrand());

  zd = sqrt((dp->t + s[0])/h->nt);
  phi = 2.0*PI * (dp->p + s[1])/h->np;

  xd = cos(phi) * zd;
  yd = sin(phi) * zd;
  zd = sqrt(1.0 - zd*zd);

  Ambray.Direzione[X] = xd*h->ux[X] + yd*h->uy[X] + zd*h->uz[X];
  Ambray.Direzione[Y] = xd*h->ux[Y] + yd*h->uy[Y] + zd*h->uz[Y];
  Ambray.Direzione[Z] = xd*h->ux[Z] + yd*h->uy[Z] + zd*h->uz[Z];

  Dist=Raytrace(Ambray,Ambcol);

  World->Actrecur--;

  addcolor(dp->v,Ambcol);

  if ( Dist > 0.001 && Dist < 1.0e8 )
    dp->r += 1.0/Dist;
                                        /* (re)initialize error */
  if (dp->n++)
  {
    b2 = bright(dp->v)/dp->n - bright(Ambcol);
    b2 = b2*b2 + dp->k*((dp->n-1)*(dp->n-1));
    dp->k = b2/(dp->n*dp->n);
  }
  else
    dp->k = 0.0;

  return(0);
}


void inithemi(AMBHEMI *hp,Raggio *r,DBL wt,Intersezione Intersez,Vettore Normale)   /* initialize sampling hemisphere */
{
                                        /* set number of divisions */
  if (wt < (.25*PI)/ambdiv+0.001)
  {
    hp->nt = hp->np = 0;
    return;                 /* zero samples */
  }
  hp->nt = sqrt(ambdiv * wt / PI) + 0.5;
  hp->np = PI * hp->nt + 0.5;
                                        /* make axes */
  Assvet(hp->uz, Normale);

  Trova_assi(hp->uz,hp->ux ,hp->uy);
}


void comperrs(AMBSAMP *da,AMBHEMI *hp)      /* compute initial error estimates */
                                            /* assumes standard ordering */
{
DBL  b, b2;
int  i, j;
register AMBSAMP  *dp;
                                /* sum differences from neighbors */
  dp = da;
  for (i = 0; i < hp->nt; i++)
  {
    for (j = 0; j < hp->np; j++)
    {
      b = bright(dp[0].v);
      if (i > 0)
      {            /* from above */
        b2 = bright(dp[-hp->np].v) - b;
        b2 *= b2 * 0.25;
        dp[0].k += b2;
        dp[-hp->np].k += b2;
      }

      if (j > 0)
      {            /* from behind */
        b2 = bright(dp[-1].v) - b;
        b2 *= b2 * 0.25;
        dp[0].k += b2;
        dp[-1].k += b2;
      }
      else
      {                /* around */
        b2 = bright(dp[hp->np-1].v) - b;
        b2 *= b2 * 0.25;
        dp[0].k += b2;
        dp[hp->np-1].k += b2;
      }
      dp++;
    }
  }

                                /* divide by number of neighbors */
  dp = da;
  for (j = 0; j < hp->np; j++)            /* top row */
    (dp++)->k *= 1.0/3.0;

  if (hp->nt < 2)
    return;

  for (i = 1; i < hp->nt-1; i++)          /* central region */
    for (j = 0; j < hp->np; j++)
      (dp++)->k *= 0.25;

  for (j = 0; j < hp->np; j++)            /* bottom row */
    (dp++)->k *= 1.0/3.0;
}


void posgradient(Vettore gv,AMBSAMP *da,AMBHEMI *hp)    /* compute position gradient */
                /* assumes standard ordering */
{
register int  i, j;
DBL  nextsine, lastsine, b, d;
DBL  mag0, mag1;
DBL  phi, cosp, sinp, xd, yd;
register AMBSAMP  *dp;

  xd = yd = 0.0;
  for (j = 0; j < hp->np; j++)
  {
    dp = da + j;
    mag0 = mag1 = 0.0;
    lastsine = 0.0;
    for (i = 0; i < hp->nt; i++)
    {
      b = bright(dp->v);
      if (i > 0)
      {
        d = dp[-hp->np].r;
        if (dp[0].r > d)
          d = dp[0].r;
                                /* sin(t)*cos(t)^2 */
        d *= lastsine * (1.0 - (DBL)i/hp->nt);
        mag0 += d*(b - bright(dp[-hp->np].v));
      }

      nextsine = sqrt((DBL)(i+1)/hp->nt);
      if (j > 0)
      {
        d = dp[-1].r;
        if (dp[0].r > d)
          d = dp[0].r;
        mag1 += d * (nextsine - lastsine) * (b - bright(dp[-1].v));
      }
      else
      {
        d = dp[hp->np-1].r;
        if (dp[0].r > d)
          d = dp[0].r;
        mag1 += d * (nextsine - lastsine) * (b - bright(dp[hp->np-1].v));
      }
      dp += hp->np;
      lastsine = nextsine;
    }
    mag0 *= 2.0*PI / hp->np;
    phi = 2.0*PI * (DBL)j/hp->np;
    cosp = cos(phi); sinp = sin(phi);
    xd += mag0*cosp - mag1*sinp;
    yd += mag0*sinp + mag1*cosp;
  }

  for (i = 0; i < 3; i++)
    gv[i] = (xd*hp->ux[i] + yd*hp->uy[i])/PI;
}


void dirgradient(Vettore gv,AMBSAMP *da,AMBHEMI *hp)  /* compute direction gradient */
                /* assumes standard ordering */
{
register int  i, j;
DBL  mag;
DBL  phi, xd, yd;
register AMBSAMP  *dp;

  xd = yd = 0.0;
  for (j = 0; j < hp->np; j++)
  {
    dp = da + j;
    mag = 0.0;
    for (i = 0; i < hp->nt; i++)
    {
                       /* tan(t) */
      mag += bright(dp->v)/sqrt(hp->nt/(i+.5) - 1.0);
      dp += hp->np;
    }
    phi = 2.0*PI * (j+.5)/hp->np + PI/2.0;
    xd += mag * cos(phi);
    yd += mag * sin(phi);
  }

  for (i = 0; i < 3; i++)
    gv[i] = (xd*hp->ux[i] + yd*hp->uy[i])/(hp->nt*hp->np);
}


DBL doambient(Tipocolore acol,Raggio *r,DBL wt,Vettore pg,Vettore dg,Intersezione Intersez,Vettore Normale,DBL intens)  /* compute ambient component */
{
DBL  b, d;
AMBHEMI  hemi;
AMBSAMP  *div;
AMBSAMP  dnew;
register AMBSAMP  *dp;
DBL  arad;
int  ndivs, ns;
register int  i, j;

  Numamb++;
                                        /* initialize color */
  setcolor(acol, 0.0, 0.0, 0.0, 0.0, 0.0);
                                        /* initialize hemisphere */
  inithemi(&hemi, r, wt,Intersez,Normale);
  ndivs = hemi.nt * hemi.np;
  if (ndivs == 0)
    return(0.0);
                                        /* set number of super-samples */
  ns = ambssamp * wt + 0.5;
  if (ns > 0 || pg != NULL || dg != NULL)
  {
    div = (AMBSAMP *)imalloc(ndivs*sizeof(AMBSAMP),"out of memory in doambient");
  }
  else
    div = NULL;
                                        /* sample the divisions */
  arad = 0.0;
  if ((dp = div) == NULL)
    dp = &dnew;

  for (i = 0; i < hemi.nt; i++)
  {
    for (j = 0; j < hemi.np; j++)
    {
      dp->t = i; dp->p = j;
      setcolor(dp->v, 0.0, 0.0, 0.0, 0.0 ,0.0);
      dp->r = 0.0;
      dp->n = 0;

      if (divsample(dp, &hemi, r,Intersez,intens) < 0)
        goto oopsy;

      if (div != NULL)
        dp++;
      else
      {
        addcolor(acol, dp->v);
        arad += dp->r;
      }
    }
  }

  if (ns > 0)                    /* perform super-sampling */
  {
    comperrs(div, &hemi);                   /* compute errors */
    qsort(div, ndivs, sizeof(AMBSAMP), ambcmp);     /* sort divs */
                                                /* super-sample */
    for (i = ns; i > 0; i--)
    {
      *(&dnew)=*(div);
      if (divsample(&dnew, &hemi, r,Intersez,intens) < 0)
        goto oopsy;
                                               /* reinsert */
      dp = div;
      j = ndivs < i ? ndivs : i;
      while (--j > 0 && dnew.k < dp[1].k)
      {
        *(dp)=*(dp+1);
        dp++;
      }
      *(dp)=*(&dnew);

    }

    if (pg != NULL || dg != NULL)   /* restore order */
      qsort(div, ndivs, sizeof(AMBSAMP), ambnorm);
  }
                                        /* compute returned values */
  if (div != NULL)
  {
    for (i = ndivs, dp = div; i-- > 0; dp++)
    {
      arad += dp->r;
      if (dp->n > 1)
      {
        b = 1.0/dp->n;
        scalecolor(dp->v, b);
        dp->r *= b;
        dp->n = 1;
      }
      addcolor(acol, dp->v);  // per
    }
    b = bright(acol);
    if (b > 0.001)
    {
      b = ndivs/b;
      if (pg != NULL)
      {
        posgradient(pg, div, &hemi);
        for (i = 0; i < 3; i++)
          pg[i] *= b;
      }
      if (dg != NULL)
      {
        dirgradient(dg, div, &hemi);
        for (i = 0; i < 3; i++)
          dg[i] *= b;
      }
    }
    else
    {
      if (pg != NULL)
        for (i = 0; i < 3; i++)
          pg[i] = 0.0;

      if (dg != NULL)
        for (i = 0; i < 3; i++)
          dg[i] = 0.0;
    }
    free((char *)div);
  }

  b = 1.0/ndivs;
  scalecolor(acol, b);

  if (arad <= 0.001)
    arad = maxarad;
  else
    arad = (ndivs+ns)/arad;

  if (pg != NULL)
  {               /* reduce radius if gradient large */
    d = Scaprd(pg,pg);
    if (d*arad*arad > 1.0)
      arad = 1.0/sqrt(d);
  }

  if (arad < minarad)
  {
    arad = minarad;
    if (pg != NULL && d*arad*arad > 1.0)
    {  /* cap gradient */
      d = 1.0/arad/sqrt(d);
      for (i = 0; i < 3; i++)
        pg[i] *= d;
    }
  }

  if ((arad /= sqrt(wt)) > maxarad)
    arad = maxarad;
  return(arad);
oopsy:
  if (div != NULL)
    free((char *)div);
  return(0.0);
}

