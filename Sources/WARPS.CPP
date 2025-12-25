#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

void Warp_alloc(Puntwarp &Warpd)
{
  Warpd = (Puntwarp) imalloc(sizeof(Warp),"Memoria non sufficiente per allocare il warp\n");
  Warpd->Ctrasf=NULL;
  Warpd->Octaves=6;
  Warpd->Omega=0.5;
  Warpd->Lambda=2.0;
}

void Warp_init(Puntwarp &Warpd,int Tipo)
{
  Warpd->tipo=Tipo;
  switch (Warpd->tipo)
  {
    case CLASSIC_TRASF :
    break;

    case TURBULENCE :
      Warpd->Octaves=6;
      Warpd->Omega=0.5;
      Warpd->Lambda=2.0;
    break;

    case REPEAT :
      Warpd->Asse=X;
      Warpd->Larg=1.0;
      Warpd->Flip[X]=1.0;
      Warpd->Flip[Y]=1.0;
      Warpd->Flip[Z]=1.0;
      Warpd->Offset[X]=0.0;
      Warpd->Offset[Y]=0.0;
      Warpd->Offset[Z]=0.0;
    break;

    default :
      Messaggio(ERR,"Tipo di warp non conosciuto in Warp_init");
    break;
  }
}

void Copy_warp(Puntwarp &Warpd,Puntwarp &Warps)
{
  *Warpd=*Warps;        // copia tutto

  Warpd->Next_warp=NULL;
  Warpd->Ctrasf=NULL;

  if ((Warps->tipo==CLASSIC_TRASF) && (Warps->Ctrasf!=NULL))
  {
    Trasf_init(Warpd->Ctrasf);
    Componi_trasf(*(Warpd->Ctrasf),*(Warpd->Ctrasf),*(Warps->Ctrasf));
  }
}

void Copy_all_warp(Puntwarp &Warpd,Puntwarp &Warps)
{
Puntwarp scand,scans;

  if (Warps!=NULL)
  {
    Warp_alloc(Warpd);
    Warp_init(Warpd,Warps->tipo);
    Copy_warp(Warpd,Warps);
  }
  else
    return;

  scans=Warps->Next_warp;
  scand=Warpd;
  while (scans!=NULL)
  {
    Warp_alloc(scand->Next_warp);
    Warp_init(scand->Next_warp,scans->tipo);
    Copy_warp(scand->Next_warp,scans);
    scand=scand->Next_warp;
    scans=scans->Next_warp;
  }
}

void Componi_warp(Puntwarp &Warpd,Puntwarp &Warps)
{
Puntwarp tmp;

  if (Warpd==NULL)
  {
    Warp_alloc(Warpd);
    Warp_init(Warpd,Warps->tipo);
    Copy_warp(Warpd,Warps);
  }
  else
  {
    if ((Warpd->tipo==CLASSIC_TRASF) && (Warps->tipo==CLASSIC_TRASF))
      Componi_trasf(*(Warpd->Ctrasf),*(Warpd->Ctrasf),*(Warps->Ctrasf));
    else
    {
      Warp_alloc(tmp);
      Warp_init(tmp,Warps->tipo);
      Copy_warp(tmp,Warps);
      tmp->Next_warp=Warpd;
      Warpd=tmp;
    }
  }
}
/*
 * Apply a warp to a point
 */
void Warp_punto(Vettore Vetd,Puntwarp Warps ,Vettore Vets)
{
Puntwarp scan;
Vettore turb,vet;
int num;

  Assvet(Vetd,Vets);
  scan=Warps;
  while (scan!=NULL)
  {
    switch (scan->tipo)
    {
      case CLASSIC_TRASF :
        Trasforma_punto(Vetd,scan->Ctrasf->Inv,Vetd);
      break;

      case TURBULENCE :
        Dturbulence (turb,Vetd[X],Vetd[Y],Vetd[Z],scan->Omega,scan->Lambda,scan->Octaves);
        Vetd[X]=Vetd[X]+turb[X]*scan->Turb[X];
        Vetd[Y]=Vetd[Y]+turb[Y]*scan->Turb[Y];
        Vetd[Z]=Vetd[Z]+turb[Z]*scan->Turb[Z];
      break;

      case REPEAT :
          Assvet(vet,Vetd);
          num=(int)floor(Vetd[scan->Asse]/scan->Larg);
          if (num & 1)
          {
            vet[X]=vet[X]*scan->Flip[X];
            vet[Y]=vet[Y]*scan->Flip[Y];
            vet[Z]=vet[Z]*scan->Flip[Z];
          }
          vet[X]=vet[X]+num*scan->Offset[X];
          vet[Y]=vet[Y]+num*scan->Offset[Y];
          vet[Z]=vet[Z]+num*scan->Offset[Z];

          vet[scan->Asse]=Vetd[scan->Asse]-num*scan->Larg;
          Assvet(Vetd,vet);
      break;

      default :
        Messaggio(ERR,"Tipo di warp non conosciuto in Warp_punto");
      break;
    }
    scan=scan->Next_warp;
  }

}
