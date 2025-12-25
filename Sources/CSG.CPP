#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Intcsg;
extern long int Intcsgok;
extern Punt_int Hits;
extern int Numhits;


boolean Dentro_unione(Vettore Pos,Tipoprimitiva Sub_prim,Tipoprimitiva Prim)
{
Tipoprimitiva Scanprim;

  Scanprim=Prim;
  while (Scanprim!=NULL)
  {
    if (Scanprim!=Sub_prim)
      if (Dentro_oggetto(Pos,Sub_prim,Scanprim)) return(TRUE);
    Scanprim=Scanprim->Prossima_prim;
  }
  return(FALSE);
}

boolean Dentro_intersezione(Vettore Pos,Tipoprimitiva Sub_prim,Tipoprimitiva Prim)
{
Tipoprimitiva Scanprim;

  Scanprim=Prim;
  while (Scanprim!=NULL)
  {
    if (Scanprim!=Sub_prim)
      if (!Dentro_oggetto(Pos,Sub_prim,Scanprim)) return(FALSE);
    Scanprim=Scanprim->Prossima_prim;
  }
  return(TRUE);
}

boolean Dentro_CSG(Vettore Pos,Tipoprimitiva Sub_prim,Tipoprimitiva Prim)
{
boolean Risultato;

  switch(Prim->Def.Def_CSG->Operazione)
  {
    case CSG_UN  :
    case CSG_FU  : Risultato=Dentro_unione(Pos,Sub_prim,Prim->Def.Def_CSG->Primitive); break;
    case CSG_IN  :
    case CSG_DI  : Risultato=Dentro_intersezione(Pos,Sub_prim,Prim->Def.Def_CSG->Primitive); break;
    default : break;
  }
  return (boolean)( ((Prim->flags&INVERTITA) ? !Risultato : Risultato) );
}


boolean Dentro_oggetto(Vettore Pos,Tipoprimitiva Sub_prim,Tipoprimitiva Prim)
{
boolean Risultato;

  switch (Prim->Tipo)
  {
    case SFERA     : Risultato=Dentro_sfera(Pos,Prim); break;
    case PIANO     : Risultato=Dentro_piano(Pos,Prim); break;
    case TUBO      : Risultato=Dentro_tubo(Pos,Prim); break;
    case CONO      : Risultato=Dentro_cono(Pos,Prim); break;
    case BOX       : Risultato=Dentro_box(Pos,Prim); break;
    case QUADRICA  : Risultato=Dentro_quadrica(Pos,Prim); break;
    case TORO      : Risultato=Dentro_toro(Pos,Prim); break;
    case HF        : Risultato=Dentro_hf(Pos,Prim); break;
    case BLOB      : Risultato=Dentro_blob(Pos,Prim); break;
    case CSG       : Risultato=Dentro_CSG(Pos,Sub_prim,Prim); break;
    default : break;
  }
  return(Risultato);
}


void Assegna_bounding_unione(Tipoprimitiva Prim)
{
Tipoprimitiva Scan_prim;
Vettore Min,Max;

  Min[X]=0; Min[Y]=0; Min[Z]=0;
  Max[X]=0; Max[Y]=0; Max[Z]=0;

  Scan_prim=Prim->Def.Def_CSG->Primitive;
  while (Scan_prim !=NULL )
  {
    if (!(Scan_prim->flags&INFINITA))
    {
      Min[X]=(Min[X]<=Scan_prim->Bounding.Min[X]) ? Min[X] : Scan_prim->Bounding.Min[X];
      Min[Y]=(Min[Y]<=Scan_prim->Bounding.Min[Y]) ? Min[Y] : Scan_prim->Bounding.Min[Y];
      Min[Z]=(Min[Z]<=Scan_prim->Bounding.Min[Z]) ? Min[Z] : Scan_prim->Bounding.Min[Z];
      Max[X]=(Max[X]>=Scan_prim->Bounding.Max[X]) ? Max[X] : Scan_prim->Bounding.Max[X];
      Max[Y]=(Max[Y]>=Scan_prim->Bounding.Max[Y]) ? Max[Y] : Scan_prim->Bounding.Max[Y];
      Max[Z]=(Max[Z]>=Scan_prim->Bounding.Max[Z]) ? Max[Z] : Scan_prim->Bounding.Max[Z];
    }
    else
    {
      Prim->flags |=INFINITA;
      return;
    }
    Scan_prim=Scan_prim->Prossima_prim;
  }
  Assvet(Prim->Bounding.Min,Min);
  Assvet(Prim->Bounding.Max,Max);
  Prim->flags &= ~INFINITA;
}

void Assegna_bounding_intersezione(Tipoprimitiva Prim)
{
boolean inf;
Tipoprimitiva Scan_prim;
Vettore Min,Max;


  Min[X]=Min[Y]=Min[Z]=-FAR_AWAY;
  Max[X]=Max[Y]=Max[Z]=FAR_AWAY;

  inf=TRUE;

  Scan_prim=Prim->Def.Def_CSG->Primitive;
  while (Scan_prim !=NULL )
  {
    if ((!(Scan_prim->flags&INFINITA)) && (!(Scan_prim->flags&INVERTITA)))
    {
      inf=FALSE;
      Min[X]=MAX(Min[X],Scan_prim->Bounding.Min[X]);
      Min[Y]=MAX(Min[Y],Scan_prim->Bounding.Min[Y]);
      Min[Z]=MAX(Min[Z],Scan_prim->Bounding.Min[Z]);

      Max[X]=MIN(Max[X],Scan_prim->Bounding.Max[X]);
      Max[Y]=MIN(Max[Y],Scan_prim->Bounding.Max[Y]);
      Max[Z]=MIN(Max[Z],Scan_prim->Bounding.Max[Z]);
    }
    Scan_prim=Scan_prim->Prossima_prim;
  }

  Assvet(Prim->Bounding.Min,Min);
  Assvet(Prim->Bounding.Max,Max);
  if (inf)
    Prim->flags |=INFINITA;
  else
    Prim->flags &= ~INFINITA;

}


void Assegna_bounding_CSG(Tipoprimitiva Prim)
{
  switch(Prim->Def.Def_CSG->Operazione)
  {
    case CSG_UN :
    case CSG_FU : Assegna_bounding_unione(Prim); break;
    case CSG_DI :
    case CSG_IN : Assegna_bounding_intersezione(Prim); break;
  }

}


byte Convalida_intersezione(Tipoprimitiva Prim,Punt_int Dest,Punt_int Sorg,int Sdest,int Nsorg,boolean Tutte)
{
byte i,j;
boolean Copy_flag;
Tipoprimitiva Scan_prim;
Vettore Vet;
DBL Maxdist;


  Maxdist=1.0e10;
  j=Sdest;

  for (i=0; i<Nsorg ; i++)
  {
    if (Sorg[i].Int_prim->Prim_trasf!=NULL)
      Trasforma_punto(Vet,Sorg[i].Int_prim->Prim_trasf->Dir,Sorg[i].Posizione);
    else
      Assvet (Vet,Sorg[i].Posizione);

    // vet si trova nello spazio globale

    Copy_flag=TRUE;  //assumi che questa intersezione e' buona
    Scan_prim=Prim->Def.Def_CSG->Primitive;  //punta alla prima prim della CSG
    while ((Scan_prim != NULL) && (Copy_flag)) /*cicla finche' ci sono prim o fino a che l'in
                                                 non e' piu' buona */
    {
      if (Sorg[i].Parametro<=Maxdist) // se l'intersez e' piu vicina dell'ultima
      {
        if (Scan_prim!=Sorg[i].Int_prim)  // se la prim intersecata e' != da quella della CSG
          if (!Dentro_oggetto(Vet,Sorg[i].Int_prim,Scan_prim))  //se stai fuori dall'Ogg.
            Copy_flag=FALSE;   // Non copiare L'int.
      }
      else
        Copy_flag=FALSE;   //se e' piu distante non copiarla
      Scan_prim=Scan_prim->Prossima_prim; //passa alla prossima prim
    }

    if (Copy_flag)
    {
      if (Tutte)
      {
        Dest[Sdest]=Sorg[i];
        Sdest++;
      }
      else
      {
        Dest[0]=Sorg[i];
        Sdest=1;
        Maxdist=Sorg[i].Parametro;  //aggiorna la dist
      }
    }
  }
  return(Sdest-j);
}

byte Convalida_fusione(Tipoprimitiva Prim,Punt_int Dest,Punt_int Sorg,int Sdest,int Nsorg,boolean Tutte)
{
byte i,j;
boolean Copy_flag;
Tipoprimitiva Scan_prim;
Vettore Vet;
DBL Maxdist;

  Maxdist=1.0e10;
  j=Sdest;

  for (i=0; i<Nsorg ; i++)
  {
    if (Sorg[i].Int_prim->Prim_trasf!=NULL)
      Trasforma_punto(Vet,Sorg[i].Int_prim->Prim_trasf->Dir,Sorg[i].Posizione);
    else
      Assvet (Vet,Sorg[i].Posizione);

    // vet si trova nello spazio globale


    Copy_flag=TRUE;  //assumi che questa intersezione e' buona
    Scan_prim=Prim->Def.Def_CSG->Primitive;  //punta alla prima prim della CSG
    while ((Scan_prim != NULL) && (Copy_flag)) /*cicla finche' ci sono prim o fino a che l'in
                                                 non e' piu' buona */
    {
      if (Sorg[i].Parametro<Maxdist) // se l'intersez e' piu vicina dell'ultima
      {
        if (Scan_prim!=Sorg[i].Int_prim)  // se la prim intersecata e' != da quella della CSG
          if (Dentro_oggetto(Vet,Sorg[i].Int_prim,Scan_prim))  //se stai dentro dall'Ogg.
            Copy_flag=FALSE;   // Non copiare L'int.
      }
      else Copy_flag=FALSE;   //se e' piu distante non copiarla
      Scan_prim=Scan_prim->Prossima_prim; //passa alla prossima prim
    }

    if (Copy_flag)
    {
      if (Tutte)
      {
        Dest[Sdest]=Sorg[i];
        Sdest++;
      }
      else
      {
        Dest[0]=Sorg[i];
        Sdest=1;
        Maxdist=Sorg[i].Parametro;  //aggiorna la dist
      }
    }
  }
  return(Sdest-j);
}




byte Intersezioni_fusione(Raggio Ray,Tipoprimitiva Obj_CSG,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
Tipoprimitiva Scan_prim;
Punt_int Subint;
byte j,i,k;

  Subint=(Punt_int)malloc(256*sizeof(Intersezione));
  Intcsg++;

  if (Tutte)
  {
    i=0;
    Scan_prim=Obj_CSG->Def.Def_CSG->Primitive;
    while ( Scan_prim!=NULL )
    {
      Numhits=0;
      j=Scan_prim->Intersezioni(Ray,Scan_prim,Subint,Mindist,Maxdist,TRUE);
      i=i+Convalida_fusione(Obj_CSG,Int,Subint,i,j,TRUE);

      Scan_prim=Scan_prim->Prossima_prim;
    }
    free(Subint);
    return i;
  }
  else
  {
    k=0;
    Scan_prim=Obj_CSG->Def.Def_CSG->Primitive;
    while ( Scan_prim!=NULL )
    {
      Numhits=0;
      j=Scan_prim->Intersezioni(Ray,Scan_prim,Subint,Mindist,Maxdist,TRUE);
      i=Convalida_fusione(Obj_CSG,Int,Subint,0,j,FALSE);
      if (i!=0)
      {
        Maxdist=Int[0].Parametro;
        k=1;
      }
      Scan_prim=Scan_prim->Prossima_prim;
    }
    free(Subint);
    return k;
  }
}




byte Intersezioni_intersezione(Raggio Ray,Tipoprimitiva Obj_CSG,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
Tipoprimitiva Scan_prim;
Punt_int Subint;
byte j,i,k;

  Subint=(Punt_int)malloc(256*sizeof(Intersezione));
  Intcsg++;

  if (Tutte)
  {
    i=0;
    Numhits=0;
    Scan_prim=Obj_CSG->Def.Def_CSG->Primitive;
    j=Scan_prim->Intersezioni(Ray,Scan_prim,Subint,Mindist,Maxdist,TRUE);
    if (j>0)
      i=Convalida_intersezione(Obj_CSG,Int,Subint,0,j,TRUE);

    Scan_prim=Obj_CSG->Def.Def_CSG->Primitive->Prossima_prim;
    while ( Scan_prim!=NULL )
    {
      Numhits=0;
      j=Scan_prim->Intersezioni(Ray,Scan_prim,Subint,Mindist,Maxdist,TRUE);
      if (j>0)
        i=i+Convalida_intersezione(Obj_CSG,Int,Subint,i,j,TRUE);

      Scan_prim=Scan_prim->Prossima_prim;
    }
    free(Subint);
    return i;
  }
  else
  {
    Numhits=0;
    k=0;
    Scan_prim=Obj_CSG->Def.Def_CSG->Primitive;
    j=Scan_prim->Intersezioni(Ray,Scan_prim,Subint,Mindist,Maxdist,TRUE);
    if (j>0)
    {
      i=Convalida_intersezione(Obj_CSG,Int,Subint,0,j,FALSE);
      if (i>0)
      {
        Maxdist=Int[0].Parametro;
        k=1;
      }
    }

    Scan_prim=Obj_CSG->Def.Def_CSG->Primitive->Prossima_prim;
    while (Scan_prim!=NULL)
    {
      Numhits=0;
      j=Scan_prim->Intersezioni(Ray,Scan_prim,Subint,Mindist,Maxdist,TRUE);
      if (j>0)
      {
        i=Convalida_intersezione(Obj_CSG,Int,Subint,0,j,FALSE);
        if (i>0)
        {
          Maxdist=Int[0].Parametro;
          k=1;
        }
      }
      Scan_prim=Scan_prim->Prossima_prim;
    }
    free(Subint);
    return k;
  }
}


byte Intersezioni_unione(Raggio Ray,Tipoprimitiva Obj_CSG,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
Tipoprimitiva Scan_prim;
byte j,i;
Punt_int Subint;

  Subint=(Punt_int)malloc(256*sizeof(Intersezione));
  Intcsg++;

  if (Tutte)
  {
    j=0;
    Numhits=0;
    Scan_prim=Obj_CSG->Def.Def_CSG->Primitive;
    while ( Scan_prim!=NULL )
    {
      j=j+Scan_prim->Intersezioni(Ray,Scan_prim,Int,Mindist,Maxdist,TRUE);
      Scan_prim=Scan_prim->Prossima_prim;
    }
    Intcsgok+=j;
    free(Subint);
    return j;
  }
  else
  {
    i=0;
    Scan_prim=Obj_CSG->Def.Def_CSG->Primitive;
    while ( Scan_prim!=NULL )
    {
      Numhits=0;
      j=Scan_prim->Intersezioni(Ray,Scan_prim,Int,Mindist,Hits[0].Parametro,FALSE);
      if (j>0) i=1;
      Scan_prim=Scan_prim->Prossima_prim;
    }
    free(Subint);
    if (i!=1) return 0;
    Intcsgok++;
    return 1;
  }
}
