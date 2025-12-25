#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Intconi;
extern long int Intconiok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_cono(Tipoprimitiva &Prim)
{
  Prim->Def.Def_cono->Centro[X]=0;
  Prim->Def.Def_cono->Centro[Y]=0;
  Prim->Def.Def_cono->Centro[Z]=0;
  Prim->Def.Def_cono->Raggio1=1;
  Prim->Def.Def_cono->Raggio2=0.5;
  Prim->Def.Def_cono->Altezza=2;
  Prim->Def.Def_cono->Chiuso=FALSE;
  Prim->Def.Def_cono->Infinito=FALSE;
  Prim->Intersezioni=Intersezioni_cono;
  Prim->Normale=Normale_cono;
  Prim->ustep=16;
  Prim->vstep=8;
}


void Parse_cono(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Exit_flag,add;
Vettore Vet,Base,Apice,Axis;
Trasformazione Tmp;


  Prim->Tipo=CONO;
  Prim->Def.Def_cono = (Cono_prim *)imalloc(sizeof(Cono_prim),"Memoria non sufficiente per allocare il cono\n");

  Init_cono(Prim);
  Base[X]=0;
  Base[Y]=-1.0;
  Base[Z]=0;
  Apice[X]=0;
  Apice[Y]=1.0;
  Apice[Z]=0;
  add=FALSE;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case APICE_TOKEN : Parse_vector(Apice); break;
      case BASE_TOKEN : Parse_vector(Base); break;
      case R_APICE_TOKEN : Prim->Def.Def_cono->Raggio2=Parse_float(); break;
      case R_BASE_TOKEN : Prim->Def.Def_cono->Raggio1=Parse_float(); break;

      case CHIUSO_TOKEN : Prim->Def.Def_cono->Chiuso=TRUE; break;
      case INFINITO_TOKEN : Prim->Def.Def_cono->Infinito=TRUE; break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Unget_token();
        Exit_flag=TRUE;
      break;
    }
  }

  Subvet(Axis,Apice,Base);  //asse
  if (Prim->Def.Def_cono->Raggio2>Prim->Def.Def_cono->Raggio1)
  {
    Ordina(Prim->Def.Def_cono->Raggio2,Prim->Def.Def_cono->Raggio1);
    add=TRUE;
  }

  Prim->Def.Def_tubo->Altezza=Lungvet(Axis); //altezza
  // Raggio1  -> Base
  // Raggio2  -> apex

  Trasf_init(Prim->Prim_trasf);

  Vet[X]=0;
  Vet[Y]=Lungvet(Axis)/2;
  Vet[Z]=0;

  Componi_traslazione(Tmp,Vet);
  Componi_trasf(*(Prim->Prim_trasf),*(Prim->Prim_trasf),Tmp);

  Normalizza(Axis);
  Trova_rotazione(Axis,Vet);
  if (add==TRUE) Vet[X]=Vet[X]-PI;
  Mulvet(Vet,180.0/PI,Vet); //rotazione
  Componi_rotazione(Tmp,Vet);
  Componi_trasf(*(Prim->Prim_trasf),*(Prim->Prim_trasf),Tmp);

  Componi_traslazione(Tmp,Base);
  Componi_trasf(*(Prim->Prim_trasf),*(Prim->Prim_trasf),Tmp);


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


boolean Dentro_cono(Vettore Pos,Tipoprimitiva Prim)
{
DBL Len,Raggio;
boolean Risultato;
Vettore Pos1;

  Assvet(Pos1,Pos);
  if (Prim->Prim_trasf!=NULL)
    Trasforma_punto(Pos1,Prim->Prim_trasf->Inv,Pos1);

  if ((Pos1[Y]<-Prim->Def.Def_cono->Altezzadiv2) || (Pos1[Y]>Prim->Def.Def_cono->Altezzadiv2))
    return FALSE;

  Len=Pos1[X]*Pos1[X]+Pos1[Z]*Pos1[Z];
  Raggio=((Pos1[Y]+Prim->Def.Def_cono->Altezzadiv2)*Prim->Def.Def_cono->a)+Prim->Def.Def_cono->Raggio1;
  Raggio=Raggio*Raggio;

  Risultato=(Len < Raggio);
  if (Prim->flags&INVERTITA) return (boolean)(! Risultato);
  else return Risultato;
}


void Assegna_bounding_cono(Tipoprimitiva Prim)
{
DBL rag;

   if (!Prim->Def.Def_cono->Infinito)
   {
     Prim->flags &= ~INFINITA;
     rag=max(Prim->Def.Def_cono->Raggio1,Prim->Def.Def_cono->Raggio2);
     Prim->Bounding.Min[X]=-rag;
     Prim->Bounding.Min[Y]=-Prim->Def.Def_cono->Altezza/2.0;
     Prim->Bounding.Min[Z]=-rag;
     Prim->Bounding.Max[X]=rag;
     Prim->Bounding.Max[Y]=Prim->Def.Def_cono->Altezza/2.0;
     Prim->Bounding.Max[Z]=rag;
   }
   else
     Prim->flags |= INFINITA;

}

void Normale_cono(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
   if  ( (Pos[Y]>=(obj->Def.Def_cono->Altezzadiv2-EPSILON)) ||
          (Pos[Y]<=(-obj->Def.Def_cono->Altezzadiv2+EPSILON))
       )
   {
     Normale[X]=0;
     Normale[Z]=0;
     Normale[Y]=Pos[Y];
     Normalizza(Normale);
     return;
   }

   Normale[X]=Pos[X];
   Normale[Z]=Pos[Z];
   Normale[Y]=0;
   Normalizza(Normale);
   Mulvet(Normale,1/sqrt(1-(obj->Def.Def_cono->Normaley*obj->Def.Def_cono->Normaley)),Normale);
   Normale[Y]=obj->Def.Def_cono->Normaley;
}


byte Intersezioni_cono(Raggio Ray,Tipoprimitiva Obj_cono,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
Cono_prim Con;
Vettore Vet;
DBL Alt,a,b,c,d,S1,S2,S3,S4,Stretch;
int ohits;
byte Int_cono;

  Stretch=1.0;
  if(Obj_cono->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_cono->Prim_trasf->Inv);
  Mindist*=Stretch;
  Maxdist*=Stretch;

  Intconi++;
  Con=*(Obj_cono->Def.Def_cono);
  a=Con.a*Con.a*Ray.Direzione[Y]*Ray.Direzione[Y]-Ray.Direzione[X]*Ray.Direzione[X]-Ray.Direzione[Z]*Ray.Direzione[Z];
  b=2*(Con.a*Con.a*Ray.Start[Y]*Ray.Direzione[Y]+Con.a*Con.b*Ray.Direzione[Y]-Ray.Start[X]*Ray.Direzione[X]-
    Ray.Start[Z]*Ray.Direzione[Z]);
  c=(Con.a*Ray.Start[Y]+Con.b)*(Con.a*Ray.Start[Y]+Con.b)-Ray.Start[X]*Ray.Start[X]-Ray.Start[Z]*Ray.Start[Z];
  d=b*b-4*a*c;

  Int_cono=0;

  if (!Tutte)
  {
    if ((d>0.0) && (a!=0.0))
    {
      d=sqrt(d);
      S1=(-b-d)/(2*a);
      S2=(-b+d)/(2*a);

      if ((S1>Mindist) && (S1<Maxdist))
      {
        Alt=Ray.Start[Y]+S1*Ray.Direzione[Y];
        if (((Alt<Con.Altezzadiv2) && (Alt>-Con.Altezzadiv2)) || (Con.Infinito))
        {
          Int_cono++;
          Intconiok++;
          Int[0].Parametro=Maxdist=S1;
          Int[0].Posizione[X]=Ray.Start[X]+S1*Ray.Direzione[X];
          Int[0].Posizione[Y]=Ray.Start[Y]+S1*Ray.Direzione[Y];
          Int[0].Posizione[Z]=Ray.Start[Z]+S1*Ray.Direzione[Z];
          Int[0].Int_prim=Obj_cono;
        }
      }

      if ((S2>Mindist) && (S2<Maxdist))
      {
        Alt=Ray.Start[Y]+S2*Ray.Direzione[Y];
        if (((Alt<Con.Altezzadiv2) && (Alt>-Con.Altezzadiv2)) || (Con.Infinito))
        {
          Int_cono++;
          Intconiok++;
          Int[0].Parametro=Maxdist=S2;
          Int[0].Posizione[X]=Ray.Start[X]+S2*Ray.Direzione[X];
          Int[0].Posizione[Y]=Ray.Start[Y]+S2*Ray.Direzione[Y];
          Int[0].Posizione[Z]=Ray.Start[Z]+S2*Ray.Direzione[Z];
          Int[0].Int_prim=Obj_cono;
        }
      }
    }

    if ((Con.Chiuso) && (!Con.Infinito))
    {
      if (Ray.Direzione[Y]!=0)
      {
        S3=(Con.Altezzadiv2-Ray.Start[Y])/Ray.Direzione[Y];
        Vet[X]=Ray.Start[X]+S3*Ray.Direzione[X];
        Vet[Y]=Ray.Start[Y]+S3*Ray.Direzione[Y];
        Vet[Z]=Ray.Start[Z]+S3*Ray.Direzione[Z];
        a=Vet[X]*Vet[X]+Vet[Z]*Vet[Z];
        if ((a<=(Con.Raggio2*Con.Raggio2)) && (S3<Maxdist) && (S3>Mindist))
        {
          Int_cono++;
          Intconiok++;
          Int[0].Parametro=Maxdist=S3;
          Assvet(Int[0].Posizione,Vet);
          Int[0].Int_prim=Obj_cono;
        }

        S4=(-Con.Altezzadiv2-Ray.Start[Y])/Ray.Direzione[Y];
        Vet[X]=Ray.Start[X]+S4*Ray.Direzione[X];
        Vet[Y]=Ray.Start[Y]+S4*Ray.Direzione[Y];
        Vet[Z]=Ray.Start[Z]+S4*Ray.Direzione[Z];
        a=Vet[X]*Vet[X]+Vet[Z]*Vet[Z];
        if ((a<=(Con.Raggio1*Con.Raggio1)) && (S4<Maxdist) && (S4>Mindist))
        {
          Int_cono++;
          Intconiok++;
          Int[0].Parametro=S4;
          Assvet(Int[0].Posizione,Vet);
          Int[0].Int_prim=Obj_cono;
        }
      }

    }
    if (Int_cono>0)
    {
      Int[0].Parametro/=Stretch;
      return 1;
    }

  }
  else
  {
    ohits=Numhits;

    if ((d>0.0) && (a!=0.0))
    {
      d=sqrt(d);
      S1=(-b-d)/(2*a);
      S2=(-b+d)/(2*a);

      if ((S1>Mindist) && (S1<Maxdist))
      {
        Alt=Ray.Start[Y]+S1*Ray.Direzione[Y];
        if (((Alt<Con.Altezzadiv2) && (Alt>-Con.Altezzadiv2)) || (Con.Infinito))
        {
          Intconiok++;
          Int[Numhits].Parametro=S1/Stretch;
          Int[Numhits].Posizione[X]=Ray.Start[X]+S1*Ray.Direzione[X];
          Int[Numhits].Posizione[Y]=Alt;
          Int[Numhits].Posizione[Z]=Ray.Start[Z]+S1*Ray.Direzione[Z];
          Int[Numhits].Int_prim=Obj_cono;
          Numhits++;
        }
      }
      if ((S2>Mindist) && (S2<Maxdist))
      {
        Alt=Ray.Start[Y]+S2*Ray.Direzione[Y];
        if (((Alt<Con.Altezzadiv2) && (Alt>-Con.Altezzadiv2)) || (Con.Infinito))
        {
          Intconiok++;
          Int[Numhits].Parametro=S2/Stretch;
          Int[Numhits].Posizione[X]=Ray.Start[X]+S2*Ray.Direzione[X];
          Int[Numhits].Posizione[Y]=Alt;
          Int[Numhits].Posizione[Z]=Ray.Start[Z]+S2*Ray.Direzione[Z];
          Int[Numhits].Int_prim=Obj_cono;
          Numhits++;
        }
      }
    }

    if ((Con.Chiuso) && (!Con.Infinito))
    {
      if (Ray.Direzione[Y]!=0)
      {
        S3=(Con.Altezzadiv2-Ray.Start[Y])/Ray.Direzione[Y];
        Vet[X]=Ray.Start[X]+S3*Ray.Direzione[X];
        Vet[Y]=Ray.Start[Y]+S3*Ray.Direzione[Y];
        Vet[Z]=Ray.Start[Z]+S3*Ray.Direzione[Z];
        a=Vet[X]*Vet[X]+Vet[Z]*Vet[Z];
        if ((a<=(Con.Raggio2*Con.Raggio2)) && (S3<Maxdist) && (S3>Mindist))
        {
          Intconiok++;
          Int[Numhits].Parametro=S3/Stretch;
          Assvet(Int[Numhits].Posizione,Vet);
          Int[Numhits].Int_prim=Obj_cono;
          Numhits++;
        }

        S4=(-Con.Altezzadiv2-Ray.Start[Y])/Ray.Direzione[Y];
        Vet[X]=Ray.Start[X]+S4*Ray.Direzione[X];
        Vet[Y]=Ray.Start[Y]+S4*Ray.Direzione[Y];
        Vet[Z]=Ray.Start[Z]+S4*Ray.Direzione[Z];
        a=Vet[X]*Vet[X]+Vet[Z]*Vet[Z];
        if ((a<=(Con.Raggio1*Con.Raggio1)) && (S4<Maxdist) && (S4>Mindist))
        {
          Intconiok++;
          Int[Numhits].Parametro=S4/Stretch;
          Assvet(Int[Numhits].Posizione,Vet);
          Int[Numhits].Int_prim=Obj_cono;
          Numhits++;
        }
      }
    }
    return (Numhits-ohits);
  }
  return 0;
}
