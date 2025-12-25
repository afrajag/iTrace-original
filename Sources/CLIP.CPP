#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Punt_int Hits;
extern int Numhits;

byte Convalida_Clip(Tipoprimitiva Prim,Punt_int Dest,Punt_int Sorg,int Nsorg,boolean Tutte)
{
byte i,j;
boolean Copy_flag;
Vettore Vet;
DBL Maxdist;


  Maxdist=1.0e10;
  j=0;

  for (i=0; i<Nsorg ; i++)
  {
    if (Sorg[i].Int_prim->Prim_trasf!=NULL)
      Trasforma_punto(Vet,Sorg[i].Int_prim->Prim_trasf->Dir,Sorg[i].Posizione);
    else
      Assvet (Vet,Sorg[i].Posizione);

    // vet si trova nello spazio globale

    Copy_flag=TRUE;  //assumi che questa intersezione e' buona
    if ( (Sorg[i].Parametro>Maxdist) || (!Dentro_oggetto(Vet,NULL,Prim->Clip)) )
      Copy_flag=FALSE;   // Non copiare L'int.

    if (Copy_flag)
    {
      if (Tutte)
      {
        Dest[j]=Sorg[i];
        j++;
      }
      else
      {
        Dest[0]=Sorg[i];
        j=1;
        Maxdist=Sorg[i].Parametro;  //aggiorna la dist
      }
    }
  }
  return(j);
}


byte Intersezioni_Clip(Raggio Ray,Tipoprimitiva Obj,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
Punt_int Subint;
byte j,i;

  Subint=(Punt_int)malloc(256*sizeof(Intersezione));

  Numhits=0;
  j=Obj->Clip_int(Ray,Obj,Subint,Mindist,Maxdist,TRUE);
  if (j==0)
  {
    free(Subint);
    return 0;
  }

  i=Convalida_Clip(Obj,Int,Subint,j,Tutte);

  free(Subint);
  return i;
}

