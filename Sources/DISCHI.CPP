#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Intdischi;
extern long int Intdischiok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_disco(Tipoprimitiva &Prim)
{
  Prim->Def.Def_disco->Centro[X]=0;
  Prim->Def.Def_disco->Centro[Y]=0;
  Prim->Def.Def_disco->Centro[Z]=0;
  Prim->Def.Def_disco->Raggio_est=1.0;
  Prim->Def.Def_disco->Raggio_int=0.5;
  Prim->Def.Def_disco->v[X]=1;
  Prim->Def.Def_disco->v[Y]=0;
  Prim->Def.Def_disco->v[Z]=0;
  Prim->Def.Def_disco->w[X]=0;
  Prim->Def.Def_disco->w[Y]=0;
  Prim->Def.Def_disco->w[Z]=-1;
  Prim->Intersezioni=Intersezioni_disco;
  Prim->Normale=Normale_disco;
  Prim->ustep=16;
  Prim->vstep=8;
}

void Parse_disco(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;


  Prim->Tipo=DISCO;
  Prim->Def.Def_disco = (Disco_prim *)imalloc(sizeof(Disco_prim),"Memoria non sufficiente per allocare il disco\n");

  Init_disco(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);


  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case RAGGI_TOKEN :
        Prim->Def.Def_disco->Raggio_int=Parse_float();
        Prim->Def.Def_disco->Raggio_est=Parse_float();
        Ordina(Prim->Def.Def_disco->Raggio_int,Prim->Def.Def_disco->Raggio_est);
      break;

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



void Assegna_bounding_disco(Tipoprimitiva Prim)
{
   Prim->flags &= ~INFINITA;
   Prim->Bounding.Min[X]=-Prim->Def.Def_disco->Raggio_est;
   Prim->Bounding.Min[Y]=-Prim->Def.Def_disco->Raggio_est;
   Prim->Bounding.Min[Z]=-Prim->Def.Def_disco->Raggio_est;
   Prim->Bounding.Max[X]=Prim->Def.Def_disco->Raggio_est;
   Prim->Bounding.Max[Y]=Prim->Def.Def_disco->Raggio_est;
   Prim->Bounding.Max[Z]=Prim->Def.Def_disco->Raggio_est;
}

void Normale_disco(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
  Assvet(Normale,obj->Def.Def_disco->Normale);
}



byte Intersezioni_disco(Raggio Ray,Tipoprimitiva Obj_disco,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
DBL Radius,Scabn,s,m,k,q,Prod,Stretch;
TipoXYZ i,j;
Disco_prim Disc;
Vettore Posizione;
int c;

  Intdischi++;

  Stretch=1.0;
  if(Obj_disco->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_disco->Prim_trasf->Inv);
  Maxdist*=Stretch;
  Mindist*=Stretch;

  Disc=*(Obj_disco->Def.Def_disco);
  Scabn=Scaprd(Ray.Direzione,Disc.Normale);

  if (Scabn==0.0)
    return 0;

  s=-Scaprd(Ray.Start,Disc.Normale)/Scabn;

  if ((s<Mindist) || (s>Maxdist))
    return 0;


  Mulvet(Posizione , s , Ray.Direzione);
  Addvet(Posizione , Posizione , Ray.Start);

  for (i=Z; i>=X; i--)
  {
    for (j=X ; j<=Z; j++)
    {
      Prod=Disc.w[j]*Disc.v[i]-Disc.w[i]*Disc.v[j];
      if ((i!=j) && (Disc.v[i]!=0) && (Prod!=0)) goto Salto;
    }
  }

  Salto: ;

  q=Posizione[i];
  m=((Posizione[j])*Disc.v[i] - q*Disc.v[j])/Prod;
  if ((m<-Disc.Raggio_est) || (m>Disc.Raggio_est))
  return 0;

  k=(q-m*Disc.w[i])/Disc.v[i];
  Radius=m*m+k*k;

  if ((Radius>Disc.Raggio_est_2) || (Radius<Disc.Raggio_int_2))
    return 0;

  Intdischiok++;
  if (Tutte)
  {
    c=Numhits;
    Numhits++;
  }
  else
    c=0;

  Int[c].Parametro=s/Stretch;
  Assvet(Int[c].Posizione,Posizione);
  Int[c].Int_prim=Obj_disco;
  return 1;
}

