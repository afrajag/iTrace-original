#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "grid.h"
#include "bounds.h"

extern Mondo *World;

void Trasforma_bounding(Tipoprimitiva Prim)
{
int i;
Vettore s[8],Min,Max;

  if (Prim->flags&INFINITA) return;
  Prim->Bounding.Min[X]-=EPSILON;
  Prim->Bounding.Min[Y]-=EPSILON;
  Prim->Bounding.Min[Z]-=EPSILON;

  Prim->Bounding.Max[X]+=EPSILON;
  Prim->Bounding.Max[Y]+=EPSILON;
  Prim->Bounding.Max[Z]+=EPSILON;

  if (Prim->Prim_trasf==NULL) return;

  Assvet(Min,Prim->Bounding.Min);
  Assvet(Max,Prim->Bounding.Max);

  s[0][X]=Min[X]; s[0][Y]=Min[Y]; s[0][Z]=Min[Z];
  s[1][X]=Min[X]; s[1][Y]=Max[Y]; s[1][Z]=Min[Z];
  s[2][X]=Min[X]; s[2][Y]=Max[Y]; s[2][Z]=Max[Z];
  s[3][X]=Min[X]; s[3][Y]=Min[Y]; s[3][Z]=Max[Z];

  s[4][X]=Max[X]; s[4][Y]=Min[Y]; s[4][Z]=Min[Z];
  s[5][X]=Max[X]; s[5][Y]=Max[Y]; s[5][Z]=Min[Z];
  s[6][X]=Max[X]; s[6][Y]=Max[Y]; s[6][Z]=Max[Z];
  s[7][X]=Max[X]; s[7][Y]=Min[Y]; s[7][Z]=Max[Z];

  Trasforma_punto(s[0],Prim->Prim_trasf->Dir,s[0]);

  Assvet(Min,s[0]);
  Assvet(Max,s[0]);


  for (i=1 ; i<=7 ; i++)
  {
         Trasforma_punto(s[i],Prim->Prim_trasf->Dir,s[i]);

         Min[X]=MIN(s[i][X],Min[X]);
         Min[Y]=MIN(s[i][Y],Min[Y]);
         Min[Z]=MIN(s[i][Z],Min[Z]);

         Max[X]=MAX(s[i][X],Max[X]);
         Max[Y]=MAX(s[i][Y],Max[Y]);
         Max[Z]=MAX(s[i][Z],Max[Z]);
  }
  Assvet(Prim->Bounding.Min,Min);
  Assvet(Prim->Bounding.Max,Max);

}

/*
 * Check for intersection between bounding box and the given ray.
 * If there is an intersection between mindist and *maxdist along
 * the ray, *maxdist is replaced with the distance to the point of
 * intersection, and TRUE is returned.  Otherwise, FALSE is returned.
 *
 * If this routine is used to check for intersection with a volume
 * rather than a "hollow" box, one should first determine if
 * (ray->pos + mindist * ray->dir) is inside the bounding volume, and
 * call BoundsIntersect() only if it is not.
 */
int BoundsIntersect(Raggio ray,Vettore Min,Vettore Max ,DBL mindist,DBL &maxdist)
{
 DBL t, tmin, tmax;
 DBL dir, pos;

  tmax = maxdist;
  tmin = mindist;

  dir = ray.Direzione[X];
  pos = ray.Start[X];

  if (dir < 0)
  {
    t = (Min[X] - pos) / dir;
    if (t < tmin)
      return FALSE;
    if (t <= tmax)
      tmax = t;

    t = (Max[X] - pos) / dir;
    if (t >= tmin)
    {
      if (t > tmax)
        return FALSE;
      tmin = t;
    }
  }
  else
    if (dir > 0.)
    {
      t = (Max[X] - pos) / dir;
      if (t < tmin)
        return FALSE;
      if (t <= tmax)
        tmax = t;
      t = (Min[X] - pos) / dir;
      if (t >= tmin)
      {
        if (t > tmax)
          return FALSE;
        tmin = t;
      }
    }
    else
      if (pos < Min[X] || pos > Max[X])
        return FALSE;

  dir = ray.Direzione[Y];
  pos = ray.Start[Y];

  if (dir < 0)
  {
    t = (Min[Y] - pos) / dir;
    if (t < tmin)
      return FALSE;
    if (t <= tmax)
      tmax = t;
    t = (Max[Y] - pos) / dir;
    if (t >= tmin)
    {
      if (t > tmax)
        return FALSE;
      tmin = t;
    }
  }
  else
    if (dir > 0.)
    {
      t = (Max[Y] - pos) / dir;
      if (t < tmin)
        return FALSE;
      if (t <= tmax)
        tmax = t;
      t = (Min[Y] - pos) / dir;
      if (t >= tmin)
      {
        if (t > tmax)
          return FALSE;
        tmin = t;
      }
    }
    else
      if (pos < Min[Y] || pos > Max[Y])
        return FALSE;

  dir = ray.Direzione[Z];
  pos = ray.Start[Z];

  if (dir < 0)
  {
    t = (Min[Z] - pos) / dir;
    if (t < tmin)
      return FALSE;
    if (t <= tmax)
      tmax = t;
    t = (Max[Z] - pos) / dir;
    if (t >= tmin)
    {
      if (t > tmax)
        return FALSE;
      tmin = t;
    }
  }
  else
    if (dir > 0.)
    {
      t = (Max[Z] - pos) / dir;
      if (t < tmin)
        return FALSE;
      if (t <= tmax)
        tmax = t;
      t = (Min[Z] - pos) / dir;
      if (t >= tmin)
      {
        if (t > tmax)
          return FALSE;
        tmin = t;
      }
    }
    else
      if (pos < Min[Z] || pos > Max[Z])
        return FALSE;

        /*
         * If tmin == mindist, then there was no "near"
         * intersection farther than EPSILON away.
         */
  if (tmin == mindist)
  {
    if (tmax < maxdist)
    {
      maxdist = tmax;
      return TRUE;
    }
  }
  else
  {
    if (tmin < maxdist)
    {
      maxdist = tmin;
      return TRUE;
    }
  }
  return FALSE; /* hit, but not closer than maxdist */
}
