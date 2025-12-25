#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Intsfere;
extern long int Intsfereok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_sfera(Tipoprimitiva &Prim)
{
  Prim->Def.Def_sfera->Centro[X]=0.0;
  Prim->Def.Def_sfera->Centro[Y]=0.0;
  Prim->Def.Def_sfera->Centro[Z]=0.0;
  Prim->Def.Def_sfera->Raggio=1.0;
  Prim->Intersezioni=Intersezioni_sfera;
  Prim->Normale=Normale_sfera;
  Prim->ustep=16;
  Prim->vstep=8;
}


void Parse_sfera(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
static Tipoprimitiva Appoprim;
Vettore Vet;
Trasformazione Tmp;

  Appoprim=Prim;

  Prim->Tipo=SFERA;
  Prim->Def.Def_sfera = (Sfera_prim*) imalloc(sizeof(Sfera_prim),"Memoria non sufficiente per allocare la sfera\n");
  Init_sfera(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case RAGGIO_TOKEN : Prim->Def.Def_sfera->Raggio=Parse_float(); break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Unget_token();
        Exit_flag=TRUE;
      break;
    }
  }

  Parse_obj_modifier(Prim);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case GRAFFA_CHIUSA_TOKEN :
        Exit_flag=TRUE;
      break;
      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;
      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }
}


void Normale_sfera(Vettore Pos,Tipoprimitiva Prim,Vettore Normale)
{
  Assvet(Normale,Pos);
  Normalizza(Normale);
}


boolean Dentro_sfera(Vettore Pos,Tipoprimitiva Prim)
{
DBL Len;
boolean Risultato;
Vettore Pos1;

  Assvet(Pos1,Pos);
  if (Prim->Prim_trasf!=NULL)
    Trasforma_punto(Pos1,Prim->Prim_trasf->Inv,Pos1);

  Len=Scaprd(Pos1,Pos1);
  Risultato=(Len < Prim->Def.Def_sfera->Raggio_2);
  if (Prim->flags&INVERTITA) return (boolean)(! Risultato);
  else return Risultato;
}


void Assegna_bounding_sfera(Tipoprimitiva Prim)
{
   Prim->flags &= ~INFINITA;
   Prim->Bounding.Min[X]=-Prim->Def.Def_sfera->Raggio;
   Prim->Bounding.Min[Y]=-Prim->Def.Def_sfera->Raggio;
   Prim->Bounding.Min[Z]=-Prim->Def.Def_sfera->Raggio;
   Prim->Bounding.Max[X]=Prim->Def.Def_sfera->Raggio;
   Prim->Bounding.Max[Y]=Prim->Def.Def_sfera->Raggio;
   Prim->Bounding.Max[Z]=Prim->Def.Def_sfera->Raggio;
}


byte Intersezioni_sfera(Raggio Ray,Tipoprimitiva Obj_sfera,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
  DBL Stretch,b,c,d,S1,S2;
  Sfera_prim Sfer;
  byte Int_sf;
  int ohits;

  Stretch=1.0;
  if(Obj_sfera->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_sfera->Prim_trasf->Inv);
  Mindist*=Stretch;
  Maxdist*=Stretch;

  Intsfere++;
  Sfer=*(Obj_sfera->Def.Def_sfera);
  b=Scaprd(Ray.Start,Ray.Direzione);
  c=Scaprd(Ray.Start,Ray.Start)-Sfer.Raggio_2;

  d=b*b-c;

  if (d > 0)
  {
    d=sqrt(d);
    S1=(-b-d);
    S2=(-b+d);
    Int_sf=0;

    if (!Tutte)
    {
      if ((S1 < Maxdist) && (S1 > Mindist))
      {
        Intsfereok++;
        Int_sf++;
        Int[0].Parametro=Maxdist=S1;
        Int[0].Posizione[X]=Ray.Start[X]+S1*Ray.Direzione[X];
        Int[0].Posizione[Y]=Ray.Start[Y]+S1*Ray.Direzione[Y];
        Int[0].Posizione[Z]=Ray.Start[Z]+S1*Ray.Direzione[Z];
        Int[0].Int_prim=Obj_sfera;
      }

      if ((S2 < Maxdist) && (S2 > Mindist))
      {
        Intsfereok++;
        Int[0].Parametro=S2/Stretch;
        Int[0].Posizione[X]=Ray.Start[X]+S2*Ray.Direzione[X];
        Int[0].Posizione[Y]=Ray.Start[Y]+S2*Ray.Direzione[Y];
        Int[0].Posizione[Z]=Ray.Start[Z]+S2*Ray.Direzione[Z];
        Int[0].Int_prim=Obj_sfera;
        return 1;
      }
      if (Int_sf)
      {
        Int[0].Parametro/=Stretch;
        return 1;
      }
    }
    else
    {
      ohits=Numhits;
      if ((S1 < Maxdist) && (S1 > Mindist))
      {
        Intsfereok++;
        Int[Numhits].Parametro=S1/Stretch;
        Int[Numhits].Posizione[X]=Ray.Start[X]+S1*Ray.Direzione[X];
        Int[Numhits].Posizione[Y]=Ray.Start[Y]+S1*Ray.Direzione[Y];
        Int[Numhits].Posizione[Z]=Ray.Start[Z]+S1*Ray.Direzione[Z];
        Int[Numhits].Int_prim=Obj_sfera;
        Numhits++;
      }
      if ((S2 < Maxdist) && (S2 > Mindist))
      {
        Intsfereok++;
        Int[Numhits].Parametro=S2/Stretch;
        Int[Numhits].Posizione[X]=Ray.Start[X]+S2*Ray.Direzione[X];
        Int[Numhits].Posizione[Y]=Ray.Start[Y]+S2*Ray.Direzione[Y];
        Int[Numhits].Posizione[Z]=Ray.Start[Z]+S2*Ray.Direzione[Z];
        Int[Numhits].Int_prim=Obj_sfera;
        Numhits++;
      }
      return(Numhits-ohits);
    }

  }
  return 0;
}
