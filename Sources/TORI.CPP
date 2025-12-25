#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Inttori;
extern long int Inttoriok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_toro(Tipoprimitiva &Prim)
{
  Prim->Def.Def_toro->Centro[X]=0;
  Prim->Def.Def_toro->Centro[Y]=0;
  Prim->Def.Def_toro->Centro[Z]=0;
  Prim->Def.Def_toro->R_mag=1.0;
  Prim->Def.Def_toro->R_min=0.5;
  Prim->Def.Def_toro->Sturm=FALSE;
  Prim->Intersezioni=Intersezioni_toro;
  Prim->Normale=Normale_toro;
  Prim->ustep=16;
  Prim->vstep=8;
}

void Parse_toro(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;

  Prim->Tipo=TORO;
  Prim->Def.Def_toro = (Toro_prim *) imalloc(sizeof(Toro_prim),"Memoria non sufficiente per allocare il toro\n");
  Init_toro(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case RAGGI_TOKEN :
        Prim->Def.Def_toro->R_min=Parse_float();
        Prim->Def.Def_toro->R_mag=Parse_float();
        Ordina(Prim->Def.Def_toro->R_min,Prim->Def.Def_toro->R_mag);
      break;
      case STURM_TOKEN : Prim->Def.Def_toro->Sturm=TRUE; break;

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
}


void Normale_toro(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
Toro_prim *Torus;
DBL dist,posx,posy,xm,ym;

/*
 *  The code for the toroid is simpified by always having the axis
 *  be the z-axis and then transforming information to and from
 *  toroid space.
 *
 *  Flatten toroid by ignoring z. Now imagine a knife cutting from
 *  center of toroid to the ray intersection point(x,y). The point
 *  on the tube axis(a circle about the origin with radius 'a')
 *  where the knife cuts is (xm,ym,zm=0). Unflattening the toroid,
 *  the normal at the point [x,y,z] is (x-xm,y-ym,z). Of course, we
 *  must transform the normal back into world coordinates.
 *  Instead of messing with tan-1,sin and cos, we can find (xm,ym)
 *  by using the proportions:
 *
 *     xm     x           ym     y
 *    ---- = ----   and  ---- = ----
 *     a     dist         a     dist
 *
 *       a         is the swept radius
 *    [x,y,z]      is the point on the toroids surface
 *      dist       is the distance from the z-axis (x*x + y*y).
 *    [xm,ym,zm=0] is the point on the tube's axis
 *
 */

        Torus=obj->Def.Def_toro;
        /* find distance from axis */
        posx = Pos[X];
        posy = Pos[Y];
        dist = sqrt(posx * posx + posy * posy);

        if (dist > 1.0e-4)
        {
                xm = Torus->R_mag * posx / dist;
                ym = Torus->R_mag * posy / dist;
        }
        else /* ERROR - dist should not be < EPSILON (should never happen)*/
        {
                xm = 0.0;
                ym = 0.0;
        }

        /* normal is vector from [xm,ym,zm] to [x,y,z] */
        Normale[X] = posx - xm;
        Normale[Y] = posy - ym;
        Normale[Z] = Pos[Z];
        Normalizza(Normale);
}


boolean Dentro_toro(Vettore Pos,Tipoprimitiva Prim)
{
boolean Risultato;
Vettore Pos1,Pos2;
DBL Len;

  Assvet(Pos1,Pos);
  if (Prim->Prim_trasf!=NULL)
    Trasforma_punto(Pos1,Prim->Prim_trasf->Inv,Pos1);

  Risultato=FALSE;
  if (fabs(Pos1[Z])<Prim->Def.Def_toro->R_min)
  {
    Pos2[X]=Pos1[X];
    Pos2[Y]=Pos1[Z];
    Pos2[Z]=0;
    Len=Lungvet(Pos2);
    Mulvet(Pos2,Prim->Def.Def_toro->R_mag/Len,Pos2);
    Subvet(Pos2,Pos1,Pos2);
    Len=Lungvet(Pos2);
    if (Len<Prim->Def.Def_toro->R_min)
      Risultato=TRUE;
  }

  if (Prim->flags&INVERTITA) return (boolean)(! Risultato);
  else return Risultato;
}

void Assegna_bounding_toro(Tipoprimitiva Prim)
{
  Prim->flags &= ~INFINITA;
  Prim->Bounding.Min[X]=-(Prim->Def.Def_toro->R_mag+Prim->Def.Def_toro->R_min);
  Prim->Bounding.Min[Y]=-(Prim->Def.Def_toro->R_mag+Prim->Def.Def_toro->R_min);
  Prim->Bounding.Min[Z]=-Prim->Def.Def_toro->R_min;

  Prim->Bounding.Max[X]=Prim->Def.Def_toro->R_mag+Prim->Def.Def_toro->R_min;
  Prim->Bounding.Max[Y]=Prim->Def.Def_toro->R_mag+Prim->Def.Def_toro->R_min;
  Prim->Bounding.Max[Z]=Prim->Def.Def_toro->R_min;

}


byte Intersezioni_toro(Raggio Ray,Tipoprimitiva Obj_toro,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
/*
 * Original Equations for Toroid with position of (0,0,0) and axis (0,0,1)
 *
 * Equation for two circles of radius b centered at (-a,0,0) and (a,0,0)
 *
 *      ((R-a)^2 + z*2 - b*b) * ((R+a)^2 + z*z - b*b) = 0
 *
 *       a         is swept radius
 *       b         is tube  radius
 *
 * subsitute R*R = x*x + y*y  to rotate about z-axis
 *
 * and substitute the parametric ray equations:
 *
 *       x = x0 + t * x1;
 *       y = y0 + t * y1;
 *       z = z0 + t * z1;
 *
 * to get a Quartic in t.
 *
 *       c4*t^4 + c3*t^3 + c2*t^2 + c1*t + c0 = 0
 *
 * where the coefficients are:
 *
 *       c4 =   (x1s + y1s + z1s) * (x1s + y1s + z1s);
 *       c3 =   4.0 * (tx + ty + tz) * (x1s + y1s + z1s);
 *       c2 =   2.0 * (x1s + y1s + z1s) * (x0s + y0s + z0s - as - bs)
 *            + 4.0 * (tx + ty + tz)    * (tx + ty + tz)
 *            + 4.0 * as * z1s;
 *       c1 =   4.0 * (tx + ty + tz) * (x0s + y0s + z0s - as - bs)
 *            + 8.0 * as * tz;
 *       c0 =   (x0s + y0s + z0s - as - bs) * (x0s + y0s + z0s - as - bs)
 *            + 4.0 * as * (z0s - bs);
 *
 *       as        is swept radius squared
 *       bs        is tube  radius squared
 *      (x0,y0,z0) is origin of ray to be tested
 *      (x1,y1,z1) is direction vector of ray to be tested
 *       tx        is x0 * x1
 *       ty        is y0 * y1
 *       tz        is z0 * z1
 *
 *   Since the direction vector (x1,y1,z1) is normalized:
 *              (x1s + y1s + z1s) = 1.0
 *
 *   Also let     g2s = (x1 * x0) + (y1 * y0) + (z1 * z0)
 *    and let     g0s = (x0 * x0) * (y0 * y0) + (z0 * z0) - as - bs
 *    since these terms are used fairly often
 */
DBL c[5],s[4],Stretch;
register int num,i,intq,ohits;
register DBL g0s,g2s;
register DBL as,bs;
register DBL z0s,z1s,tz;

  Stretch=1.0;
  if(Obj_toro->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_toro->Prim_trasf->Inv);
  Mindist*=Stretch;
  Maxdist*=Stretch;


  Inttori++;
  intq=0;
  as  = Obj_toro->Def.Def_toro->R_mag_2;
  bs  = Obj_toro->Def.Def_toro->R_min_2;
  z0s = sqr(Ray.Start[Z]);
  z1s = sqr(Ray.Direzione[Z]);
  tz  = Ray.Start[Z]*Ray.Direzione[Z];
  g0s = sqr(Ray.Start[X]) + sqr(Ray.Start[Y]) +  z0s  -  as  -  bs;
  g2s = Ray.Start[X]*Ray.Direzione[X] + Ray.Start[Y]*Ray.Direzione[Y] + tz;

  c[4] =   1.0;
  c[3] =   4.0 * g2s;
  c[2] =   2.0 * (g0s  +  2.0 * g2s * g2s  +  2.0 * as * z1s);
  c[1] =   4.0 * (g2s*g0s  +  2.0*as*tz);
  c[0] =   g0s * g0s  +  4.0 * as * (z0s - bs);

  num=SolveQuartic(c,s,Obj_toro->Def.Def_toro->Sturm);

  if (num==0) return 0;

  if (!Tutte)
  {
    for(i=num-1;i>=0;i--)
    {
      if ((s[i]>Mindist) && (s[i]<Maxdist))
      {
        intq++;
        Inttoriok++;
        Int[0].Parametro=Maxdist=s[i];
        Int[0].Posizione[X]=Ray.Start[X]+s[i]*Ray.Direzione[X];
        Int[0].Posizione[Y]=Ray.Start[Y]+s[i]*Ray.Direzione[Y];
        Int[0].Posizione[Z]=Ray.Start[Z]+s[i]*Ray.Direzione[Z];
        Int[0].Int_prim=Obj_toro;
      }
    }
    if (intq>0)
    {
      Int[0].Parametro/=Stretch;
      return 1;
    }
  }

  else
  {
    ohits=Numhits;
    for(i=num-1;i>=0;i--)
    {
      if ((s[i]>Mindist) && (s[i]<Maxdist))
      {
        Int[Numhits].Parametro=s[i]/Stretch;
        Int[Numhits].Posizione[X]=Ray.Start[X]+s[i]*Ray.Direzione[X];
        Int[Numhits].Posizione[Y]=Ray.Start[Y]+s[i]*Ray.Direzione[Y];
        Int[Numhits].Posizione[Z]=Ray.Start[Z]+s[i]*Ray.Direzione[Z];
        Int[Numhits].Int_prim=Obj_toro;
        Inttoriok++;
        Numhits++;
      }
    }
    return(Numhits-ohits);
  }
  return 0;
}
