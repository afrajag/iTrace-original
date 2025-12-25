#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Inttubi;
extern long int Inttubiok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_tubo(Tipoprimitiva &Prim)
{
  Prim->Def.Def_tubo->Centro[X]=0;
  Prim->Def.Def_tubo->Centro[Y]=0;
  Prim->Def.Def_tubo->Centro[Z]=0;
  Prim->Def.Def_tubo->Raggio=1;
  Prim->Def.Def_tubo->Altezza=2;
  Prim->Def.Def_tubo->Chiuso=FALSE;
  Prim->Def.Def_tubo->Infinito=FALSE;
  Prim->Intersezioni=Intersezioni_tubo;
  Prim->Normale=Normale_tubo;
  Prim->ustep=16;
  Prim->vstep=1;
}


void Parse_tubo(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Exit_flag;
Vettore Vet,Base,Apice,Axis;
Trasformazione Tmp;


  Prim->Tipo=TUBO;
  Prim->Def.Def_tubo = (Tubo_prim *) imalloc(sizeof(Tubo_prim),"Memoria non sufficiente per allocare il cilindro\n");
  Init_tubo(Prim);

  Base[X]=0;
  Base[Y]=-1.0;
  Base[Z]=0;
  Apice[X]=0;
  Apice[Y]=1.0;
  Apice[Z]=0;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case BASE_TOKEN : Parse_vector(Base); break;
      case APICE_TOKEN : Parse_vector(Apice); break;
      case RAGGIO_TOKEN : Prim->Def.Def_tubo->Raggio=Parse_float(); break;

      case CHIUSO_TOKEN : Prim->Def.Def_tubo->Chiuso=TRUE; break;
      case INFINITO_TOKEN : Prim->Def.Def_tubo->Infinito=TRUE; break;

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
  Prim->Def.Def_tubo->Altezza=Lungvet(Axis); //altezza

  Trasf_init(Prim->Prim_trasf);

  Vet[X]=0;
  Vet[Y]=Lungvet(Axis)/2;
  Vet[Z]=0;

  Componi_traslazione(Tmp,Vet);
  Componi_trasf(*(Prim->Prim_trasf),*(Prim->Prim_trasf),Tmp);

  Normalizza(Axis);
  Trova_rotazione(Axis,Vet);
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


boolean Dentro_tubo(Vettore Pos,Tipoprimitiva Prim)
{
  DBL Len,Alt;
  boolean Risultato;

  Vettore Pos1;

  Assvet(Pos1,Pos);
  if (Prim->Prim_trasf!=NULL)
    Trasforma_punto(Pos1,Prim->Prim_trasf->Inv,Pos1);

  Alt=Pos1[Y];
  Pos1[Y]=0.0;
  Len=Scaprd(Pos1,Pos1);
  Risultato=((Len < Prim->Def.Def_tubo->Raggio_2)
              && (Alt < Prim->Def.Def_tubo->Altezzadiv2)
              && (Alt > -Prim->Def.Def_tubo->Altezzadiv2));

  if (Prim->flags&INVERTITA) return (boolean)(! Risultato);
  else return Risultato;
}

void Assegna_bounding_tubo(Tipoprimitiva Prim)
{
   if (!Prim->Def.Def_tubo->Infinito)
   {
     Prim->flags &= ~INFINITA;
     Prim->Bounding.Min[X]=-Prim->Def.Def_tubo->Raggio;
     Prim->Bounding.Min[Y]=-Prim->Def.Def_tubo->Altezza/2.0;
     Prim->Bounding.Min[Z]=-Prim->Def.Def_tubo->Raggio;
     Prim->Bounding.Max[X]=Prim->Def.Def_tubo->Raggio;
     Prim->Bounding.Max[Y]=Prim->Def.Def_tubo->Altezza/2.0;
     Prim->Bounding.Max[Z]=Prim->Def.Def_tubo->Raggio;
   }
   else
     Prim->flags |= INFINITA;
}

void Normale_tubo(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
   if (
      (Pos[Y]>=(obj->Def.Def_tubo->Altezzadiv2-EPSILON)) ||
      (Pos[Y]<=(-obj->Def.Def_tubo->Altezzadiv2+EPSILON))
     )
  {
    Normale[X]=0;
    Normale[Z]=0;
    Normale[Y]=Pos[Y];
    Normalizza(Normale);
    return;
  }
  Normale[Y]=0;
  Normale[X]=Pos[X];
  Normale[Z]=Pos[Z];
}


byte Intersezioni_tubo(Raggio Ray,Tipoprimitiva Obj_tubo,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
DBL Alt,a,b,c,d,S1,S2,S3,S4,Stretch;
int ohits;
Vettore Vet;
Tubo_prim Tub;
byte Int_tubo;

  Stretch=1.0;
  if(Obj_tubo->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_tubo->Prim_trasf->Inv);
  Maxdist*=Stretch;
  Mindist*=Stretch;

  Inttubi++;
  Int_tubo=0;
  Tub=*(Obj_tubo->Def.Def_tubo);
  a=Ray.Direzione[X]*Ray.Direzione[X]+Ray.Direzione[Z]*Ray.Direzione[Z];
  b=(Ray.Direzione[X]*Ray.Start[X]+Ray.Direzione[Z]*Ray.Start[Z]);
  c=Ray.Start[X]*Ray.Start[X]+Ray.Start[Z]*Ray.Start[Z]-Tub.Raggio_2;
  d=b*b-a*c;

  if (!Tutte)
  {
    if ((d>0.0) && (a!=0.0))
    {
      d=sqrt(d);
      S1=(-b+d)/a;
      S2=(-b-d)/a;

      if ((S1>Mindist) && (S1<Maxdist))
      {
        Alt=Ray.Start[Y]+S1*Ray.Direzione[Y];
        if (((Alt<Tub.Altezzadiv2) && (Alt>-Tub.Altezzadiv2)) || (Tub.Infinito))
        {
          Int_tubo++;
          Inttubiok++;
          Int[0].Parametro=Maxdist=S1;
          Int[0].Posizione[X]=Ray.Start[X]+S1*Ray.Direzione[X];
          Int[0].Posizione[Y]=Ray.Start[Y]+S1*Ray.Direzione[Y];
          Int[0].Posizione[Z]=Ray.Start[Z]+S1*Ray.Direzione[Z];
          Int[0].Int_prim=Obj_tubo;
        }
      }

      if ((S2>Mindist) && (S2<Maxdist))
      {
        Alt=Ray.Start[Y]+S2*Ray.Direzione[Y];
        if (((Alt<Tub.Altezzadiv2) && (Alt>-Tub.Altezzadiv2)) || (Tub.Infinito))
        {
          Int_tubo++;
          Inttubiok++;
          Int[0].Parametro=Maxdist=S2;
          Int[0].Posizione[X]=Ray.Start[X]+S2*Ray.Direzione[X];
          Int[0].Posizione[Y]=Ray.Start[Y]+S2*Ray.Direzione[Y];
          Int[0].Posizione[Z]=Ray.Start[Z]+S2*Ray.Direzione[Z];
          Int[0].Int_prim=Obj_tubo;
        }
      }
    }

    if ((Tub.Chiuso) && (!Tub.Infinito))
    {
      if (Ray.Direzione[Y]!=0)
      {
        S3=(Tub.Altezzadiv2-Ray.Start[Y])/Ray.Direzione[Y];
        Vet[X]=Ray.Start[X]+S3*Ray.Direzione[X];
        Vet[Y]=Ray.Start[Y]+S3*Ray.Direzione[Y];
        Vet[Z]=Ray.Start[Z]+S3*Ray.Direzione[Z];
        a=Vet[X]*Vet[X]+Vet[Z]*Vet[Z];
        if ((a<=Tub.Raggio_2) && (S3<Maxdist) && (S3>Mindist))
        {
          Int_tubo++;
          Inttubiok++;
          Int[0].Parametro=Maxdist=S3;
          Assvet(Int[0].Posizione,Vet);
          Int[0].Int_prim=Obj_tubo;
        }

        S4=(-Tub.Altezzadiv2-Ray.Start[Y])/Ray.Direzione[Y];
        Vet[X]=Ray.Start[X]+S4*Ray.Direzione[X];
        Vet[Y]=Ray.Start[Y]+S4*Ray.Direzione[Y];
        Vet[Z]=Ray.Start[Z]+S4*Ray.Direzione[Z];
        a=Vet[X]*Vet[X]+Vet[Z]*Vet[Z];
        if ((a<=Tub.Raggio_2) && (S4<Maxdist) && (S4>Mindist))
        {
          Int_tubo++;
          Inttubiok++;
          Int[0].Parametro=S4;
          Assvet(Int[0].Posizione,Vet);
          Int[0].Int_prim=Obj_tubo;
        }
      }

    }
    if (Int_tubo>0)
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
      S1=(-b+d)/a;
      S2=(-b-d)/a;

      if ((S1>Mindist) && (S1<Maxdist))
      {
        Alt=Ray.Start[Y]+S1*Ray.Direzione[Y];
        if (((Alt<Tub.Altezzadiv2) && (Alt>-Tub.Altezzadiv2)) || (Tub.Infinito))
        {
          Inttubiok++;
          Int[Numhits].Parametro=S1/Stretch;
          Int[Numhits].Posizione[X]=Ray.Start[X]+S1*Ray.Direzione[X];
          Int[Numhits].Posizione[Y]=Alt;
          Int[Numhits].Posizione[Z]=Ray.Start[Z]+S1*Ray.Direzione[Z];
          Int[Numhits].Int_prim=Obj_tubo;
          Numhits++;
        }
      }
      if ((S2>Mindist) && (S2<Maxdist))
      {
        Alt=Ray.Start[Y]+S2*Ray.Direzione[Y];
        if (((Alt<Tub.Altezzadiv2) && (Alt>-Tub.Altezzadiv2)) || (Tub.Infinito))
        {
          Inttubiok++;
          Int[Numhits].Parametro=S2/Stretch;
          Int[Numhits].Posizione[X]=Ray.Start[X]+S2*Ray.Direzione[X];
          Int[Numhits].Posizione[Y]=Alt;
          Int[Numhits].Posizione[Z]=Ray.Start[Z]+S2*Ray.Direzione[Z];
          Int[Numhits].Int_prim=Obj_tubo;
          Numhits++;
        }
      }
    }

    if ((Tub.Chiuso) && (!Tub.Infinito))
    {
      if (Ray.Direzione[Y]!=0)
      {
        S3=(Tub.Altezzadiv2-Ray.Start[Y])/Ray.Direzione[Y];
        Vet[X]=Ray.Start[X]+S3*Ray.Direzione[X];
        Vet[Y]=Ray.Start[Y]+S3*Ray.Direzione[Y];
        Vet[Z]=Ray.Start[Z]+S3*Ray.Direzione[Z];
        a=Vet[X]*Vet[X]+Vet[Z]*Vet[Z];
        if ((a<=Tub.Raggio_2) && (S3<Maxdist) && (S3>Mindist))
        {
          Inttubiok++;
          Int[Numhits].Parametro=S3/Stretch;
          Assvet(Int[Numhits].Posizione,Vet);
          Int[Numhits].Int_prim=Obj_tubo;
          Numhits++;
        }

        S4=(-Tub.Altezzadiv2-Ray.Start[Y])/Ray.Direzione[Y];
        Vet[X]=Ray.Start[X]+S4*Ray.Direzione[X];
        Vet[Y]=Ray.Start[Y]+S4*Ray.Direzione[Y];
        Vet[Z]=Ray.Start[Z]+S4*Ray.Direzione[Z];
        a=Vet[X]*Vet[X]+Vet[Z]*Vet[Z];
        if ((a<=Tub.Raggio_2) && (S4<Maxdist) && (S4>Mindist))
        {
          Inttubiok++;
          Int[Numhits].Parametro=S4/Stretch;
          Assvet(Int[Numhits].Posizione,Vet);
          Int[Numhits].Int_prim=Obj_tubo;
          Numhits++;
        }
      }
    }
    return (Numhits-ohits);
  }
  return 0;
}
