#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Intboxes;
extern long int Intboxesok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_box(Tipoprimitiva &Prim)
{
  Prim->Def.Def_box->Centro[X]=0;
  Prim->Def.Def_box->Centro[Y]=0;
  Prim->Def.Def_box->Centro[Z]=0;
  Prim->Def.Def_box->Lati[X]=2;
  Prim->Def.Def_box->Lati[Y]=2;
  Prim->Def.Def_box->Lati[Z]=2;
  Prim->Intersezioni=Intersezioni_box;
  Prim->Normale=Normale_box;
  Prim->ustep=16;
  Prim->vstep=8;
}


void Parse_box(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;

  Prim->Tipo=BOX;
  Prim->Def.Def_box = (Box_prim *) imalloc(sizeof(Box_prim),"Memoria non sufficiente per allocare il box\n");

  Init_box(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case LATI_TOKEN : Parse_vector(Prim->Def.Def_box->Lati); break;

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




boolean Dentro_box(Vettore Pos,Tipoprimitiva Prim)
{
DBL Minx,Miny,Minz,Maxx,Maxy,Maxz;
boolean Risultato;
Vettore Pos1;

  Assvet(Pos1,Pos);
  if (Prim->Prim_trasf!=NULL)
    Trasforma_punto(Pos1,Prim->Prim_trasf->Inv,Pos1);

  Minx=-Prim->Def.Def_box->Lati[X]/2;
  Maxx=Prim->Def.Def_box->Lati[X]/2;
  Miny=-Prim->Def.Def_box->Lati[Y]/2;
  Maxy=Prim->Def.Def_box->Lati[Y]/2;
  Minz=-Prim->Def.Def_box->Lati[Z]/2;
  Maxz=Prim->Def.Def_box->Lati[Z]/2;

  Risultato=( ((Pos1[X]>Minx) &&
               (Pos1[X]<Maxx) &&
               (Pos1[Y]>Miny) &&
               (Pos1[Y]<Maxy) &&
               (Pos1[Z]>Minz) &&
               (Pos1[Z]<Maxz)) ? TRUE : FALSE);

  return (boolean)((Prim->flags&INVERTITA) ? !Risultato : Risultato);
}


void Assegna_bounding_box(Tipoprimitiva Prim)
{
   Prim->flags &= ~INFINITA;
   Prim->Bounding.Min[X]=Prim->Def.Def_box->Centro[X]-Prim->Def.Def_box->Lati[X]/2;
   Prim->Bounding.Min[Y]=Prim->Def.Def_box->Centro[Y]-Prim->Def.Def_box->Lati[Y]/2;
   Prim->Bounding.Min[Z]=Prim->Def.Def_box->Centro[Z]-Prim->Def.Def_box->Lati[Z]/2;
   Prim->Bounding.Max[X]=Prim->Def.Def_box->Centro[X]+Prim->Def.Def_box->Lati[X]/2;
   Prim->Bounding.Max[Y]=Prim->Def.Def_box->Centro[Y]+Prim->Def.Def_box->Lati[Y]/2;
   Prim->Bounding.Max[Z]=Prim->Def.Def_box->Centro[Z]+Prim->Def.Def_box->Lati[Z]/2;
}

void Normale_box(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
  Normale[X]=fabs(Pos[X])/obj->Def.Def_box->Lati[X];
  Normale[Y]=fabs(Pos[Y])/obj->Def.Def_box->Lati[Y];
  Normale[Z]=fabs(Pos[Z])/obj->Def.Def_box->Lati[Z];


  if ( Normale[X] > Normale[Y] )
  {
    Normale[Y]=0;
    if (Normale[X]>Normale[Z])
    {
      Normale[Z]=0;
      Normale[X]=Pos[X];
    }
    else
    {
      Normale[X]=0;
      Normale[Z]=Pos[Z];
    }
  }
  else
  {
    Normale[X]=0;
    if (Normale[Y]>Normale[Z])
    {
      Normale[Z]=0;
      Normale[Y]=Pos[Y];
    }
    else
    {
      Normale[Y]=0;
      Normale[Z]=Pos[Z];
    }
  }
  Normalizza(Normale);
}


byte Intersezioni_box(Raggio Ray,Tipoprimitiva Obj_box,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
DBL Stretch,Sn,Sf,S1,S2,Tempx1,Tempx2,Tempy1,Tempy2,Tempz1,Tempz2;
Box_prim Boxx;
byte Box_int;
int ohits;

  Stretch=1.0;
  if(Obj_box->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_box->Prim_trasf->Inv);
  Mindist*=Stretch;
  Maxdist*=Stretch;

  Intboxes++;
  Boxx=*(Obj_box->Def.Def_box);

  Tempx1=-Boxx.Lati[X]/2.0;
  Tempx2=Boxx.Lati[X]/2.0;
  Tempy1=-Boxx.Lati[Y]/2.0;
  Tempy2=Boxx.Lati[Y]/2.0;
  Tempz1=-Boxx.Lati[Z]/2.0;
  Tempz2=Boxx.Lati[Z]/2.0;
  Box_int=0;

  if (Ray.Direzione[Z]!=0)  //inizio facce front-back
  {
    Sn=(Tempz1-Ray.Start[Z])/Ray.Direzione[Z];
    Sf=(Tempz2-Ray.Start[Z])/Ray.Direzione[Z];
    Ordina (Sn,Sf);
  }

  if (Ray.Direzione[X]!=0)  //inizio facce left-right
  {
    S1=(Tempx1-Ray.Start[X])/Ray.Direzione[X];
    S2=(Tempx2-Ray.Start[X])/Ray.Direzione[X];
    Ordina(S1,S2);
    if (S1>Sn) Sn=S1;
    if (S2<Sf) Sf=S2;
    if (Sn>Sf) return 0;
  }

  if (Ray.Direzione[Y]!=0)  //inizio facce down-up
  {
    S1=(Tempy1-Ray.Start[Y])/Ray.Direzione[Y];
    S2=(Tempy2-Ray.Start[Y])/Ray.Direzione[Y];
    Ordina(S1,S2);
    if (S1>Sn) Sn=S1;
    if (S2<Sf) Sf=S2;
  }

  if (Sn>Sf) return 0;

  if (!Tutte)
  {
    if ((Sn>Mindist) && (Sn<Maxdist))
    {
      Box_int++;
      Intboxesok++;
      Int[0].Parametro=Maxdist=Sn;
      Int[0].Posizione[X]=Ray.Start[X]+Sn*Ray.Direzione[X];
      Int[0].Posizione[Y]=Ray.Start[Y]+Sn*Ray.Direzione[Y];
      Int[0].Posizione[Z]=Ray.Start[Z]+Sn*Ray.Direzione[Z];
      Int[0].Int_prim=Obj_box;
    }
    if ((Sf>Mindist) && (Sf<Maxdist))
    {
      Intboxesok++;
      Int[0].Parametro=Sf/Stretch;
      Int[0].Posizione[X]=Ray.Start[X]+Sf*Ray.Direzione[X];
      Int[0].Posizione[Y]=Ray.Start[Y]+Sf*Ray.Direzione[Y];
      Int[0].Posizione[Z]=Ray.Start[Z]+Sf*Ray.Direzione[Z];
      Int[0].Int_prim=Obj_box;
      return 1;
    }
    if (Box_int>0)
    {
      Int[0].Parametro/=Stretch;
      return 1;
    }

  }
  else
  {
    ohits=Numhits;
    if ((Sn < Maxdist) && (Sn > Mindist))
    {
      Intboxesok++;
      Int[Numhits].Parametro=Sn/Stretch;
      Int[Numhits].Posizione[X]=Ray.Start[X]+Sn*Ray.Direzione[X];
      Int[Numhits].Posizione[Y]=Ray.Start[Y]+Sn*Ray.Direzione[Y];
      Int[Numhits].Posizione[Z]=Ray.Start[Z]+Sn*Ray.Direzione[Z];
      Int[Numhits].Int_prim=Obj_box;
      Numhits++;
    }
    if ((Sf < Maxdist) && (Sf > Mindist))
    {
      Intboxesok++;
      Int[Numhits].Parametro=Sf/Stretch;
      Int[Numhits].Posizione[X]=Ray.Start[X]+Sf*Ray.Direzione[X];
      Int[Numhits].Posizione[Y]=Ray.Start[Y]+Sf*Ray.Direzione[Y];
      Int[Numhits].Posizione[Z]=Ray.Start[Z]+Sf*Ray.Direzione[Z];
      Int[Numhits].Int_prim=Obj_box;
      Numhits++;
    }
    return(Numhits-ohits);
  }
  return 0;
}
