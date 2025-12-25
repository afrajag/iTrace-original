#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Numshad;
extern Mondo *World;

void Mist(Raggio Ray,Intersezione Int,Tipocolore Colore)
{
DBL dist,Intmist,Start_val,Fin_val,lung;
Vettore Pos,Inc;
int i;

  if (Int.Int_prim==NULL)
    Int.Posizione[Y]=Ray.Start[Y]+Ray.Direzione[Y]*Int.Parametro;

  if ( (Int.Posizione[Y]>=World->Mist_start) &&
       (Ray.Start[Y]>=World->Mist_start) )
    return;

  if (Ray.Start[Y]>=World->Mist_start)
  {
    dist=(World->Mist_start-Ray.Start[Y])/Ray.Direzione[Y];
    Mulvet(Pos,dist,Ray.Direzione);
    Addvet(Pos,Pos,Ray.Start);
    dist=Int.Parametro-dist;
  }
  else
  {
    Assvet(Pos,Ray.Start);
    if (Int.Posizione[Y]>World->Mist_start)
      dist=(World->Mist_start-Ray.Start[Y])/Ray.Direzione[Y];
    else
      dist=Int.Parametro;
  }

  if (World->Mist_turbulence>0.0)
  {
    lung=dist/World->Mist_step;
    dist=0;
    Mulvet(Inc,lung,Ray.Direzione);

    Start_val=Noise(Pos[X],Pos[Y],Pos[Z]);

    for (i=0; i<World->Mist_step ; i++)
    {
      Addvet(Pos,Inc,Pos);
      Fin_val=Noise(Pos[X],Pos[Y],Pos[Z]);
      dist=dist+(lung*(Fin_val+Start_val)/2);
      Start_val=Fin_val;
    }
  }

  dist=World->Mist_dist/dist;
  if (dist<25)
  {
    Intmist=exp(-dist);
    Colore[R]=Colore[R]*(1-Intmist)+World->Mist[R]*Intmist;
    Colore[G]=Colore[G]*(1-Intmist)+World->Mist[G]*Intmist;
    Colore[B]=Colore[B]*(1-Intmist)+World->Mist[B]*Intmist;
  }
}


void Arcobaleno(Raggio Ray,Intersezione Int,Tipocolore Colore)
{
DBL sca,ap,Trasparenza;
Vettore v,u;
Tipocolore Col;

  if (Int.Parametro<=World->Arcobaleno->Distanza)
    return;
  sca=Scaprd(Ray.Direzione,World->Arcobaleno->Sun_dir);

  if ((sca<World->Arcobaleno->Ang_max) || (sca>World->Arcobaleno->Ang_min))
    return;
  v[X]=v[Z]=0; v[Y]=1;
  Vetprd(u,v,World->Arcobaleno->Sun_dir);
  Vetprd(v,World->Arcobaleno->Sun_dir,u);
  ap=Scaprd(Ray.Direzione,v);

  if (ap<World->Arcobaleno->Falloff)
    return;

  if (ap>World->Arcobaleno->Apertura)
    Trasparenza=World->Arcobaleno->Trasparenza;
  else
    Trasparenza=World->Arcobaleno->Trasparenza+
               (World->Arcobaleno->Apertura-ap)/
               (World->Arcobaleno->Apertura-World->Arcobaleno->Falloff)*
               (1-World->Arcobaleno->Trasparenza);

  Int.Parametro=World->Arcobaleno->Distanza;
  Computecolor(Col,World->Arcobaleno->Colormap,World->Arcobaleno->numcmap,acos(sca)/PI*180);
  Colore[R]=Colore[R]*Trasparenza+Col[R]*(1-Trasparenza);
  Colore[G]=Colore[G]*Trasparenza+Col[G]*(1-Trasparenza);
  Colore[B]=Colore[B]*Trasparenza+Col[B]*(1-Trasparenza);
}

void Fog(Intersezione Int,Tipocolore Col)
{
DBL Intfog;

    Intfog=exp(-World->Fog_dist/Int.Parametro);
    Col[R]=Col[R]*(1-Intfog)+World->Fog[R]*Intfog;
    Col[G]=Col[G]*(1-Intfog)+World->Fog[G]*Intfog;
    Col[B]=Col[B]*(1-Intfog)+World->Fog[B]*Intfog;
}

int Int_spot(Raggio Ray,Tipofonte L)
{
Vettore A;
DBL a,b,d,m,n,o,c1,c2;
int i;

  c1=cos(L->Falloff);
  c2=c1*c1;

  Subvet(A,Ray.Start,L->Posizione);

  a=Scaprd(A,L->Spot_dir);
  b=Scaprd(Ray.Direzione,L->Spot_dir);

  m=b*b - c2;
  n=2*a*b - 2*c2*Scaprd(A,Ray.Direzione);
  o=a*a - c2*Scaprd (A,A);

  d=n*n - 4*m*o;

  if (d<=0)
    return 0;

  d=sqrt(d);

  L->t1=(-n-d)/(2*m);
  L->t2=(-n+d)/(2*m);

  Ordina(L->t1,L->t2);
  return 2;
}


void S_Scatter(Vettore Pos,Vettore segmento,Tipocolore Colore_tot,int intervallo)
{
DBL Dist_luce,teta,Intens_luce,Int_luce,Int_tot,jitt,s[2],tmp;
Raggio Temp_ray;
Vettore u,v,a,Punto;
Tipocolore Filtro;
Tipofonte L;

  if (World->Scatter->Jitter>0.0)
  {
    jitt=(nrand()-0.5)*World->Scatter->Jitter;
    Mulvet(a,jitt,segmento);
    Addvet(Punto,a,Pos);
  }
  else
    Assvet(Punto,Pos);

  L=World->Luci;
  while(L!=NULL)
  {
    if (L->Iactive==intervallo)
    {
      Subvet(Temp_ray.Direzione , L->Posizione , Punto);

      if ((L->Tipo==ESTESA) && (World->Act_samp>0))
      {
        Assvet(a,Temp_ray.Direzione);
        Normalizza(a);
        Trova_assi(a, u, v);
        multisamp(s,2,nrand());
        s[0]=sqrt(s[0]);
        s[1]=2*PI*s[1];
        tmp=s[0];
        s[0]=L->Raggio*tmp*cos(s[1]);
        s[1]=L->Raggio*tmp*sin(s[1]);
        Combvett(a , s[0], u , s[1] , v);
        Addvet(Temp_ray.Direzione,a,Temp_ray.Direzione);
      }
      Dist_luce=Lungvet(Temp_ray.Direzione);
      Mulvet(Temp_ray.Direzione,1/Dist_luce,Temp_ray.Direzione);

      if (L->Tipo==SPOT)
        Intens_luce=Spot_intens(L,Temp_ray.Direzione);
      else
        Intens_luce=L->Intensita;

      if (Intens_luce>0.0)
      {
        Filtro[R]=1; Filtro[G]=1; Filtro[B]=1; Filtro[F]=1;
        Temp_ray.Tipo=SHADOW;
        Numshad++;
        Assvet(Temp_ray.Start,Punto);

        World->Check_shadow(Filtro,L->Cache_object[World->Actrecur-1],Temp_ray,Dist_luce);

        if (Filtro[F]>0.0)
        {
          Int_luce=Intens_luce/pow((1+Dist_luce),L->Attenuazione);

          Colore_tot[R]=Colore_tot[R]+(Int_luce*L->Colore[R]*Filtro[R]);
          Colore_tot[G]=Colore_tot[G]+(Int_luce*L->Colore[G]*Filtro[G]);
          Colore_tot[B]=Colore_tot[B]+(Int_luce*L->Colore[B]*Filtro[B]);
          Colore_tot[F]+=Int_luce;
        }
      }
    }
    L=L->Next_luce;
  }
}

void SS_Scatter(Vettore Pos,Vettore segmento,int level,Tipocolore Colore_att,Tipocolore Colore_prec,int intervallo)
{
Vettore NInc,P_med;
Tipocolore Filtro,Colore_med;
Tipofonte L;

  Mulvet(NInc,0.5,segmento);
  Addvet(P_med,NInc,Pos);

  Colore_med[R]=0; Colore_med[G]=0; Colore_med[B]=0; Colore_med[F]=0;
  S_Scatter(P_med,NInc,Colore_med,intervallo);

  if (World->Scatter->Max_level>level)
  {
    if (bright(Colore_med)-bright(Colore_att)>World->Scatter->Soglia)
      SS_Scatter(Pos,NInc,level+1,Colore_att,Colore_med,intervallo);

    if (bright(Colore_med)-bright(Colore_prec)>World->Scatter->Soglia)
      SS_Scatter(P_med,NInc,level+1,Colore_med,Colore_prec,intervallo);
  }

  Colore_att[R]=0.75*Colore_att[R]+0.25*Colore_med[R];
  Colore_att[G]=0.75*Colore_att[G]+0.25*Colore_med[G];
  Colore_att[B]=0.75*Colore_att[B]+0.25*Colore_med[B];
  Colore_att[F]=0.75*Colore_att[F]+0.25*Colore_med[F];

  Colore_prec[R]=0.75*Colore_prec[R]+0.25*Colore_med[R];
  Colore_prec[G]=0.75*Colore_prec[G]+0.25*Colore_med[G];
  Colore_prec[B]=0.75*Colore_prec[B]+0.25*Colore_med[B];
  Colore_prec[F]=0.75*Colore_prec[F]+0.25*Colore_med[F];
}

void Determina_scatter(Raggio Ray,DBL t1,DBL t2,Tipocolore Colore,int intervallo)
{
DBL Intscatt,lung,Dist_luce,teta,Inc_t,WInc_t,Intens_luce,Int_luce;
DBL Scat_dist;
Vettore Start,End,Dir,Pos,Inc_v,WInc_v,WPos;
Raggio Temp_ray;
Tipocolore Colore_prec,Colore_att;
int i;

  Mulvet(Start,t1,Ray.Direzione);
  Addvet(Start,Start,Ray.Start);

  Mulvet(End,t2,Ray.Direzione);
  Addvet(End,End,Ray.Start);

  WInc_t=(t2-t1)/World->Scatter->nstep;

  Mulvet(WInc_v,WInc_t,Ray.Direzione);

  Mulvet(WPos,(WInc_t/2),Ray.Direzione);
  Subvet(WPos,End,WPos);

  if (World->Scatter->Trasf!=NULL)
  {
    Trasforma_punto(Start,World->Scatter->Trasf->Inv,Start);
    Trasforma_punto(End,World->Scatter->Trasf->Inv,End);
  }

  Subvet(Dir,End,Start);
  lung=Lungvet(Dir);
  Mulvet(Dir,1/lung,Dir);

  Inc_t=lung/World->Scatter->nstep;

  Mulvet(Inc_v,Inc_t,Dir);

  Mulvet(Pos,(Inc_t/2.0),Dir);
  Subvet(Pos,End,Pos);

  for(i=0; i<World->Scatter->nstep; i++)
  {
    Colore_att[R]=0; Colore_att[G]=0; Colore_att[B]=0; Colore_att[F]=0;
    S_Scatter(WPos,WInc_v,Colore_att,intervallo);

    if (i)
    {
      if ((World->Scatter->Max_level>0) && (bright(Colore_att)-bright(Colore_prec)>World->Scatter->Soglia) )
        SS_Scatter(WPos,WInc_v,1,Colore_att,Colore_prec,intervallo);

      if (bright(Colore_prec)>0.0)
      {
        if (World->Scatter->Turbulence>0.0)
        {
          Scat_dist=((Noise(Pos[X],Pos[Y],Pos[Z])-0.5)*World->Scatter->Turbulence)+1;
          Scat_dist=Scat_dist*WInc_t/World->Scatter->Distance;
        }
        else
          Scat_dist=WInc_t/World->Scatter->Distance;

        Scat_dist*=Colore_prec[F];

        Intscatt=exp(-Scat_dist);

        Colore[R]=Colore[R]*Intscatt+Colore_prec[R]*(1-Intscatt)/Colore_prec[F];
        Colore[G]=Colore[G]*Intscatt+Colore_prec[G]*(1-Intscatt)/Colore_prec[F];
        Colore[B]=Colore[B]*Intscatt+Colore_prec[B]*(1-Intscatt)/Colore_prec[F];
      }
    }
    Subvet(WPos,WPos,WInc_v);
    Subvet(Pos,Pos,Inc_v);

    Colore_prec[R]=Colore_att[R];
    Colore_prec[G]=Colore_att[G];
    Colore_prec[B]=Colore_att[B];
    Colore_prec[F]=Colore_att[F];
  }

  if (bright(Colore_prec)>0.0)
  {
    if (World->Scatter->Turbulence>0.0)
    {
      Scat_dist=((Noise(Pos[X],Pos[Y],Pos[Z])-0.5)*World->Scatter->Turbulence)+1;
      Scat_dist=Scat_dist*WInc_t/World->Scatter->Distance;
    }
    else
      Scat_dist=WInc_t/World->Scatter->Distance;

    Scat_dist*=Colore_prec[F];

    Intscatt=exp(-Scat_dist);

    Colore[R]=Colore[R]*Intscatt+Colore_prec[R]*(1-Intscatt)/Colore_prec[F];
    Colore[G]=Colore[G]*Intscatt+Colore_prec[G]*(1-Intscatt)/Colore_prec[F];
    Colore[B]=Colore[B]*Intscatt+Colore_prec[B]*(1-Intscatt)/Colore_prec[F];
  }


}


int compsint(const void *op1,const void *op2)
{
  DBL t1 = ((Sint *)op1)->tmax;
  DBL t2 = ((Sint *)op2)->tmax;
  return(t1<t2);
}


void Scatter(Raggio Ray,Intersezione Int,Tipocolore Colore)
{
Sint *sint;
Tipofonte L;
int i,a,intervalli;

  a=0;
  intervalli=0;

  sint = (Sint *) malloc(256*sizeof(Sint));
  if (sint==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la lista di scatter");

  L=World->Luci;
  while(L!=NULL)
  {
    if (L->Scatter)
    {
      switch(L->Tipo)
      {
        case SPOT   :
          i=Int_spot(Ray,L);
        break;

        case ESTESA :
        case OMNI   :
        case AREA   :
          L->t1=0;
          L->t2=Int.Parametro;
          i=2;
        break;

        default :
          i=0;
        break;
      }

      if (i>0)
      {
        L->t1=max(0.0,L->t1);
        L->t2=min(Int.Parametro,L->t2);

        for(i=0;i<intervalli;i++)
        {
          if (!((L->t1>sint[i].tmax) || (L->t2<sint[i].tmin))) //se gli intervalli si sovrappongono
            break;
        }

        if (i<intervalli)   // se si sovrappongono
        {
          sint[i].tmax=max(L->t2,sint[i].tmax);  //allarga l'intervallo
          sint[i].tmin=min(L->t1,sint[i].tmin);
        }
        else
        {
          intervalli++;
          sint[i].tmax=L->t2;
          sint[i].tmin=L->t1;
        }
        L->Iactive=sint[i].intervallo=i;
      }
      else
       L->Iactive=-1;
    }
    else
      L->Iactive=-1;
    L=L->Next_luce;
  }

  if (!intervalli)
  {
    free(sint);
    return;
  }

  if (intervalli>1)
    qsort(sint,intervalli,sizeof(Sint),compsint);

  for (i=0;i<intervalli;i++)
    Determina_scatter(Ray,sint[i].tmin,sint[i].tmax,Colore,sint[i].intervallo);

  free(sint);
}
