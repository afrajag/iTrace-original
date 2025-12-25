#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Intquad;
extern long int Intquadok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_quadrica(Tipoprimitiva &Prim)
{
  Prim->Def.Def_quadrica->Term_2[X]=1;
  Prim->Def.Def_quadrica->Term_2[Y]=1;
  Prim->Def.Def_quadrica->Term_2[Z]=1;
  Prim->Def.Def_quadrica->Term_mix[X]=0;
  Prim->Def.Def_quadrica->Term_mix[Y]=0;
  Prim->Def.Def_quadrica->Term_mix[Z]=0;
  Prim->Def.Def_quadrica->Term[X]=0;
  Prim->Def.Def_quadrica->Term[Y]=0;
  Prim->Def.Def_quadrica->Term[Z]=0;
  Prim->Def.Def_quadrica->Costante=-1;
  Prim->Intersezioni=Intersezioni_quadrica;
  Prim->Normale=Normale_quadrica;
  Prim->ustep=16;
  Prim->vstep=8;
}


void Parse_quadrica(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;

  Prim->Tipo=QUADRICA;
  Prim->Def.Def_quadrica = (Quadrica_prim *) imalloc(sizeof(Quadrica_prim),"Memoria non sufficiente per allocare la quadrica\n");
  Init_quadrica(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Parse_vector(Prim->Def.Def_quadrica->Term_2);
  Parse_vector(Prim->Def.Def_quadrica->Term_mix);
  Parse_vector(Prim->Def.Def_quadrica->Term);
  Prim->Def.Def_quadrica->Costante=Parse_float();

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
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


boolean Dentro_quadrica(Vettore Pos,Tipoprimitiva Prim)
{
Vettore New_point,Pos1;
DBL Result;

  Assvet(Pos1,Pos);
  if (Prim->Prim_trasf!=NULL)
    Trasforma_punto(Pos1,Prim->Prim_trasf->Inv,Pos1);

  New_point[X]=Pos1[X]*Pos1[X];
  New_point[Y]=Pos1[Y]*Pos1[Y];
  New_point[Z]=Pos1[Z]*Pos1[Z];

  Result = Scaprd( New_point, Prim->Def.Def_quadrica->Term_2) +
            Prim->Def.Def_quadrica->Term_mix[X]*Pos1[X]*Pos1[Y]  +
            Prim->Def.Def_quadrica->Term_mix[Y]*Pos1[X]*Pos1[Z]  +
            Prim->Def.Def_quadrica->Term_mix[Z]*Pos1[Y]*Pos1[Z]  +
            Scaprd(Pos1, Prim->Def.Def_quadrica->Term) +
            Prim->Def.Def_quadrica->Costante;

  return (boolean)(((Prim->flags&INVERTITA) ? !(Result < 1.0e-4) : (Result < 1.0e-4)));
}

void Assegna_bounding_quadrica(Tipoprimitiva Prim)
{
  Prim->flags |= INFINITA;
}


void Normale_quadrica(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
Quadrica_prim *Quad;
Vettore Derivative_linear;
DBL Len;

   Quad=obj->Def.Def_quadrica;

   Mulvet(Derivative_linear, 2.0 , Quad->Term_2);

   Normale[X]=Derivative_linear[X]*Pos[X];
   Normale[Y]=Derivative_linear[Y]*Pos[Y];
   Normale[Z]=Derivative_linear[Z]*Pos[Z];

   Addvet(Normale ,Normale ,Quad->Term);

   Normale[X]+=(Quad->Term_mix[X] * Pos[Y] + Quad->Term_mix[Y] * Pos[Z]);

   Normale[Y]+=(Quad->Term_mix[X] * Pos[X] + Quad->Term_mix[Z] * Pos[Z]);



   Len = Normale[X] * Normale[X]+Normale[Y] * Normale[Y]+Normale[Z] * Normale[Z];

   Len = sqrt(Len);
   if (Len == 0.0)
   {
     Normale[X] = 1.0;
     Normale[Y] = 0.0;
     Normale[Z] = 0.0;
   }
   else Mulvet(Normale ,1/Len,Normale);
}

byte Intersezioni_quadrica(Raggio Ray,Tipoprimitiva Obj_quad,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
#define QU Obj_quad->Def.Def_quadrica
DBL a,b,c,d,S1,S2,Stretch;
int ohits;
byte Int_quad;

  Stretch=1.0;
  if(Obj_quad->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_quad->Prim_trasf->Inv);
  Mindist*=Stretch;
  Maxdist*=Stretch;

  Intquad++;
  a=QU->Term_2[X]*Ray.Direzione[X]*Ray.Direzione[X]+
    QU->Term_2[Y]*Ray.Direzione[Y]*Ray.Direzione[Y]+
    QU->Term_2[Z]*Ray.Direzione[Z]*Ray.Direzione[Z]+
    2*QU->Term_mix[X]*Ray.Direzione[X]*Ray.Direzione[Y]+
    2*QU->Term_mix[Z]*Ray.Direzione[X]*Ray.Direzione[Z]+
    2*QU->Term_mix[Y]*Ray.Direzione[Y]*Ray.Direzione[Z];

  b=2*(QU->Term_2[X]*Ray.Start[X]*Ray.Direzione[X]+
       QU->Term_2[Y]*Ray.Start[Y]*Ray.Direzione[Y]+
       QU->Term_2[Z]*Ray.Start[Z]*Ray.Direzione[Z]+
       QU->Term_mix[X]*(Ray.Start[X]*Ray.Direzione[Y]+Ray.Start[Y]*Ray.Direzione[X])+
       QU->Term_mix[Z]*(Ray.Start[X]*Ray.Direzione[Z]+Ray.Start[Z]*Ray.Direzione[X])+
       QU->Term_mix[Y]*(Ray.Start[Y]*Ray.Direzione[Z]+Ray.Start[Z]*Ray.Direzione[Y])+
       QU->Term[X]*Ray.Direzione[X]+
       QU->Term[Y]*Ray.Direzione[Y]+
       QU->Term[Z]*Ray.Direzione[Z]);

  c=QU->Term_2[X]*Ray.Start[X]*Ray.Start[X]+
    QU->Term_2[Y]*Ray.Start[Y]*Ray.Start[Y]+
    QU->Term_2[Z]*Ray.Start[Z]*Ray.Start[Z]+
    2*(QU->Term_mix[X]*Ray.Start[X]*Ray.Start[Y]+
       QU->Term_mix[Z]*Ray.Start[X]*Ray.Start[Z]+
       QU->Term_mix[Y]*Ray.Start[Y]*Ray.Start[Z]+
       QU->Term[X]*Ray.Start[X]+
       QU->Term[Y]*Ray.Start[Y]+
       QU->Term[Z]*Ray.Start[Z])+QU->Costante;

  d=b*b-4*a*c;

  if (d>0)
  {
    d=sqrt(d);
    S1=(-b-d)/(2*a);
    S2=(-b+d)/(2*a);
    Int_quad=0;

    if (!Tutte)
    {
      if ((S1 < Maxdist) && (S1 > Mindist))
      {
        Intquadok++;
        Int_quad++;
        Int[0].Parametro=Maxdist=S1;
        Int[0].Posizione[X]=Ray.Start[X]+S1*Ray.Direzione[X];
        Int[0].Posizione[Y]=Ray.Start[Y]+S1*Ray.Direzione[Y];
        Int[0].Posizione[Z]=Ray.Start[Z]+S1*Ray.Direzione[Z];
        Int[0].Int_prim=Obj_quad;
      }

      if ((S2 < Maxdist) && (S2 > Mindist))
      {
        Intquadok++;
        Int[0].Parametro=Maxdist=S2/Stretch;
        Int[0].Posizione[X]=Ray.Start[X]+S2*Ray.Direzione[X];
        Int[0].Posizione[Y]=Ray.Start[Y]+S2*Ray.Direzione[Y];
        Int[0].Posizione[Z]=Ray.Start[Z]+S2*Ray.Direzione[Z];
        Int[0].Int_prim=Obj_quad;
        return 1;
      }
      if (Int_quad)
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
        Intquadok++;
        Int[Numhits].Parametro=Maxdist=S1/Stretch;
        Int[Numhits].Posizione[X]=Ray.Start[X]+S1*Ray.Direzione[X];
        Int[Numhits].Posizione[Y]=Ray.Start[Y]+S1*Ray.Direzione[Y];
        Int[Numhits].Posizione[Z]=Ray.Start[Z]+S1*Ray.Direzione[Z];
        Int[Numhits].Int_prim=Obj_quad;
        Numhits++;
      }
      if ((S2 < Maxdist) && (S2 > Mindist))
      {
        Intquadok++;
        Int[Numhits].Parametro=Maxdist=S2/Stretch;
        Int[Numhits].Posizione[X]=Ray.Start[X]+S2*Ray.Direzione[X];
        Int[Numhits].Posizione[Y]=Ray.Start[Y]+S2*Ray.Direzione[Y];
        Int[Numhits].Posizione[Z]=Ray.Start[Z]+S2*Ray.Direzione[Z];
        Int[Numhits].Int_prim=Obj_quad;
        Numhits++;
      }
      return(Numhits-ohits);
    }
  }
  return 0;
}
