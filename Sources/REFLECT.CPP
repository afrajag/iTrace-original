#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"


extern long int Numrrifl;
extern Mondo *World;
extern Punt_int Hits;
extern int Numhits;

void Create_reflection_dir(Vettore Vistadir,Vettore Normale,Vettore Direzione)
{
DBL Coeff;

//  Assvet(Rif_ray.Start,Intersez.Posizione);
//  Rif_ray.Tipo=RIFLESSO;

  Coeff=2*Scaprd(Normale,Vistadir);
  Direzione[X]=Vistadir[X]-Coeff*Normale[X];
  Direzione[Y]=Vistadir[Y]-Coeff*Normale[Y];
  Direzione[Z]=Vistadir[Z]-Coeff*Normale[Z];
  Normalizza(Direzione);
}



void Trova_assi(Vettore Asse,Vettore Asseu,Vettore Assev)
{
DBL a;

  Asseu[X] = -Asse[Y];
  Asseu[Y] = Asse[X];
  Asseu[Z] = 0.0;
  a=Lungvet(Asseu);
  if ( a== 0.0)
  {
    Asseu[X]= Asse[Z];
    Asseu[Y]=0.0;
    Asseu[Z]=-Asse[X];
    a=Lungvet(Asseu);
    if (a==0.0)
      printf("\nErrore Trova_assi ha ricevuto un vettore degenere\n");
  }
  Mulvet(Asseu,1/a,Asseu);
  Vetprd(Assev,Asse,Asseu);
}


void Distribuisci(Vettore Direzione,DBL value)
{
Vettore u,v,i;
DBL s[2];

  if (World->Nsamp<=1) return;
  if (World->Act_samp==0) return;

  Trova_assi(Direzione, u, v);
  value=tan(value/180*PI);
  multisamp(s,2,nrand());
  s[0]=2*(s[0]-0.5);
  s[1]=2*(s[1]-0.5);
  Combvett(i , value*s[0], u , value*s[1] , v);
  Addvet(Direzione,i,Direzione);
  Normalizza(Direzione);
}


void Do_reflection(Tipocolore Col_rifl,Raggio Ray,Intersezione Intersez,Vettore Normale)
{
Raggio Rif_ray;

  Numrrifl++;

  Create_reflection_dir(Ray.Direzione,Normale,Rif_ray.Direzione);
  Assvet(Rif_ray.Start,Intersez.Posizione);
  Rif_ray.Intensita=Col_rifl[F];
  Rif_ray.Tipo=RIFLESSO;

  if (Intersez.Texture->Finish->Gloss>0)
    Distribuisci(Rif_ray.Direzione,Intersez.Texture->Finish->Gloss);

  (void)Raytrace(Rif_ray,Col_rifl);
}
