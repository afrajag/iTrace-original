#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Mondo *World;
extern Osservatore *Oss;
extern Punt_int Hits;
extern int Numhits;


void Elabora_intersez(Raggio Ray,Intersezione Intersez,Tipocolore Col)
{
Tipocolore Dummy;

  if (Intersez.Int_prim==NULL)
  {
    if (World->Back_text==NULL)
    {
      Col[R]=World->Colore_sfondo[R];
      Col[G]=World->Colore_sfondo[G];
      Col[B]=World->Colore_sfondo[B];
    }
    else
    {
      Intersez.Texture=World->Back_text;
      Assvet(Intersez.Posizione,Ray.Direzione);
      Assegna_text(Intersez,Intersez.Texture->Pattern,Col,Dummy);
    }
  }
  else
    World->Shade(Intersez,Ray,Col);

  // effetti atmosferici ;

  if (World->Arcobaleno!=NULL)
    Arcobaleno(Ray,Intersez,Col);

  if (World->Fog_present)
    Fog(Intersez,Col);

  if (World->Mist_present)
    Mist(Ray,Intersez,Col);

  if (World->Scatter!=NULL)
    Scatter(Ray,Intersez,Col);

}


void Ricerca_intersezione_BF(Raggio Ray)
{
Tipoprimitiva Punt_prim;
int Trov;

  Hits[0].Parametro=1.0e8;
  Hits[0].Int_prim=NULL;
  Trov=0;

  Punt_prim=World->Primitive;
  while (Punt_prim!=NULL)
  {
    Trov=Punt_prim->Intersezioni(Ray,Punt_prim,Hits,1.0e-4,Hits[0].Parametro,FALSE);

    Punt_prim=Punt_prim->Prossima_prim;
  }  // while Pun....

}


DBL Raytrace(Raggio &Ray,Tipocolore Colore)
{
Tipocolore Col;
DBL d;

  World->Ricerca_intersezione(Ray);

  if (Hits[0].Int_prim==NULL)
    d=1.0e8;
  else
  {
    //Calcolo la normale;
    Hits[0].Int_prim->Normale(Hits[0].Posizione,Hits[0].Int_prim,Hits[0].Normale);

    //trasformo la normale

    if (Hits[0].Int_prim->Prim_trasf!=NULL)
      Trasforma_normale(Hits[0].Normale,Hits[0].Int_prim->Prim_trasf->Inv);

    if (Hits[0].Int_prim->flags&INVERTITA)
      Mulvet(Hits[0].Normale,-1.0,Hits[0].Normale);

    Hits[0].Interno=((Scaprd(Ray.Direzione,Hits[0].Normale)>0)?TRUE:FALSE);

    //Calcolo dove e' il punto in coordinate world;
    Mulvet(Hits[0].Posizione,Hits[0].Parametro,Ray.Direzione);
    Addvet(Hits[0].Posizione,Ray.Start,Hits[0].Posizione);
    Hits[0].Texture=Hits[0].Int_prim->Texture;
    d=Hits[0].Parametro;
  }

  Elabora_intersez(Ray,Hits[0],Col);
  Colore[R]=Col[R];
  Colore[G]=Col[G];
  Colore[B]=Col[B];

  return d;
}
