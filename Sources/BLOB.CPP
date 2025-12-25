#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

#define B_ENTRANTE 0
#define B_USCENTE 1

typedef struct
{
  DBL t;
  int comp,tipo;
}bint;


extern long int Intblob;
extern long int Intblobok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_blob(Tipoprimitiva &Prim)
{
  Prim->Def.Def_blob->Carray=NULL;
  Prim->Def.Def_blob->Soglia=1.0;
  Prim->Def.Def_blob->components=0;
  Prim->Def.Def_toro->Sturm=FALSE;
  Prim->Intersezioni=Intersezioni_blob;
  Prim->Normale=Normale_blob;
  Prim->ustep=16;
  Prim->vstep=8;
}

void Parse_blob(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
Clist *list,*tmp;
int c,i;

  c=0;
  tmp=NULL;
  list=NULL;
  Prim->Tipo=BLOB;
  Prim->Def.Def_blob = (Blob_prim *)imalloc(sizeof(Blob_prim),"Memoria non sufficiente per allocare il blob\n");
  Init_blob(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);


  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case SOGLIA_TOKEN :
        Prim->Def.Def_blob->Soglia=Parse_float();
      break;
      case SFERA_TOKEN :
        c++;
        if ((tmp = (Clist *) malloc(sizeof(Clist))) == NULL)
          Messaggio(ERR,"Memoria non sufficiente per allocare il blob\n");
        Parse_vector(tmp->Data.ci);
        tmp->Data.ri=Parse_float();
        tmp->Data.si=Parse_float();
        tmp->Next=list;
        list=tmp;
      break;
      case STURM_TOKEN : Prim->Def.Def_blob->Sturm=TRUE; break;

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

  if (c>0)
  {
    Prim->Def.Def_blob->Carray = (bcomp *)imalloc(c*sizeof(bcomp),"Memoria non sufficiente per allocare il blob\n");
    for (i=0;i<c;i++)
    {
      Prim->Def.Def_blob->Carray[i].si=list->Data.si;
      Prim->Def.Def_blob->Carray[i].ri=list->Data.ri;
      Assvet(Prim->Def.Def_blob->Carray[i].ci,list->Data.ci);
      tmp=list->Next;
      free(list);
      list=tmp;
    }
    Prim->Def.Def_blob->components=c;
  }
}



void Assegna_bounding_blob(Tipoprimitiva Prim)
{
int i;
bcomp comp;

  Prim->flags &= ~INFINITA;
  Prim->Bounding.Min[X]=Prim->Bounding.Min[Y]=Prim->Bounding.Min[Z]=1.0e8;
  Prim->Bounding.Max[X]=Prim->Bounding.Max[Y]=Prim->Bounding.Max[Z]=-1.0e8;

  for (i=0;i<Prim->Def.Def_blob->components;i++)
  {
    comp=Prim->Def.Def_blob->Carray[i];
    Prim->Bounding.Min[X]=min(Prim->Bounding.Min[X],comp.ci[X]-comp.ri);
    Prim->Bounding.Min[Y]=min(Prim->Bounding.Min[Y],comp.ci[Y]-comp.ri);
    Prim->Bounding.Min[Z]=min(Prim->Bounding.Min[Z],comp.ci[Z]-comp.ri);
    Prim->Bounding.Max[X]=max(Prim->Bounding.Max[X],comp.ci[X]+comp.ri);
    Prim->Bounding.Max[Y]=max(Prim->Bounding.Max[Y],comp.ci[Y]+comp.ri);
    Prim->Bounding.Max[Z]=max(Prim->Bounding.Max[Z],comp.ci[Z]+comp.ri);
   }
}

void Normale_blob(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
int i;
DBL r2,val;
bcomp *comp;
Blob_prim *Blob;
Vettore r;

  Blob=obj->Def.Def_blob;
  Normale[X]=0.0;
  Normale[Y]=0.0;
  Normale[Z]=0.0;
  for (i=0;i<Blob->components;i++)
  {
    comp=&(Blob->Carray[i]);
    Subvet(r,Pos,comp->ci);
    r2=Scaprd(r,r);
    if (r2<comp->ri2)
    {
      val=2*(2*comp->c4*r2+comp->c2);
      Normale[X]=Normale[X]-val*r[X];
      Normale[Y]=Normale[Y]-val*r[Y];
      Normale[Z]=Normale[Z]-val*r[Z];
    }
  }
  Normalizza(Normale);
}

boolean Dentro_blob(Vettore Pos,Tipoprimitiva Prim)
{
int i,ret;
Blob_prim *Blob;
Vettore r,Pos1;
DBL r2,d;
bcomp *comp;

  Assvet(Pos1,Pos);
  if (Prim->Prim_trasf!=NULL)
    Trasforma_punto(Pos1,Prim->Prim_trasf->Inv,Pos1);

  Blob=Prim->Def.Def_blob;
  d=0;
  ret=FALSE;
  for (i=0;i<Blob->components;i++)
  {
    comp=&(Blob->Carray[i]);
    Subvet(r,comp->ci,Pos1);
    r2=Scaprd(r,r);
    if (r2<comp->ri2)
      d=d+comp->c0+(((comp->c4*r2)+comp->c2)*r2);
    if (d>Blob->Soglia)
      ret=TRUE;
  }
  if (Prim->flags&INVERTITA)
    return (boolean)(! ret);
  else
    return ret;
}

int Trova_intervalli(Raggio Ray,Blob_prim *Blob,bint **iarray)
{
int i,j;
Vettore C;
DBL b,c,d,t1,t2;

  j=0;
  for (i=0;i<Blob->components;i++)
  {
    Subvet(C,Ray.Start,Blob->Carray[i].ci);
    b=Scaprd(C,Ray.Direzione);
    c=Scaprd(C,C)-Blob->Carray[i].ri2;
    d=b*b-c;
    if (d>0.0)
    {
      j+=2;
      d=sqrt(d);
      t1=-b-d;
      t2=-b+d;
      iarray[j-2]=(bint *)malloc(sizeof(bint));
      iarray[j-2]->tipo=B_ENTRANTE;
      iarray[j-2]->comp=i;

      iarray[j-1]=(bint *)malloc(sizeof(bint));
      iarray[j-1]->tipo=B_USCENTE;
      iarray[j-1]->comp=i;

      if (t1<t2)
      {
        iarray[j-2]->t=t1;
        iarray[j-1]->t=t2;
      }
      else
      {
        iarray[j-1]->t=t1;
        iarray[j-2]->t=t2;
      }
    }
  }
  return j;
}

int compint(const void *op1,const void *op2)
{
  DBL t1 = (*((bint **)op1))->t;
  DBL t2 = (*((bint **)op2))->t;
  return ( t1>t2 );
}


byte Intersezioni_blob(Raggio Ray,Tipoprimitiva Obj_blob,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
Blob_prim Blob;
bint **iarray;
int i,j,n,num,entranti,intq,ohits;
DBL c[5],s[4],a,b,Stretch;
Vettore ui;
bcomp *comp;

  Intblob++;
  intq=0;

  Stretch=1.0;
  if(Obj_blob->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_blob->Prim_trasf->Inv);
  Maxdist*=Stretch;
  Mindist*=Stretch;

  Blob=*(Obj_blob->Def.Def_blob);

  iarray = (bint **)malloc(2*Blob.components*sizeof(bint *));
  if (iarray==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare il blob\n");

  n=Trova_intervalli(Ray,&Blob,iarray);

  if (n==0)
  {
    free(iarray);
    return 0;
  }

  if (n>2)  // se entri in un solo blob e gia' ordinato
    qsort(iarray,n,sizeof(bint *),compint);

  if (Tutte)
    ohits=Numhits;
  c[0]=-Blob.Soglia;
  for (i=1;i<5;i++) c[i]=0.0;
  entranti=0;

  for(j=0;j<n-1;j++)
  {
    comp=&(Blob.Carray[iarray[j]->comp]);
    if (iarray[j]->tipo==B_ENTRANTE)
    {
      entranti++;
      Subvet(ui,Ray.Start,comp->ci);
      a=2*Scaprd(ui,Ray.Direzione);
      b=Scaprd(ui,ui);
      //comp.c[4]=comp.c4;  sempre quindi viene fatto in init
      comp->c[3]=2*a*comp->c4;
      comp->c[2]=comp->c4*(a*a+2*b)+comp->c2;
      comp->c[1]=2*a*b*comp->c4+comp->c2*a;
      comp->c[0]=comp->c4*b*b+comp->c2*b+comp->c0;
      for (i=0;i<5;i++)
        c[i]=c[i]+comp->c[i];
    }
    else
    {
      entranti--;
      for (i=0;i<5;i++)
        c[i]=c[i]-comp->c[i];
      if (!entranti) continue;
    }

    if ( (iarray[j+1]->t<Mindist) || (iarray[j]->t>Maxdist) )
      continue;

  //------------ trova le soluzioni --------------------------

    num=SolveQuartic(c,s,Obj_blob->Def.Def_blob->Sturm);

    if (num==0) continue;

    if (!Tutte)
    {
      for(i=num-1;i>=0;i--)
      {
        if ((s[i]<iarray[j]->t) || (s[i]>iarray[j+1]->t))
          continue;
        if ((s[i]>Mindist) && (s[i]<Maxdist))
        {
          intq++;
          Intblobok++;
          Int[0].Parametro=Maxdist=s[i];
          Int[0].Posizione[X]=Ray.Start[X]+s[i]*Ray.Direzione[X];
          Int[0].Posizione[Y]=Ray.Start[Y]+s[i]*Ray.Direzione[Y];
          Int[0].Posizione[Z]=Ray.Start[Z]+s[i]*Ray.Direzione[Z];
          Int[0].Int_prim=Obj_blob;
        }
      }
      if (intq>0)
      {
        Int[0].Parametro/=Stretch;
        for (i=0;i<n;i++)
          free(iarray[i]);
        free(iarray);
        return 1;
      }
    }
    else
    {
      for(i=num-1;i>=0;i--)
      {
        if ((s[i]<iarray[j]->t) || (s[i]>iarray[j+1]->t))
          continue;
        if ((s[i]>Mindist) && (s[i]<Maxdist))
        {
          Int[Numhits].Parametro=s[i]/Stretch;
          Int[Numhits].Posizione[X]=Ray.Start[X]+s[i]*Ray.Direzione[X];
          Int[Numhits].Posizione[Y]=Ray.Start[Y]+s[i]*Ray.Direzione[Y];
          Int[Numhits].Posizione[Z]=Ray.Start[Z]+s[i]*Ray.Direzione[Z];
          Int[Numhits].Int_prim=Obj_blob;
          Intblobok++;
          Numhits++;
        }
      }
    }
   //---------------------------------------------------
  } // for j

  for (i=0;i<n;i++)
    free(iarray[i]);
  free(iarray);
  return(Numhits-ohits);
}
