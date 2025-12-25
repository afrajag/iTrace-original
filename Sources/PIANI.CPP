#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Intpiani;
extern long int Intpianiok;
extern Punt_int Hits;
extern int Numhits;
extern Osservatore *Oss;
extern char *Key_stringa;

void Init_piano(Tipoprimitiva &Prim)
{
  Prim->Def.Def_piano->Normale[X]=0;
  Prim->Def.Def_piano->Normale[Y]=1;
  Prim->Def.Def_piano->Normale[Z]=0;
  Prim->Def.Def_piano->Centro[X]=0;
  Prim->Def.Def_piano->Centro[Y]=0;
  Prim->Def.Def_piano->Centro[Z]=0;
  Prim->Intersezioni=Intersezioni_piano;
  Prim->Normale=Normale_piano;
  Prim->ustep=16;
  Prim->vstep=8;
}


void Parse_piano(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;


  Prim->Tipo=PIANO;
  Prim->Def.Def_piano = (Piano_prim *) imalloc(sizeof(Piano_prim),"Memoria non sufficiente per allocare il piano\n");
  Init_piano(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case NORMALE_TOKEN : Parse_vector(Prim->Def.Def_piano->Normale); break;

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


boolean Dentro_piano(Vettore Pos,Tipoprimitiva Prim)
{
  DBL Len;
  boolean Risultato;
  Vettore Pos1;

  Assvet(Pos1,Pos);
  if (Prim->Prim_trasf!=NULL)
    Trasforma_punto(Pos1,Prim->Prim_trasf->Inv,Pos1);

  Len=Scaprd(Pos1,Prim->Def.Def_piano->Normale);
  Risultato=(Len <= 0.0);
  return (boolean)((Prim->flags&INVERTITA) ? !Risultato : Risultato);
}


void Assegna_bounding_piano(Tipoprimitiva Prim)
{
  Prim->flags |= INFINITA;
}


void Normale_piano(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
  Assvet(Normale,obj->Def.Def_piano->Normale);
}

byte Intersezioni_piano(Raggio Ray,Tipoprimitiva Obj_piano,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
int i;
DBL Scabn,s,Stretch;
Piano_prim Pian;

  Stretch=1.0;
  if(Obj_piano->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_piano->Prim_trasf->Inv);
  Maxdist*=Stretch;
  Mindist*=Stretch;

  Intpiani++;
  Pian=*(Obj_piano->Def.Def_piano);
  Scabn=Scaprd(Ray.Direzione,Pian.Normale);
  if (Scabn == 0.0)
    return 0;

  s=-Scaprd(Ray.Start,Pian.Normale)/Scabn;

  if ( (s > Maxdist) || ( s < Mindist) )
    return 0;

  Intpianiok++;
  if (Tutte)
  {
    i=Numhits;
    Numhits++;
  }
  else
    i=0;

  Int[i].Parametro=s/Stretch;
  Int[i].Posizione[X]=Ray.Start[X]+s*Ray.Direzione[X];
  Int[i].Posizione[Y]=Ray.Start[Y]+s*Ray.Direzione[Y];
  Int[i].Posizione[Z]=Ray.Start[Z]+s*Ray.Direzione[Z];
  Int[i].Int_prim=Obj_piano;
  return 1;
}
