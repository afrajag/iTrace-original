#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "material.h"

extern DBL Frequenze[MAX_NUMBER_OF_WAVES];
extern Vettore Sorgenti[MAX_NUMBER_OF_WAVES];

#define HEXVAL 0.866025403784
static double am;

DBL Agate_patt(Vettore Pos,Puntpattstruct Patt)
{
register DBL Noise_val, Turb;

  Turb = Turbulence(Pos[X],Pos[Y],Pos[Z],Patt->Omega,
                    Patt->Lambda,Patt->Octaves);//*Patt->Agate_Turb_Scale;
  Noise_val = 0.5 * (Cycloidal(1.3 * Turb + 1.1 * Pos[Z]) + 1.0);
  if (Noise_val <= 0.0) Noise_val = 0.0;
  else
  {
    Noise_val = (Noise_val > 1.0 ? 1.0 : Noise_val);
    Noise_val = pow(Noise_val, 0.77);
  }
  return (Noise_val);
}


DBL Bozo_patt(Vettore Pos,Puntpattstruct Patt)
{
  return (Noise (Pos[X],Pos[Y],Pos[Z]));
}


DBL Brick_patt(Vettore Pos,Puntpattstruct Patt)
{
DBL Xr, Yr, Zr;

   Xr = fabs(modf(Pos[X],&am));
   Yr = fabs(modf(Pos[Y],&am));
   Zr = fabs(modf(Pos[Z],&am));

   if ((Xr > 0) && (Xr < Patt->vals.Mortar))
     return 0;
   if ((Yr > 0) && (Yr < Patt->vals.Mortar))
     return 0;
   if ((Zr > 0) && (Zr < Patt->vals.Mortar))
     return 0;
   return 1;
}

DBL Brick2_patt(Vettore Pos,Puntpattstruct Patt)
{
DBL Xr, Zr;
int p;

   if (Pos[Z]<0) Pos[Z]=Pos[Z]-1.0;

   p=(int)fabs(Pos[Z]);
   if (p&1) Pos[X]+=0.5;

   if (Pos[Z]<0.0)
     Zr = 1-fabs(modf(Pos[Z],&am));
   else
     Zr = fabs(modf(Pos[Z],&am));

   if (Pos[X]<0.0)
     Xr = 1-fabs(modf(Pos[X],&am));
   else
     Xr = fabs(modf(Pos[X],&am));

   if ((Xr > 0) && (Xr < Patt->vals.Mortar))
     return 0;
   if ((Zr > 0) && (Zr < Patt->vals.Mortar))
     return 0;
   return 1;
}


DBL Checker_patt(Vettore Pos,Puntpattstruct Patt)
{
int value;

  value = (int)(floor(Pos[X]+0.001) +
                floor(Pos[Y]+0.001) +
                floor(Pos[Z]+0.001));

  if (value & 1)
  {
    return (1.0);
  }
  else
  {
    return (0.0);
  }
}

DBL Circles_patt(Vettore Pos,Puntpattstruct Patt)
{
DBL Temp;

   Temp=sqr( modf(fabs(Pos[X]+0.5),&am)-0.5 )+
        sqr( modf(fabs(Pos[Y]+0.5),&am)-0.5 )+
        sqr( modf(fabs(Pos[Z]+0.5),&am)-0.5 );
   if (Temp <= 0.25)
     return 0;
   else
     return 1;
}


DBL Gradient_patt(Vettore Pos,Puntpattstruct Patt)
{
DBL Value = 0.0;

  if (Patt->vals.Gradient_vet[X] != 0.0)
  {
    Pos[X] = FABS(Pos[X]);
    Value += Pos[X] - FLOOR(Pos[X]);
  }
  if (Patt->vals.Gradient_vet[Y] != 0.0)
  {
    Pos[Y] = FABS(Pos[Y]);
    Value += Pos[Y] - FLOOR(Pos[Y]);
  }
  if (Patt->vals.Gradient_vet[Z] != 0.0)
  {
    Pos[Z] = FABS(Pos[Z]);
    Value += Pos[Z] - FLOOR(Pos[Z]);
  }
  Value = ((Value > 1.0) ? fmod(Value, 1.0) : Value); /* clamp to 1.0 */
  return Value;

}


DBL Granito_patt(Vettore Pos,Puntpattstruct Patt)
{
register int i;
register DBL Temp, Noise_val = 0.0, Freq = 1.0;

  for (i = 0; i < 6 ; Freq *= 2.0, i++)
  {
    Temp = 0.5 - Noise (Pos[X]*4*Freq , Pos[Y]*4*Freq , Pos[Z]*4*Freq);
    Temp = FABS(Temp);
    Noise_val += Temp / Freq;
  }
  return Noise_val;
}


DBL Hexagon_patt(Vettore Pos,Puntpattstruct Patt)
{
DBL xp,zp;
int i;

  xp=Pos[X]/3.0;
  zp=Pos[Z]/(6.0*HEXVAL);

  if (xp<0.0)
    xp=modf(xp,&am)+1.0;
  else
    xp=modf(xp,&am);

  if (zp<0.0)
    zp=modf(zp,&am)+1.0;
  else
    zp=modf(zp,&am);


  if (xp>0.5)
  {
    xp=xp-0.5;
    zp=zp-0.5;
    if (zp<0.0)
      zp=1.0+zp;
  }

  xp*=6.0;
  zp*=6.0;


  i=(xp>1.0?(xp>2.0?3:2):1);

  switch (i)
  {
    case 1:
      if (zp>5.0) return 0;
      if (zp>3.0) return 2;
      if (zp>1.0) return 1;
      return 0;
    break;

    case 2:
      xp-=1.0;
      if (zp>5.0)
      {
        zp=zp-5.0;
        if (xp>zp) return 1;
        return 0;
      }

      if (zp>4.0)
      {
        zp=zp-4.0;
        if (1-xp>zp) return 2;
        return 1;
      }

      if (zp>3.0)
      {
        zp=zp-3.0;
        if (xp>zp) return 0;
        return 2;
      }

      if (zp>2.0)
      {
        zp=zp-2.0;
        if (1-xp>zp) return 1;
        return 0;
      }

      if (zp>1.0)
      {
        zp=zp-1.0;
        if (xp>zp) return 2;
        return 1;
      }

      if (1-xp>zp) return 0;
        return 2;

    break;

    case 3:
      if (zp>4.0) return 1;
      if (zp>2.0) return 0;
      return 2;
    break;
  }
  return 0;
}

DBL Mandel_patt(Vettore Pos,Puntpattstruct Patt)
{
DBL a,b,A2,B2;
int It_max,Col;
  a = Pos[X]; A2 = a*a;
  b = Pos[Y]; B2 = b*b;
  It_max = Patt->vals.Iterazioni;
  for (Col=0;Col<It_max;Col++)
  {
     b  = 2*a*b + Pos[Y];
     a  = A2 - B2 + Pos[X];
     A2 = a*a;
     B2 = b*b;
     if (A2 + B2 > 4.0)
       break;
  }
  return (DBL)(Col / It_max);
}


DBL Marble_patt(Vettore Pos,Puntpattstruct Patt)
{
register DBL Turb;

  if (Patt->Turb>0.0)
    Turb =  Turbulence(Pos[X],Pos[Y],Pos[Z],Patt->Omega,Patt->Lambda,
                       Patt->Octaves)*Patt->Turb;
  else
    Turb = 0.0;

  return (Pos[X] + Turb);

}

DBL Painted_patt(Vettore Pos,Puntpattstruct Patt)
{
/*Vettore Colour_Vector;

  Dnoise(Colour_Vector,Pos[X],Pos[Y],Pos[Z]);
  Col_sup[R]=Colour_Vector[X];
  Col_sup[G]=Colour_Vector[Y];
  Col_sup[B]=Colour_Vector[Z];
  Col_sup[F]=0.0;
*/
  return 1;
}

DBL Radial_patt(Vettore Pos,Puntpattstruct Patt)
{
register DBL Value;

  if ( (fabs(Pos[X])<0.001) && (fabs(Pos[Z])<0.001))
    return 0.25;
  else
    return (0.25+(atan2(Pos[X],Pos[Z])+PI)/(2*PI));
}


DBL Spotted_patt(Vettore Pos,Puntpattstruct Patt)
{
  return (Noise (Pos[X],Pos[Y],Pos[Z]));
}

DBL Wood_patt(Vettore Pos,Puntpattstruct Patt)
{
Vettore Woodturbulence,Point;

  if (Patt -> Turb>0.0)
  {
    Dturbulence (Woodturbulence,Pos[X],Pos[Y],Pos[Z],Patt->Omega,Patt->Lambda,Patt->Octaves);

    Point[X] = Cycloidal((Pos[X] + Woodturbulence[X])* Patt -> Turb);
    Point[Y] = Cycloidal((Pos[Y] + Woodturbulence[Y])* Patt -> Turb);
  }
  else
  {
    Point[X] = 0.0;
    Point[Y] = 0.0;
  }

  Point[X] += Pos[X];
  Point[Y] += Pos[Y];
  Point[Z] = 0.0;

  return (Lungvet(Point));

}

DBL Leopard_patt(Vettore Pos,Puntpattstruct Patt)
{
register DBL Temp1,Temp2,Temp3;

  Temp1 = sin(Pos[X]);
  Temp2 = sin(Pos[Y]);
  Temp3 = sin(Pos[Z]);
  return (sqr((Temp1+Temp2+Temp3)/3));

}

DBL Onion_patt(Vettore Pos,Puntpattstruct Patt)
{
register DBL Noise_val;

  return (fmod(sqrt( sqr(Pos[X])+sqr(Pos[Y])+sqr(Pos[Z]) ),1.0));
}


DBL Ripples_patt(Vettore Pos,Puntpattstruct Patt)
{
int i;
Vettore Point;
DBL Length, Scalar, Index;

  for (i=0 ; i<Patt->vals.Numero_onde; i++)
  {
    Subvet(Point, Pos, Sorgenti[i]);
    Length=Scaprd(Point, Point);
    if (Length == 0.0)
      Length = 1.0;
    else
      Length = sqrt(Length);

    Index = Length * Patt->Freq + Patt->Phase;

    Scalar += Cycloidal(Index);
  }
  Scalar = 0.5*(1.0+(Scalar / (DBL)Patt->vals.Numero_onde));

  return (Scalar);
}


DBL Waves_patt(Vettore Pos,Puntpattstruct Patt)
{
int i;
Vettore Point;
DBL Length, Scalar, Index;

  for (i=0 ; i<Patt->vals.Numero_onde; i++)
  {
    Subvet(Point, Pos, Sorgenti[i]);
    Length=Scaprd(Point, Point);
    if (Length == 0.0)
      Length = 1.0;
    else
      Length = sqrt(Length);

    Index = Length * Patt->Freq * Frequenze[i] + Patt->Phase;

    Scalar += Cycloidal(Index)/Frequenze[i];
  }

  Scalar = 0.2*(2.5+(Scalar / (DBL)Patt->vals.Numero_onde));

  return (Scalar);
}


DBL Dents_patt(Vettore Pos,Puntpattstruct Patt)
{
DBL Noise_var;

   Noise_var = Noise (Pos[X],Pos[Y],Pos[Z]);

   return (Noise_var * Noise_var * Noise_var);
}


DBL Wrinkles_patt(Vettore Pos,Puntpattstruct Patt)
{
int i;
Vettore temp;
DBL lambda = 2.0;
DBL omega = 0.5;
DBL value;

  value = Noise(Pos[X],Pos[Y],Pos[Z]);

  for (i = 1; i < 10; i++)
  {
    Mulvet(temp,lambda,Pos);

    //VScale(temp,EPoint,lambda);

    value += omega * Noise(temp[X],temp[Y],temp[Z]);

    lambda *= 2.0;

    omega *= 0.5;
  }
  return(value/2.0);


}
