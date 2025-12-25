#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

void Trova_rotazione(Vettore Axis,Vettore Vet)
{
DBL len;

 Vet[X]=0.0;
 Vet[Y]=0.0;
 Vet[Z]=0.0;

 len=Lungvet(Axis);
 if (len<EPSILON) return;       //degenerato

 len=sqr(Axis[X])+sqr(Axis[Y]);
 if (len<EPSILON)               //parallelo alla z
 {
   if (Axis[Z]>0)
     Vet[X]=PI/2;
   else
     Vet[X]=-PI/2;
   return;
 }

 len=sqr(Axis[X])+sqr(Axis[Z]);
 if (len<EPSILON)               //parallelo alla y
 {
   if (Axis[Y]>0)
     Vet[X]=0;
   else
     Vet[X]=PI;
   return;
 }

 len=sqr(Axis[Y])+sqr(Axis[Z]);
 if (len<EPSILON)               //parallelo alla x
 {
   if (Axis[X]<0)
     Vet[Z]=PI/2;
   else
     Vet[Z]=-PI/2;
   return;
 }

 len=sqr(Axis[X]);
 if (len<EPSILON)               //nel piano yz
 {
   Vet[X]=atan2(Axis[Z],Axis[Y]);
   return;
 }

 len=sqr(Axis[Z]);
 if (len<EPSILON)               //nel piano xy
 {
   Vet[Z]=-atan2(Axis[X],Axis[Y]);
   return;
 }

 len=sqr(Axis[Y]);
 if (len<EPSILON)               //nel piano xz
 {
   Vet[X]=PI/2;  //ribalto <0 1 0> in <0 0 1>
   Vet[Y]=atan2(Axis[X],Axis[Z]);
   return;
 }

 Vet[X]=acos(Axis[Y]);
 Vet[Y]=atan2(Axis[X],Axis[Z]);

}


void Ordina(DBL &S1,DBL &S2)
{
DBL Scambio;
  if (S1>S2)
  {
    Scambio=S2; //Preservo il minimo
    S2=S1;      //sposto il massimo in s2
    S1=Scambio;  //sposto il minimo in s1
  }
}

void Scambia(DBL &S1,DBL &S2)
{
DBL Scambio;
  Scambio=S2; //Preservo il minimo
  S2=S1;      //sposto il massimo in s2
  S1=Scambio;  //sposto il minimo in s1
}

DBL Return_RGB(DBL q1,DBL q2,DBL hue)
{
  if (hue>360.0) hue-=360.0;
  if (hue<0.0) hue+=360.0;

  if (hue<60.0)
    return (q1+(q2-q1)*hue/60.0);
  else if (hue<180)
         return q2;
       else if (hue<240)
              return (q1+(q2-q1)*(240-hue)/60);
  return q1;
}

void HLS_to_RGB(Vettore4d sorg,Vettore4d dest)
{
DBL p1,p2;

  if (sorg[Z]<1.0e-5)
  {
    dest[X]=sorg[Y];
    dest[Y]=sorg[Y];
    dest[Z]=sorg[Y];
    return;
  }

  if (sorg[Y]<=0.5)
    p2=sorg[Y]*(1+sorg[Z]);
  else
    p2=sorg[Y]+sorg[Z]-sorg[Y]*sorg[Z];
  p1=2*sorg[Y]-p2;

  dest[X]=Return_RGB(p1,p2,sorg[X]+120.0);
  dest[Y]=Return_RGB(p1,p2,sorg[X]);
  dest[Z]=Return_RGB(p1,p2,sorg[X]-120.0);
  return;
}
