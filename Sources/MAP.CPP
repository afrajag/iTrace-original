#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

Puntmap Agatamap,Bozomap,Graymap,Mandelmap,Marblemap,Radialmap,Woodmap=NULL;
Puntmap Rampmap2,Rampmap3;

void Insert_map(Tipomap &map,DBL ind,mapval val,int tipo)
{
  map.ind=ind;
  switch(tipo)
  {
    case COLOR_MAP :
      map.vals.col[R]=val.col[R];
      map.vals.col[G]=val.col[G];
      map.vals.col[B]=val.col[B];
      map.vals.col[F]=val.col[F];
      map.vals.col[T]=val.col[T];
    break;
    case SLOPE_MAP :
      map.vals.slope[X]=val.slope[X];
      map.vals.slope[Y]=val.slope[Y];
    break;
    case PATTERN_MAP :
      Copy_pattern(map.vals.patt,val.patt);
    break;
    case NORMAL_MAP :
      Copy_normal(map.vals.bump,val.bump);
    break;
  }
}


void Init_colormap()
{
DBL ind;
mapval val;

  if ((Agatamap = (Puntmap)malloc(6*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Mappa dei colori\n");
    exit(EXIT_FAILURE);
  }
  ind=0.0;
  setcolor(val.col,1.0,1.0,1.0,0.0,0.0);
  Insert_map(Agatamap[0],ind,val,COLOR_MAP);
  ind=0.5;
  setcolor(val.col,0.95,0.75,0.5,0.0,0.0);
  Insert_map(Agatamap[1],ind,val,COLOR_MAP);
  ind=0.5;
  setcolor(val.col,0.9,0.7,0.5,0.0,0.0);
  Insert_map(Agatamap[2],ind,val,COLOR_MAP);
  ind=0.6;
  setcolor(val.col,0.9,0.7,0.4,0.0,0.0);
  Insert_map(Agatamap[3],ind,val,COLOR_MAP);
  ind=0.6;
  setcolor(val.col,1.0,0.7,0.4,0.0,0.0);
  Insert_map(Agatamap[4],ind,val,COLOR_MAP);
  ind=1.0;
  setcolor(val.col,0.6,0.3,0.0,0.0,0.0);
  Insert_map(Agatamap[5],ind,val,COLOR_MAP);



  if ((Bozomap = (Puntmap)malloc(6*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Mappa dei colori\n");
    exit(EXIT_FAILURE);
  }
  ind=0.4;
  setcolor(val.col,1.0,1.0,1.0,0.0,0.0);
  Insert_map(Bozomap[0],ind,val,COLOR_MAP);
  ind=0.4;
  setcolor(val.col,0.0,1.0,0.0,0.0,0.0);
  Insert_map(Bozomap[1],ind,val,COLOR_MAP);
  ind=0.6;
  setcolor(val.col,0.0,1.0,0.0,0.0,0.0);
  Insert_map(Bozomap[2],ind,val,COLOR_MAP);
  ind=0.6;
  setcolor(val.col,0.0,0.0,1.0,0.0,0.0);
  Insert_map(Bozomap[3],ind,val,COLOR_MAP);
  ind=0.8;
  setcolor(val.col,0.0,0.0,1.0,0.0,0.0);
  Insert_map(Bozomap[4],ind,val,COLOR_MAP);
  ind=0.8;
  setcolor(val.col,1.0,0.0,0.0,0.0,0.0);
  Insert_map(Bozomap[5],ind,val,COLOR_MAP);


  if ((Graymap = (Puntmap)malloc(2*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Mappa dei colori\n");
    exit(EXIT_FAILURE);
  }
  ind=0.0;
  setcolor(val.col,1.0,1.0,1.0,0.0,0.0);
  Insert_map(Graymap[0],ind,val,COLOR_MAP);
  ind=1.0;
  setcolor(val.col,0.0,0.0,0.0,0.0,0.0);
  Insert_map(Graymap[1],ind,val,COLOR_MAP);


  if ((Mandelmap = (Puntmap)malloc(5*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Mappa dei colori\n");
    exit(EXIT_FAILURE);
  }
  ind=0.001;
  setcolor(val.col,0.0,0.0,0.0,0.0,0.0);
  Insert_map(Mandelmap[0],ind,val,COLOR_MAP);
  ind=0.001;
  setcolor(val.col,0.0,1.0,1.0,0.0,0.0);
  Insert_map(Mandelmap[1],ind,val,COLOR_MAP);
  ind=0.012;
  setcolor(val.col,1.0,1.0,0.0,0.0,0.0);
  Insert_map(Mandelmap[2],ind,val,COLOR_MAP);
  ind=0.015;
  setcolor(val.col,1.0,0.0,1.0,0.0,0.0);
  Insert_map(Mandelmap[3],ind,val,COLOR_MAP);
  ind=1.0;
  setcolor(val.col,0.0,1.0,1.0,0.0,0.0);
  Insert_map(Mandelmap[4],ind,val,COLOR_MAP);


  if ((Marblemap = (Puntmap)malloc(3*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Mappa dei colori\n");
    exit(EXIT_FAILURE);
  }
  ind=0.0;
  setcolor(val.col,0.9,0.8,0.8,0.0,0.0);
  Insert_map(Marblemap[0],ind,val,COLOR_MAP);
  ind=0.9;
  setcolor(val.col,0.9,0.08,0.08,0.0,0.0);
  Insert_map(Marblemap[1],ind,val,COLOR_MAP);
  ind=0.9;
  setcolor(val.col,0.0,0.0,0.0,0.0,0.0);
  Insert_map(Marblemap[2],ind,val,COLOR_MAP);


  if ((Radialmap = (Puntmap)malloc(4*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Mappa dei colori\n");
    exit(EXIT_FAILURE);
  }
  ind=0.0;
  setcolor(val.col,0.0,1.0,1.0,0.0,0.0);
  Insert_map(Radialmap[0],ind,val,COLOR_MAP);
  ind=0.333;
  setcolor(val.col,1.0,1.0,0.0,0.0,0.0);
  Insert_map(Radialmap[1],ind,val,COLOR_MAP);
  ind=0.666;
  setcolor(val.col,1.0,0.0,1.0,0.0,0.0);
  Insert_map(Radialmap[2],ind,val,COLOR_MAP);
  ind=1.0;
  setcolor(val.col,0.0,1.0,1.0,0.0,0.0);
  Insert_map(Radialmap[3],ind,val,COLOR_MAP);

  if ((Woodmap = (Puntmap)malloc(2*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Mappa dei colori\n");
    exit(EXIT_FAILURE);
  }
  ind=0.6;
  setcolor(val.col,0.666,0.312,0.2,0.0,0.0);
  Insert_map(Woodmap[0],ind,val,COLOR_MAP);
  ind=0.6;
  setcolor(val.col,0.4,0.1333,0.066,0.0,0.0);
  Insert_map(Woodmap[1],ind,val,COLOR_MAP);
}


void Correct_patt_val(DBL &val,Puntpattstruct Patt)
{

  val=fmod(val*Patt->Freq+Patt->Phase,1.00000001); // [0,1]

  if (val<0.0)
  {
    val=val-floor(val);
  }

  switch (Patt->Wave_type)
  {
    case RAMP :
    break;

    case TRIANGLE :
      val=Triangle_wave(val);
    break;

    case SINE :
      val=0.5*(Cycloidal(val)+1.0);
    break;

    case SCALLOP :
      val=fabs(Cycloidal(val));
    break;

    default:
      Messaggio(ERR,"Wave di tipo sonosciuto");
    break;
  }
}

void Computecolor(Tipocolore Col_sup,Puntmap Map,int num,DBL Value)
{
DBL Step,Primo,Secondo;
int i;

  for (i=0; i<num ; i++)
  {
    if (Value<Map[i].ind)
    {
      if (i==0)
      {
        Col_sup[R]=Map[i].vals.col[R];
        Col_sup[G]=Map[i].vals.col[G];
        Col_sup[B]=Map[i].vals.col[B];
        Col_sup[F]=Map[i].vals.col[F];
        Col_sup[T]=Map[i].vals.col[T];
        return;
      }
      else
      {
        Step=Map[i].ind-Map[i-1].ind;
        Secondo=Value-Map[i-1].ind;
        Primo=Map[i].ind-Value;
        Col_sup[R]=(Map[i-1].vals.col[R]*Primo+Map[i].vals.col[R]*Secondo)/Step;
        Col_sup[G]=(Map[i-1].vals.col[G]*Primo+Map[i].vals.col[G]*Secondo)/Step;
        Col_sup[B]=(Map[i-1].vals.col[B]*Primo+Map[i].vals.col[B]*Secondo)/Step;
        Col_sup[F]=(Map[i-1].vals.col[F]*Primo+Map[i].vals.col[F]*Secondo)/Step;
        Col_sup[T]=(Map[i-1].vals.col[T]*Primo+Map[i].vals.col[T]*Secondo)/Step;
        return;
      }
    }
  }
  Col_sup[R]=Map[num-1].vals.col[R];
  Col_sup[G]=Map[num-1].vals.col[G];
  Col_sup[B]=Map[num-1].vals.col[B];
  Col_sup[F]=Map[num-1].vals.col[F];
  Col_sup[T]=Map[num-1].vals.col[T];
  return;
}

void Init_slopemap()
{
DBL ind;
mapval val;

  if ((Rampmap2 = (Puntmap)malloc(2*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Slopemap\n");
    exit(EXIT_FAILURE);
  }
  ind=0.0;
  val.slope[X]=0.0; val.slope[Y]=0.0;
  Insert_map(Rampmap2[0],ind,val,SLOPE_MAP);
  ind=1.0;
  val.slope[X]=1.0; val.slope[Y]=0.0;
  Insert_map(Rampmap2[1],ind,val,SLOPE_MAP);

  if ((Rampmap3 = (Puntmap)malloc(3*sizeof(Tipomap))) == NULL)
  {
    printf("Memoria non sufficiente per allocare la Slopemap\n");
    exit(EXIT_FAILURE);
  }
  ind=0.0;
  val.slope[X]=0.0; val.slope[Y]=0.0;
  Insert_map(Rampmap3[0],ind,val,SLOPE_MAP);
  ind=1.0;
  val.slope[X]=0.5; val.slope[Y]=0.0;
  Insert_map(Rampmap3[1],ind,val,SLOPE_MAP);
  ind=2.0;
  val.slope[X]=1.0; val.slope[Y]=0.0;
  Insert_map(Rampmap3[2],ind,val,SLOPE_MAP);
}


DBL Hermite(Vettore2d v0,Vettore2d v1,DBL t)
{
  return(
          v0[X] * ((2*t-3)*t*t+1) + v1[X] * (-2*t+3)*t*t +
          v0[Y] * (((t-2)*t+1)*t) + v1[Y] * ((t-1)*t*t)
        );
}


DBL Computeslope(Puntmap Map,int num,DBL Value)
{
DBL Step,t;
int i;

  for (i=0; i<num ; i++)
  {
    if (Value==Map[i].ind)
      return Map[i].vals.slope[X];
    if (Value<Map[i].ind)
    {
      if (i==0)
        return Map[i].vals.slope[X];
      else
      {
        Step=Map[i].ind-Map[i-1].ind;
        t=(Value-Map[i-1].ind)/Step;

        return Hermite(Map[i-1].vals.slope,Map[i].vals.slope,t);
      }
    }
  }
  return Map[num-1].vals.slope[X];
}

void Search_in_map(DBL Value,Puntmap Map,int num,Puntmap &prev,Puntmap &cur)
{
int i;

  for (i=0; i<num ; i++)
  {
    if (Value==Map[i].ind)
    {
      prev=cur=&(Map[i]);
      return;
    }
    if (Value<Map[i].ind)
    {
      if (i==0)
      {
        prev=cur=&(Map[i]);
        return;
      }
      else
      {
        cur=&(Map[i]);
        prev=&(Map[i-1]);
        return;
      }
    }
  }
  cur=prev=&(Map[i-1]);
  return;
}

