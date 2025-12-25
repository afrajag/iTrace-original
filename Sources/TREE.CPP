#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

#define NUM_PHOTON 200000

#define MAX_SPLIT 128
#define MIN_VALID 32

extern Mondo *World;
extern Punttree mytree;
extern int State;
extern long int Numrrifl;

void Alloc_leaf(Punttree &Tree)
{
  Tree = (Punttree) imalloc(sizeof(Radtree),"Memoria non sufficiente per allocare l'albero 5D");
}

void Init_leaf(Punttree &Tree,Punttree parent,int indx)
{
int i;

  Tree->numvalue=0;
  Tree->isleaf=TRUE;
  for (i=0;i<32;i++)
    Tree->Figli[i]=NULL;

  if (parent!=NULL)
  {
    Tree->prevrad[R]=parent->Incrad[R]/4.0;
    Tree->prevrad[G]=parent->Incrad[G]/4.0;
    Tree->prevrad[B]=parent->Incrad[B]/4.0;

    setcolor(Tree->Incrad,0.0,0.0,0.0,0.0,0.0);
    for (i=0;i<5;i++)
    {
      if (indx&(1<<i))
      {
        Tree->max[i]=parent->max[i];
        Tree->min[i]=parent->med[i];
      }
      else
      {
        Tree->min[i]=parent->min[i];
        Tree->max[i]=parent->med[i];
      }
      Tree->med[i]=0.5*(Tree->min[i]+Tree->max[i]);
    }
  }
}


int treepos5(Tipocolore Treepos,Vettore Pos,Vettore Inc_dir)
{
DBL st;

  Treepos[X]=(Pos[X]-World->Wgrid->Min[X])/(World->Wgrid->Max[X]-World->Wgrid->Min[X]);
  if ((Treepos[X]>1.0) || (Treepos[X]<0.0))
    return FALSE;

  Treepos[Y]=(Pos[Y]-World->Wgrid->Min[Y])/(World->Wgrid->Max[Y]-World->Wgrid->Min[Y]);
  if ((Treepos[Y]>1.0) || (Treepos[Y]<0.0))
    return FALSE;

  Treepos[Z]=(Pos[Z]-World->Wgrid->Min[Z])/(World->Wgrid->Max[Z]-World->Wgrid->Min[Z]);
  if ((Treepos[Z]>1.0) || (Treepos[Z]<0.0))
    return FALSE;

  Treepos[TETA]=(Inc_dir[Y]+1.0)/2.0;

  Treepos[FI]=(atan2(Inc_dir[Z],Inc_dir[X])+PI)/(2*PI);

  return TRUE;
}


int treepos3(Tipocolore Treepos,Vettore Pos)
{
DBL st;

  Treepos[X]=(Pos[X]-World->Wgrid->Min[X])/(World->Wgrid->Max[X]-World->Wgrid->Min[X]);
  if ((Treepos[X]>1.0) || (Treepos[X]<0.0))
    return FALSE;

  Treepos[Y]=(Pos[Y]-World->Wgrid->Min[Y])/(World->Wgrid->Max[Y]-World->Wgrid->Min[Y]);
  if ((Treepos[Y]>1.0) || (Treepos[Y]<0.0))
    return FALSE;

  Treepos[Z]=(Pos[Z]-World->Wgrid->Min[Z])/(World->Wgrid->Max[Z]-World->Wgrid->Min[Z]);
  if ((Treepos[Z]>1.0) || (Treepos[Z]<0.0))
    return FALSE;

  return TRUE;
}


Punttree returnleaf(Punttree Tree,Tipocolore Pos)
{
Punttree scan;
int indx;

  scan=Tree;
  while (!scan->isleaf)
  {
    indx=0;
    if (Pos[X]>scan->med[X]) indx |= 1;
    if (Pos[Y]>scan->med[Y]) indx |= 2;
    if (Pos[Z]>scan->med[Z]) indx |= 4;
    if (Pos[TETA]>scan->med[TETA]) indx |= 8;
    if (Pos[FI]>scan->med[FI]) indx |= 16;
    scan=scan->Figli[indx];
  }

  return scan;
}


void insert_in_tree(Punttree Tree,Tipocolore Col,Vettore Pos,Vettore Inc_dir)
{
Tipocolore Treepos;
Punttree leaf;
int i;

  if (!treepos5(Treepos,Pos,Inc_dir))
    return;
  leaf=returnleaf(Tree,Treepos);

  leaf->Incrad[R]=(leaf->Incrad[R]*leaf->numvalue+Col[R])/(leaf->numvalue+1.0);
  leaf->Incrad[G]=(leaf->Incrad[G]*leaf->numvalue+Col[G])/(leaf->numvalue+1.0);
  leaf->Incrad[B]=(leaf->Incrad[B]*leaf->numvalue+Col[B])/(leaf->numvalue+1.0);
  leaf->numvalue++;

  if (leaf->numvalue>=MAX_SPLIT)
  {
    leaf->isleaf=FALSE;
    for(i=0;i<32;i++)
    {
      Alloc_leaf(leaf->Figli[i]);
      Init_leaf(leaf->Figli[i],leaf,i);
    }
  }
}


void val_from_tree(Punttree Tree,Tipocolore Col,Tipocolore Treepos)
{
Punttree leaf;

  leaf=returnleaf(Tree,Treepos);

  if (leaf->numvalue>MIN_VALID)
    copycolor(Col,leaf->Incrad)
  else
    copycolor(Col,leaf->prevrad);
}

void Init_tree(Punttree &Tree)
{
int i,j,k,n,nt,nf,nump,per,oper;
DBL teta,fi,rc;
Tipofonte LP;
Raggio Temp_ray;

  if (!World->usetree)
    return;

  Tree = (Punttree) imalloc(sizeof(Radtree),"Memoria non sufficiente per allocare l'albero 5D");
  Tree->numvalue=0;
  Tree->isleaf=TRUE;
  for (i=0;i<32;i++)
    Tree->Figli[i]=NULL;

  copycolor(Tree->prevrad,World->Diffuse_color);
  setcolor(Tree->Incrad,0.0,0.0,0.0,0.0,0.0);

  for (i=0;i<5;i++)
  {
    Tree->max[i]=1.0;
    Tree->min[i]=0.0;
    Tree->med[i]=0.5;
  }
/*
  State=PRE_PROCESS_TREE;

  for (i=0;i<World->Numluci;i++)
  {
    LP=World->Light_list[i];
    nump=LP->pprob*NUM_PHOTON;
    nt=nf=sqrt(nump)+0.5;
    nump=nt*nf;
    oper=-1;
    for(j=0;j<nt;j++)
    {
      for(k=0;k<nf;k++)
      {
        n=j*nf+k;
        per=n*100/(DBL)nump;
        if (per!=oper)
        {
          printf("Pre process tree light %d : %d%%\r",i+1,per);
          oper=per;
        }
        World->Actrecur=1;
        World->Act_samp=n%World->Nsamp;

        teta = (j+nrand())*PI/(DBL)nt;
        fi = (k+nrand())*2*PI/(DBL)nf;

        Temp_ray.Direzione[X]=sin(teta)*cos(fi);
        Temp_ray.Direzione[Y]=cos(teta);
        Temp_ray.Direzione[Z]=sin(teta)*sin(fi);

        Numrrifl++;
        Temp_ray.Tipo=AMBIENT;
        Assvet(Temp_ray.Start,LP->Posizione);
        Temp_ray.Intensita=1.0;

        World->Actrecur++;
        check_max_ricorsione(World->Actrecur);

        LP->Light_path[World->Actrecur-1].Inc_col[R]=LP->Colore[R]*LP->Intensita;
        LP->Light_path[World->Actrecur-1].Inc_col[G]=LP->Colore[G]*LP->Intensita;
        LP->Light_path[World->Actrecur-1].Inc_col[B]=LP->Colore[B]*LP->Intensita;

        Trace_light(Temp_ray,LP);

        World->Actrecur--;
      }
    }
    printf("Pre process tree light %d : Completato\n",i+1);
  }
  State=OTHER;
  */
}

