#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Mondo *World;

DBL distribution(DBL Rugosita,Vettore ldir,Vettore raydir,Vettore Normale,int type)
{
DBL factor;
Vettore viewdir,halfway;
DBL r,c,alpha,exponent,hdotn;

  Mulvet(viewdir,-1.0,raydir);

  factor = 0;
  if (Rugosita==0.0)
    return 0;

  Addvet(halfway,ldir,viewdir);
  Normalizza(halfway);
  hdotn = Scaprd(halfway, Normale);

  if (hdotn < EPSILON)
    return 0;

  switch (type)
  {
    case BLINN_DISTRIB :
      if (Rugosita != 1.0)
        factor = pow(hdotn, 1 /Rugosita);
      else
        factor = hdotn;
    break;

    case GAUSS_DISTRIB :
      alpha = acos(hdotn);
      exponent = (alpha / Rugosita);
      exponent = -exponent * exponent;
      factor = exp(exponent);
    break;

    case COOK_DISTRIB :
      c = sqr(hdotn);
      r = sqr(Rugosita);
      exponent = -((1 / c) - 1) / r;
      c = c * c;
      factor = exp(exponent) / (c * 4 * PI * r);
    break;

    case REITZ_DISTRIB :
      c = sqr(hdotn);
      r = sqr(Rugosita);
      factor = r / (c * (r - 1) + 1);
      factor = sqr(factor);
    break;

    default:
      factor=0;
    break;

  }
  return factor;
}

void Phong_shader(Tipocolore Colore,Shader_struct *S)
{
DBL Cos_c;
Vettore Refl_ray;


  if ((S->Fin->Specular[R]>0.0) || (S->Fin->Specular[G]>0.0) || (S->Fin->Specular[B]>0.0))
  {
    if (S->Fin->Distribuzione==PHONG_DISTRIB)
    {
      Mulvet(Refl_ray,-2*Scaprd(S->Ldir,S->Normale),S->Normale);
      Addvet(Refl_ray,Refl_ray,S->Ldir);
      Normalizza(Refl_ray);
      Cos_c=Scaprd(Refl_ray,S->Vdir);

      if (Cos_c>0)
        Cos_c=pow(Cos_c,1.0/S->Fin->Rugosita);
      else
        Cos_c=0;
    }
    else
      Cos_c=distribution(S->Fin->Rugosita, S->Ldir,S->Vdir,S->Normale,S->Fin->Distribuzione);

    if (S->Fin->Metallico==FALSE)
    {
      Colore[R]+=Cos_c*S->Fin->Specular[R]*S->Col_luc[R]*S->Filtro[R];
      Colore[G]+=Cos_c*S->Fin->Specular[G]*S->Col_luc[G]*S->Filtro[G];
      Colore[B]+=Cos_c*S->Fin->Specular[B]*S->Col_luc[B]*S->Filtro[B];
    }
    else
    {
      Colore[R]+=Cos_c*S->Fin->Specular[R]*S->Col_sup[R]*S->Filtro[R];
      Colore[G]+=Cos_c*S->Fin->Specular[G]*S->Col_sup[G]*S->Filtro[G];
      Colore[B]+=Cos_c*S->Fin->Specular[B]*S->Col_sup[B]*S->Filtro[B];
    }
  }

  if ((S->Fin->Diffuso[R]>0.0) || (S->Fin->Diffuso[G]>0.0) || (S->Fin->Diffuso[B]>0.0))
  {
    Colore[R]+=(S->Cos_a*S->Fin->Diffuso[R]*S->Col_sup[R]*S->Col_luc[R]*S->Filtro[R]);
    Colore[G]+=(S->Cos_a*S->Fin->Diffuso[G]*S->Col_sup[G]*S->Col_luc[G]*S->Filtro[G]);
    Colore[B]+=(S->Cos_a*S->Fin->Diffuso[B]*S->Col_sup[B]*S->Col_luc[B]*S->Filtro[B]);
  }
  return;
}

