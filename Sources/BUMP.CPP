#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "material.h"

extern DBL Frequenze[MAX_NUMBER_OF_WAVES];
extern Vettore Sorgenti[MAX_NUMBER_OF_WAVES];

DBL Ripples_bump(Vettore Pos,Tipobump Bump,Vettore Normal)
{
int i;
Vettore Point;
DBL Length, Scalar, Index;

  for (i=0 ; i<Bump.patt.vals.Numero_onde; i++)
  {
    Point[X]=Pos[X];
    Point[Y]=Pos[Y];
    Point[Z]=Pos[Z];
    Subvet(Point, Point, Sorgenti[i]);
    Length=Scaprd(Point, Point);
    if (Length == 0.0) Length = 1.0;

    Length = sqrt(Length);
    Index = Length*Bump.patt.Freq + Bump.patt.Phase;
    Scalar = Cycloidal(Index) * Bump.Bump_amount;

    Mulvet(Point,Scalar/(Length*Bump.patt.vals.Numero_onde),Point);
    Addvet (Normal, Normal, Point);
  }
  Normalizza (Normal);
  return 1.0;
}

DBL Waves_bump(Vettore Pos,Tipobump Bump,Vettore Normal)
{
int i;
Vettore Point;
DBL Length, Scalar, Index;

  for (i=0 ; i<Bump.patt.vals.Numero_onde; i++)
  {
    Subvet(Point, Pos, Sorgenti[i]);
    Length=Scaprd(Point, Point);
    if (Length == 0.0)
      Length = 1.0;
    else
      Length = sqrt(Length);

    Index = Length * Bump.patt.Freq * Frequenze[i] + Bump.patt.Phase;

    Scalar = Cycloidal(Index) * Bump.Bump_amount / Frequenze[i];

    Mulvet(Point,Scalar/(Length*Bump.patt.vals.Numero_onde),Point);
    Addvet (Normal, Normal, Point);
  }
  Normalizza (Normal);
  return 1.0;
}


DBL Bumps_bump(Vettore Pos,Tipobump Bump,Vettore Normal)
{
Vettore Bump_turb;
   if (Bump.Bump_amount == 0.0) return 1.0;

   Dnoise (Bump_turb, Pos[X], Pos[Y],Pos[Z]);
   Mulvet(Bump_turb,Bump.Bump_amount,Bump_turb);
   Addvet (Normal,Normal,Bump_turb);
   Normalizza (Normal);
   return 1.0;
}

DBL Dents_bump(Vettore Pos,Tipobump Bump,Vettore Normal)
{
Vettore Stucco_turb;
DBL Noise_var;

   if (Bump.Bump_amount == 0.0) return 1.0;

   Noise_var = Noise (Pos[X],Pos[Y],Pos[Z]);

   Noise_var = Noise_var * Noise_var * Noise_var * Bump.Bump_amount;

   Dnoise(Stucco_turb,Pos[X],Pos[Y],Pos[Z]);

   Mulvet (Stucco_turb,Noise_var, Stucco_turb);
   Addvet (Normal, Normal, Stucco_turb);
   Normalizza (Normal);
   return 1.0;
}

DBL Wrinkles_bump(Vettore Pos,Tipobump Bump,Vettore Normal)
{
int i;
DBL Scale;
Vettore Result, Value;

   if (Bump.Bump_amount == 0.0) return 1.0;

   Scale=1.0;

   Result[X] = 0.0;
   Result[Y] = 0.0;
   Result[Z] = 0.0;

   for (i=0; i<10; i++)
   {
      Dnoise(Value,Pos[X] * Scale,Pos[Y] * Scale,Pos[Z] * Scale);
      Result[X]+= fabs(Value[X] / Scale);
      Result[Y]+= fabs(Value[Y] / Scale);
      Result[Z]+= fabs(Value[Z] / Scale);
      Scale=Scale*2.0;
   }

   Mulvet(Result,Bump.Bump_amount,Result);
   Addvet (Normal, Normal, Result);
   Normalizza (Normal);
   return 1.0;
}

Vettore Pyramid_Vect [4] =
{
  { 0.942809041,-0.333333333, 0.0        },
  {-0.471404521,-0.333333333, 0.816496581},
  {-0.471404521,-0.333333333,-0.816496581},
  { 0.0        , 1.0        , 0.0        }
};

#define DELTA 0.02

DBL Pattern_bump(Vettore Pos,Tipobump Bump,Vettore Normal)
{
DBL am,val,ind;
int i;
Vettore P;

    am=Bump.Bump_amount * -5.0;

    for(i=0; i<=3; i++)
    {
      P[X]=Pos[X]+DELTA*Pyramid_Vect[i][X];
      P[Y]=Pos[Y]+DELTA*Pyramid_Vect[i][Y];
      P[Z]=Pos[Z]+DELTA*Pyramid_Vect[i][Z];

      switch (Bump.patt.Patt3d)
      {
        case BI_PATT :        //CHECHER,HEXAGON,BRICK ........
          ind=Bump.Patt_fun(P,&(Bump.patt));
        break;

        case COLOR_MAPPED :      //WOOD,MARBLE,AGATE .......
          ind=Bump.Patt_fun(P,&(Bump.patt));
          Correct_patt_val(ind,&(Bump.patt));
        break;
      }

      if (Bump.Slopemap!=NULL)
        val=Computeslope(Bump.Slopemap,Bump.numsmap,ind);
      else
        val=0.0;

      Normal[X]=Normal[X]+val*am*Pyramid_Vect[i][X];
      Normal[Y]=Normal[Y]+val*am*Pyramid_Vect[i][Y];
      Normal[Z]=Normal[Z]+val*am*Pyramid_Vect[i][Z];
    }

  Normalizza (Normal);
  return 1.0;
}


