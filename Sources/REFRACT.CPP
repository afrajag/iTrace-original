#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Mondo *World;
extern Punt_int Hits;
extern int Numhits;
extern long int Numrrifr;
extern long int Numtrasm;
extern long int Numrrifl;

void Refresh_ior(Intersezione Intersez)
{
  World->Actual_ior_depth++;
  World->Pila_ior[World->Actual_ior_depth].Prim=Intersez.Int_prim;
  World->Pila_ior[World->Actual_ior_depth].IOR=Intersez.Texture->Finish->IOR;
  World->Pila_ior[World->Actual_ior_depth].Entrante= !Intersez.Interno;
}

void Seleziona_ior(DBL &Actual_ior,DBL &Next_ior,Intersezione Intersez)
{
int i;

  Actual_ior=World->Pila_ior[World->Actual_ior_depth-1].IOR;

  if (World->Pila_ior[World->Actual_ior_depth].Entrante)
  {
    Next_ior=World->Pila_ior[World->Actual_ior_depth].IOR;
  }
  else
  {
    for (i=1; i<=World->Actual_ior_depth ; i++)
    {
      if ((World->Pila_ior[i].Prim==Intersez.Int_prim) && (World->Pila_ior[i].Entrante))
      {
        World->Actual_ior_depth=i-1;
      }
    }

    Next_ior=World->Pila_ior[World->Actual_ior_depth].IOR;

  }
}

boolean Create_refraction_dir(Vettore Vistadir,Vettore Normale,DBL Actual_ior, DBL Next_ior,Intersezione Intersez,Vettore Direzione,DBL &refr,DBL &refl)
{
DBL Cos1,Cos2,Coef,Inv_eta,Eta,d2,d1;
//Vettore Temp;

  Eta=Next_ior/Actual_ior;
  Inv_eta=1.0/Eta;
  Cos1=-Scaprd(Vistadir,Normale);

  d2=1.0-Inv_eta*Inv_eta*(1.0-Cos1*Cos1);
  if (d2<=0.0)
    return FALSE;

  Cos2=sqrt(d2);
  d1=Cos1;

  Coef=Eta*Cos2-Inv_eta*d1;

  d2=Inv_eta*Cos2;
  d1=(d1-d2)/(d1+d2);
  refl=d1*d1;

  d1=1.0/Cos1;
  d2=Inv_eta/Cos2;
  d1=(d1-d2)/(d1+d2);
  refl+=(d1*d1);
  refl/=2.0;
  refr=1.0-refl;

  Direzione[X]=Inv_eta*Vistadir[X]-Coef*Normale[X];
  Direzione[Y]=Inv_eta*Vistadir[Y]-Coef*Normale[Y];
  Direzione[Z]=Inv_eta*Vistadir[Z]-Coef*Normale[Z];
  Normalizza(Direzione);
  return TRUE;
}


DBL Do_refraction(Tipocolore Col_rifr,Raggio Ray,Intersezione Intersez,Vettore Normale)
{
DBL Actual_ior,Next_ior,refr,refl;
int Actual_depth;
Raggio Trasm_ray;

    if (Intersez.Texture->Finish->Pieno)
    {
      Actual_depth=World->Actual_ior_depth;
      Refresh_ior(Intersez);
      Seleziona_ior(Actual_ior,Next_ior,Intersez);

      if (Create_refraction_dir(Ray.Direzione,Normale,Actual_ior,Next_ior,Intersez,Trasm_ray.Direzione,refr,refl))
      {
         Numrrifr++;

         Assvet(Trasm_ray.Start,Intersez.Posizione);
         Trasm_ray.Tipo=RIFRATTO;
         Trasm_ray.Intensita=Col_rifr[F];

         if (Intersez.Texture->Finish->Traslucenza>0)
           Distribuisci(Trasm_ray.Direzione,Intersez.Texture->Finish->Traslucenza);

         Raytrace(Trasm_ray,Col_rifr);
         Col_rifr[R]*=refr;
         Col_rifr[G]*=refr;
         Col_rifr[B]*=refr;
         return refl;
      }
      else
      {
        World->Actual_ior_depth=Actual_depth;
        return -1.0;  //TIR
      }
    }
    else
    {
      Numtrasm++;
      Assvet(Trasm_ray.Start,Intersez.Posizione);
      Assvet(Trasm_ray.Direzione,Ray.Direzione);

      Trasm_ray.Intensita=Col_rifr[F];
      Trasm_ray.Tipo=RIFRATTO;
      Refresh_ior(Intersez);

      if (Intersez.Texture->Finish->Traslucenza>0)
        Distribuisci(Trasm_ray.Direzione,Intersez.Texture->Finish->Traslucenza);

      Raytrace(Trasm_ray,Col_rifr);
    }

  return 0.0;
}

