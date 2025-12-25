#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Mondo *World;

void GetMu(Tipocolore Mu,Tipocolore F0)
{
  Mu[R]=(1+sqrt(F0[R]))/(1-sqrt(F0[R]));
  Mu[G]=(1+sqrt(F0[G]))/(1-sqrt(F0[G]));
  Mu[B]=(1+sqrt(F0[B]))/(1-sqrt(F0[B]));
}

DBL GetF(DBL phi,DBL mu)
{
DBL theta,value;

  if (phi<0.005) phi=0.005;
  theta=asin(sin(phi)/mu);
  value=( sqr(sin(phi-theta))/sqr(sin(phi+theta))+
          sqr(tan(phi-theta))/sqr(tan(phi+theta)) )/2;
  return (value);
}


void Cook_shader(Tipocolore Colore,Shader_struct *S)
{
Tipocolore Int,Mu,Intspec;
DBL NH,NV,VH,D,G_,Fre,Gs,Gm,Rs,phi,alpha;
Vettore H;


  Int[R]=S->Cos_a*S->Col_luc[R]*S->Filtro[R];
  Int[G]=S->Cos_a*S->Col_luc[G]*S->Filtro[G];
  Int[B]=S->Cos_a*S->Col_luc[B]*S->Filtro[B];

  if ((S->Fin->Specular[R]>0.0) || (S->Fin->Specular[G]>0.0) || (S->Fin->Specular[B]>0.0))
  {
    GetMu(Mu,S->Col_sup);
    Subvet(H,S->Ldir,S->Vdir);
    Normalizza(H);
    NH=Scaprd(S->Normale,H);
    NV=-Scaprd(S->Normale,S->Vdir);
    VH=-Scaprd(S->Vdir,H);

    alpha=acos(NH);

    if (alpha>(PI/2))  // non c'e' componente speculare
    {
      Colore[R]+=(Int[R]*S->Fin->Diffuso[R]*S->Col_sup[R]);
      Colore[G]+=(Int[G]*S->Fin->Diffuso[G]*S->Col_sup[G]);
      Colore[B]+=(Int[B]*S->Fin->Diffuso[B]*S->Col_sup[B]);
    }
    else
    {
      D=1/sqr(S->Fin->Rugosita)/sqr(sqr(cos(alpha)))*exp(-sqr(tan(alpha))/sqr(S->Fin->Rugosita));

      Gm=2*NH*NV/VH;
      Gs=2*NH*S->Cos_a/VH;

      if (Gs<Gm)
        G_=Gs;
      else
        G_=Gm;

      if (G_<0)
      {
        Colore[R]+=(Int[R]*S->Fin->Diffuso[R]*S->Col_sup[R]);
        Colore[G]+=(Int[G]*S->Fin->Diffuso[G]*S->Col_sup[G]);
        Colore[B]+=(Int[B]*S->Fin->Diffuso[B]*S->Col_sup[B]);
      }
      else
      {
        if (G_>1)
          Rs=D/(PI*NV*S->Cos_a);
        else
          Rs=D*G_/(PI*NV*S->Cos_a);

        phi=acos(S->Cos_a);

        Fre=GetF(phi,Mu[R]);
        Intspec[R]=Fre*Rs;

        Fre=GetF(phi,Mu[G]);
        Intspec[G]=Fre*Rs;

        Fre=GetF(phi,Mu[B]);
        Intspec[B]=Fre*Rs;

        Colore[R]+=(Int[R]*(S->Fin->Diffuso[R]*S->Col_sup[R]+S->Fin->Specular[R]*Intspec[R]));
        Colore[G]+=(Int[G]*(S->Fin->Diffuso[G]*S->Col_sup[G]+S->Fin->Specular[G]*Intspec[G]));
        Colore[B]+=(Int[B]*(S->Fin->Diffuso[B]*S->Col_sup[B]+S->Fin->Specular[B]*Intspec[B]));
      }
    }
  }
  else  //speculare == 0
  {
    Colore[R]+=(Int[R]*S->Fin->Diffuso[R]*S->Col_sup[R]);
    Colore[G]+=(Int[G]*S->Fin->Diffuso[G]*S->Col_sup[G]);
    Colore[B]+=(Int[B]*S->Fin->Diffuso[B]*S->Col_sup[B]);
  }
  return;
}


