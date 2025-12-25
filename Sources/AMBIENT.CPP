/* Copyright (c) 1993 Regents of the University of California */
/*
 *  ambient.c - routines dealing with ambient (inter-reflected) component.
 */

#include "tipi.h"
#include "ambient.h"
#include "itrproto.h"
#include "vettori.h"

#define  OCTSCALE       0.5     /* ceil((valid rad.)/(cube size)) */

typedef struct ambtree {
        AMBVAL  *alist;         /* ambient value list */
        struct ambtree  *kid;   /* 8 child nodes */
}  AMBTREE;                     /* ambient octree */

DBL cusize;
Vettore cuorg;

extern DBL  maxarad;                /* maximum ambient radius */
extern DBL  minarad;                /* minimum ambient radius */

static AMBTREE  atrunk;         /* our ambient trunk node */

#define  newambval()    (AMBVAL *)imalloc(sizeof(AMBVAL),"Out of memory.")

#define  newambtree()   (AMBTREE *)calloc(8, sizeof(AMBTREE))
#define  freeambtree(t) free((char *)(t))

static int  avsave(AMBVAL *av), avinsert(AMBVAL *av);
static AMBVAL *avstore(AMBVAL *aval);

DBL sumambient(Tipocolore acol,Raggio *r,int al,AMBTREE *at,Vettore c0,DBL s,Intersezione Intersez,Vettore Normale,DBL intens);
DBL makeambient(Tipocolore acol,Raggio *r,int al,Intersezione Intersez,Vettore Normale,DBL intens);
void extambient(Tipocolore cr,AMBVAL *ap,Vettore pv,Vettore nv);
extern DBL doambient(Tipocolore acol,Raggio *r,DBL wt,Vettore pg,Vettore dg,Intersezione Intersez,Vettore Normale,DBL intens);

extern Mondo *World;
extern long int Numinterp;

void setambres(int ar)         /* set ambient resolution */
{

  ambres = ar < 0 ? 0 : ar;               /* may be done already */
                                                /* set min & max radii */
  if (ar <= 0)
  {
    minarad = 0.0;
    maxarad = cusize / 2.0;
  }
  else
  {
    minarad = cusize / ar;
    maxarad = 16.0 * minarad;               /* heuristic */
    if (maxarad > cusize / 2.0)
      maxarad = cusize / 2.0;
  }

  if (maxarad <= .001)
    maxarad = .001;
}


void setambacc(DBL newa)          /* set ambient accuracy */
{
  ambacc = newa < 0.0 ? 0.0 : newa;       /* may be done already */

  if (ambacc <= 0.001)
    return;                 /* cannot build new tree */

                                        /* else need to rebuild tree */
  atrunk.alist = NULL;
  atrunk.kid = NULL;
}


void setambient()        /* initialize calculation */
{
Vettore size;
                                                /* init ambient limits */
  Subvet(size,World->Wgrid->Max,World->Wgrid->Min);
  cusize=Lungvet(size);

  Addvet(cuorg,World->Wgrid->Max,World->Wgrid->Min);
  Mulvet(cuorg,0.5,cuorg);

  setambres(ambres);
  setambacc(ambacc);
}

void Radambient(Tipocolore acol,Raggio *Ray,Intersezione Intersez,Vettore Normale,DBL intens)
{
static int  rdepth = 0;                 /* ambient recursion */
DBL  d;

  if (ambdiv <= 0)                        /* no ambient calculation */
    goto dumbamb;
                                                /* check number of bounces */
  if (rdepth >= ambounce)
    goto dumbamb;


  if (ambacc <= 0.001)
  {                  /* no ambient storage */
    rdepth++;
    d = doambient(acol, Ray, Ray->Intensita, NULL, NULL,Intersez,Normale,intens);
    rdepth--;
    if (d == 0.0)
      goto dumbamb;
    return;
  }
                                  /* get ambient value */
  setcolor(acol, 0.0, 0.0, 0.0, 0.0 ,0.0);

                     /* Interpolazione dei valori */
  d = sumambient(acol, Ray , rdepth,&atrunk, cuorg, cusize,Intersez,Normale,intens);
  if (d > 0.001)
  {
    scalecolor(acol, 1.0/d);
    Numinterp++;
  }
  else
  {
    d = makeambient(acol, Ray , rdepth++,Intersez,Normale,intens);
    rdepth--;
  }
  if (d > 0.001)
    return;

dumbamb:                                        /* return global value */
  acol[R]=ambval[R];
  acol[G]=ambval[G];
  acol[B]=ambval[B];
}


DBL sumambient(Tipocolore acol,Raggio *r,int al,AMBTREE *at,Vettore c0,DBL s,Intersezione Intersez,Vettore Normale,DBL intens)
   /* get interpolated ambient value */
{
DBL  d, e1, e2, wt, wsum;
Tipocolore  ct;
Vettore  ck0;
int  i;
register int  j;
register AMBVAL  *av;
                            /* do this node */
  wsum = 0.0;
  for (av = at->alist; av != NULL; av = av->next)
  {
        /*
         *  Ambient level test.
         */
    if (av->lvl > al)       /* list sorted, so this works */
      break;
    if (av->weight < r->Intensita-0.001)
      continue;

        /*
         *  Ambient radius test.
         */
    e1 = 0.0;
    for (j = 0; j < 3; j++)
    {
      d = av->pos[j] - Intersez.Posizione[j];
      e1 += d * d;
    }
    e1 /= av->rad * av->rad;
    if (e1 > ambacc*ambacc*1.21)
      continue;

        /*
         *  Normal direction test.
         */
    e2 = (1.0 - Scaprd(av->dir, Normale)) * r->Intensita;
    if (e2 < 0.0)
      e2 = 0.0;
    if (e1 + e2 > ambacc*ambacc*1.21)
      continue;

        /*
         *  Ray behind test.
         */

    d = 0.0;
    for (j = 0; j < 3; j++)
      d += (Intersez.Posizione[j] - av->pos[j]) * (av->dir[j] + Normale[j]);
    if (d*0.5 < -minarad*ambacc-.001)
      continue;

        /*
         *  Jittering final test reduces image artifacts.
         */
    wt = sqrt(e1) + sqrt(e2);
    wt *= .9 + .2 * nrand();
    if (wt > ambacc)
      continue;
    if (wt <= 1e-3)
      wt = 1e3;
    else
      wt = 1.0 / wt;
    wsum += wt;
    extambient(ct, av, Intersez.Posizione, Normale);
    scalecolor(ct, wt);
    addcolor(acol, ct);
  }
  if (at->kid == NULL)
    return(wsum);
       /* do children */

  s *= 0.5;
  for (i = 0; i < 8; i++)
  {
    for (j = 0; j < 3; j++)
    {
      ck0[j] = c0[j];
      if (1<<j & i)
        ck0[j] += s;
      if (Intersez.Posizione[j] < ck0[j] - OCTSCALE*s)
        break;
      if (Intersez.Posizione[j] > ck0[j] + (1.0+OCTSCALE)*s)
        break;
    }
    if (j == 3)
      wsum += sumambient(acol, r, al, at->kid+i, ck0, s,Intersez,Normale,intens);
  }
  return(wsum);
}


DBL makeambient(Tipocolore acol,Raggio *r,int al,Intersezione Intersez,Vettore Normale,DBL intens)  /* make a new ambient value */
{
AMBVAL  amb;
Vettore   gp, gd;
                                                /* compute weight */
  amb.weight = pow(AVGREFL, (DBL)al);
  if (r->Intensita < 0.2*amb.weight)        /* heuristic */
    amb.weight = r->Intensita;
                                                /* compute ambient */
  amb.rad = doambient(acol, r, amb.weight, gp, gd,Intersez,Normale,intens);
  if (amb.rad == 0.0)
    return(0.0);
                                                /* store it */
  Assvet(amb.pos, Intersez.Posizione);
  Assvet(amb.dir, Normale);
  amb.lvl = al;
  amb.val[R]=acol[R];
  amb.val[G]=acol[G];
  amb.val[B]=acol[B];

  Assvet(amb.gpos, gp);
  Assvet(amb.gdir, gd);

  avsave(&amb);             /* insert into tree */
  return(amb.rad);
}


void extambient(Tipocolore cr,AMBVAL *ap,Vettore pv,Vettore nv)   /* extrapolate value at pv, nv */
{
Vettore  v1, v2;
register int  i;
DBL  d;

  d = 1.0;                        /* zeroeth order */
                                  /* gradient due to translation */
  d += ap->gpos[X]*(pv[X]-ap->pos[X]);
  d += ap->gpos[Y]*(pv[Y]-ap->pos[Y]);
  d += ap->gpos[Z]*(pv[Z]-ap->pos[Z]);
                                  /* gradient due to rotation */
  Assvet(v1, ap->dir);
  Vetprd(v2, v1, nv);
  d += Scaprd(ap->gdir, v2);
  if (d <= 0.0)
  {
    setcolor(cr, 0.0, 0.0, 0.0, 0.0, 0.0);
    return;
  }
  cr[R]=ap->val[R];
  cr[G]=ap->val[G];
  cr[B]=ap->val[B];

  scalecolor(cr, d);
}


static int avsave(AMBVAL *av)          /* insert and save an ambient value */
{
  avinsert(avstore(av));
  return 1;
}


static AMBVAL *avstore(AMBVAL *aval)   /* allocate memory and store aval */
{
register AMBVAL  *av;

  if ((av = newambval()) == NULL)
  {
    printf("out of memory in avstore");
    exit(EXIT_FAILURE);
  }
  *(av)=*(aval);
  return(av);
}


static int avinsert(AMBVAL *av)       /* insert ambient value in our tree */
{
register AMBTREE  *at;
register AMBVAL  *ap;
AMBVAL  avh;
Vettore  ck0;
DBL  s;
int  branch;
register int  i;

  if (av->rad <= 0.001)
  {
    printf("zero ambient radius in avinsert");
    exit(EXIT_FAILURE);
  }
  at = &atrunk;
  Assvet(ck0, cuorg);
  s = cusize;
  while (s*(OCTSCALE/2) > av->rad*ambacc)
  {
    if (at->kid == NULL)
      if ((at->kid = newambtree()) == NULL)
      {
        printf("out of memory in avinsert");
        exit(EXIT_FAILURE);
      }
    s *= 0.5;
    branch = 0;
    for (i = 0; i < 3; i++)
      if (av->pos[i] > ck0[i] + s)
      {
        ck0[i] += s;
        branch |= 1 << i;
      }
    at = at->kid + branch;
  }
  avh.next = at->alist;           /* order by increasing level */
  for (ap = &avh; ap->next != NULL; ap = ap->next)
    if (ap->next->lvl >= av->lvl)
      break;
  av->next = ap->next;
  ap->next = av;
  at->alist = avh.next;
  return 1;
}

