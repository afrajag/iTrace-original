#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "grid.h"
#include "bounds.h"

extern Mondo *World;
extern long VoxDataAllocati;
unsigned long int raynumber=1;
extern Punt_int Hits;
extern int Numhits;


boolean De_union(Tipoprimitiva &Prim)
{
Tipoprimitiva Ultscan,Eliminata,Precedente,Prossima,Scanprim;
boolean Successivo;

  Successivo=FALSE;
  Eliminata=NULL;
  Precedente=Prim;

  Scanprim=Prim;
  while(Scanprim!=NULL)
  {
    Prossima=Scanprim->Prossima_prim;

    if ((Scanprim->Tipo==CSG) && (Scanprim->Def.Def_CSG->Operazione==CSG_UN)) //elimino
    {
      Eliminata=Scanprim;

      Ultscan=Eliminata->Def.Def_CSG->Primitive;
      while (Ultscan!=NULL)
      {
        if (Eliminata->Clip!=NULL)
        {
          Ultscan->Clip=Eliminata->Clip;
          Ultscan->Clip_int=Ultscan->Intersezioni;
          Ultscan->Intersezioni=Intersezioni_Clip;
        }
        Ultscan=Ultscan->Prossima_prim;
      }

      for (Ultscan=Eliminata->Def.Def_CSG->Primitive; Ultscan->Prossima_prim!=NULL; Ultscan=Ultscan->Prossima_prim);

      if (Successivo)
      {
        Ultscan->Prossima_prim=Prossima;
        Precedente->Prossima_prim=Eliminata->Def.Def_CSG->Primitive;
      }
      else
      {
        Ultscan->Prossima_prim=Prossima;
        Prim=Eliminata->Def.Def_CSG->Primitive; //in questo caso cambia prim;
      }
      return TRUE;
    }
    else //non elimino
    {
      Successivo=TRUE;
      Precedente=Scanprim;
    }
    Scanprim=Prossima;
  }
  return FALSE;
}

void AllocaGrid(Puntgrid &Actgrid)
{
  if ((Actgrid = (Grid *) malloc(sizeof(Grid))) == NULL)
  {
   printf("Memoria non sufficiente per allocare la Grid\n");
   exit(EXIT_FAILURE);
  }
}


void Separa_liste(Tipoprimitiva &Prim)
{
Tipoprimitiva Scanprim,Eliminata,Precedente,Prossima;
boolean Successivo;

  Scanprim=Prim;
  Successivo=FALSE;
  Eliminata=NULL;
  Precedente=Prim;
  while(Scanprim!=NULL)
  {
    Prossima=Scanprim->Prossima_prim;

    if ((Scanprim->flags&INFINITA) || (Scanprim->flags&NO_OPT)) //elimino
    {
      //elimina primitiva dalla lista e inserisci la nella lista unbounded
      Eliminata=Scanprim;


      if (Successivo)
      {
        Precedente->Prossima_prim=Eliminata->Prossima_prim;

        Eliminata->Prossima_prim=World->Unbounded;
        World->Unbounded=Eliminata;
      }
      else
      {
        Prim=Eliminata->Prossima_prim; //cambio effettivamente prim

        Eliminata->Prossima_prim=World->Unbounded;
        World->Unbounded=Eliminata;

      }
    }
    else //non elimino
    {
      Precedente=Scanprim;
      Successivo=TRUE;
    }

    Scanprim=Prossima;
  }
}

void DimGrid(Grid *Actgrid)
{
Tipoprimitiva Prim;

  Prim=Actgrid->Primitive;
  while(Prim!=NULL)
  {
    if (!(Prim->flags&INFINITA))
    {
      Actgrid->Min[X]=min(Actgrid->Min[X],Prim->Bounding.Min[X]);
      Actgrid->Min[Y]=min(Actgrid->Min[Y],Prim->Bounding.Min[Y]);
      Actgrid->Min[Z]=min(Actgrid->Min[Z],Prim->Bounding.Min[Z]);
      Actgrid->Max[X]=max(Actgrid->Max[X],Prim->Bounding.Max[X]);
      Actgrid->Max[Y]=max(Actgrid->Max[Y],Prim->Bounding.Max[Y]);
      Actgrid->Max[Z]=max(Actgrid->Max[Z],Prim->Bounding.Max[Z]);
    }
    Prim=Prim->Prossima_prim;
  }

  Actgrid->Min[X]-=EPSILON;
  Actgrid->Min[Y]-=EPSILON;
  Actgrid->Min[Z]-=EPSILON;
  Actgrid->Max[X]+=EPSILON;
  Actgrid->Max[Y]+=EPSILON;
  Actgrid->Max[Z]+=EPSILON;
}



void AllocaVoxel(Grid *Actgrid)
{
int x,y,z;

  if ((Actgrid->Voxel = (VoxData ****) malloc(Actgrid->Nx * sizeof(VoxData ***)))==NULL)
  {
   printf("Memoria non sufficiente per allocare la Grid***\n");
   exit(EXIT_FAILURE);
  }
  for (x = 0; x < Actgrid->Nx; x++)
  {
    if ((Actgrid->Voxel[x] = (VoxData ***) malloc(Actgrid->Ny * sizeof(VoxData **)))==NULL)
    {
      printf("Memoria non sufficiente per allocare la Grid**\n");
      exit(EXIT_FAILURE);
    }
    for (y = 0; y < Actgrid->Ny; y++)
      if((Actgrid->Voxel[x][y] = (VoxData **) malloc(Actgrid->Nz * sizeof(VoxData *)))==NULL)
      {
        printf("Memoria non sufficiente per allocare la Grid*\n");
        exit(EXIT_FAILURE);
      }
  }
  for (x = 0; x < Actgrid->Nx; x++)
    for (y = 0; y < Actgrid->Ny; y++)
      for (z = 0; z < Actgrid->Nz; z++)
        Actgrid->Voxel[x][y][z]=NULL;
}

boolean pos2grid(Grid *Actgrid,Vettore pos, int index[3])
{
        index[X] = (int)(x2voxel(Actgrid,pos[X]));
        index[Y] = (int)(y2voxel(Actgrid,pos[Y]));
        index[Z] = (int)(z2voxel(Actgrid,pos[Z]));

        if (index[X] == Actgrid->Nx)
          index[X]--;
        if (index[Y] == Actgrid->Ny)
          index[Y]--;
        if (index[Z] == Actgrid->Nz)
          index[Z]--;

        if (index[X] < 0 || index[X] >= Actgrid->Nx ||
            index[Y] < 0 || index[Y] >= Actgrid->Ny ||
            index[Z] < 0 || index[Z] >= Actgrid->Nz)
                return FALSE;
        return TRUE;
}

void InGrid(Grid *Actgrid,Tipoprimitiva obj)
{
int x, y, z, low[3], high[3];
VoxData *Temp;

        /*
         * This routine should *never* be passed an unbounded object, but...
         */
  if (!pos2grid(Actgrid,obj->Bounding.Min, low) ||
      !pos2grid(Actgrid,obj->Bounding.Max, high) ||
      (obj->flags&INFINITA) )
  {
                /*
                 * Geom is partially on wholly outside of
                 * grid -- this should never happen, but just
                 * in case...
                 */
    printf("Ingrid ha trovato un oggetto non bounded\n");
    exit(EXIT_FAILURE);
  }

        /*
         * For each voxel that intersects the object's bounding
         * box, add pointer to this object to voxel's linked list.
         */
  for (x = low[X]; x <= high[X]; x++)
  {
    for (y = low[Y]; y <= high[Y]; y++)
    {
      for (z = low[Z]; z <= high[Z]; z++)
      {
        if ((Temp = (VoxData *)malloc(sizeof(VoxData)))==NULL)
        {
          printf("Ingrid : Memoria insufficiente per allocare VoxData\n");
          exit(EXIT_FAILURE);
        }
        VoxDataAllocati++;
        Temp->Data = obj;
        Temp->Next = Actgrid->Voxel[x][y][z];
        Actgrid->Voxel[x][y][z] = Temp;
      }
    }
  }
}


void InitGrid(Grid *Actgrid)
{
Tipoprimitiva Prim;

  Actgrid->Voxsize[X] = (Actgrid->Max[X]-Actgrid->Min[X])/Actgrid->Nx;
  Actgrid->Voxsize[Y] = (Actgrid->Max[Y]-Actgrid->Min[Y])/Actgrid->Ny;
  Actgrid->Voxsize[Z] = (Actgrid->Max[Z]-Actgrid->Min[Z])/Actgrid->Nz;

  Prim=Actgrid->Primitive;
  while(Prim!=NULL)
  {
    InGrid(Actgrid,Prim);
    Prim=Prim->Prossima_prim;
  }
}


boolean CheckVoxel(VoxData *list,Raggio Ray,DBL *raybounds[2][3],unsigned long counter,DBL mindist,DBL maxdist)
{
Tipoprimitiva obj;
int hit,Trov;
DBL lx, hx, ly, hy, lz, hz;

  lx = *raybounds[0][X];
  hx = *raybounds[1][X];
  ly = *raybounds[0][Y];
  hy = *raybounds[1][Y];
  lz = *raybounds[0][Z];
  hz = *raybounds[1][Z];

  hit = FALSE;


  do
  {
     obj = list->Data;
    /*
     * If object's counter is greater than or equal to the
     * number associated with the current grid,
     * don't bother checking again.  In addition, if the
     * bounding box of the ray's extent in the voxel does
     * not intersect the bounding box of the object, don't bother.
     */
    if (obj->counter < counter &&
        obj->Bounding.Min[X] <= hx  &&
        obj->Bounding.Max[X] >= lx &&
        obj->Bounding.Min[Y] <= hy  &&
        obj->Bounding.Max[Y] >= ly &&
        obj->Bounding.Min[Z] <= hz  &&
        obj->Bounding.Max[Z] >= lz)
    {
      obj->counter = counter;

      Trov=obj->Intersezioni(Ray,obj,Hits,mindist,Hits[0].Parametro,FALSE);

      if (Trov>0)
        hit=TRUE;
    }
    list=list->Next;
  } while ( list != NULL );

  return (boolean)(hit);
}

void Ricerca_intersezione_Grid(Raggio Ray)
{
  VoxData *list;
  Tipoprimitiva obj;
  int hit;
  DBL maxdist,mindist,offset, tMaxX, tMaxY, tMaxZ;
  DBL tDeltaX, tDeltaY, tDeltaZ;
  DBL *raybounds[2][3];
  int Trov,stepX, stepY, stepZ, outX, outY, outZ, x, y, z;
  Vettore curpos, nXp, nYp, nZp, np, pDeltaX, pDeltaY, pDeltaZ;
  unsigned long counter;

  hit = FALSE;
  /*
   * Check unbounded objects.
   */

  Hits[0].Parametro=1.0e8;
  Hits[0].Int_prim=NULL;
  maxdist=FAR_AWAY;
  Trov=0;
  counter = raynumber++;


  obj = World->Unbounded;
  while (obj!=NULL)
  {
    if (obj->counter<counter)
      Trov=obj->Intersezioni(Ray,obj,Hits,1.0e-4,Hits[0].Parametro,FALSE);
    obj->counter=counter;
    obj=obj->Prossima_prim;
  }


   /*
   * If outside of the bounding box, check to see if we
   * hit it.
   */
   maxdist=Hits[0].Parametro;
   mindist=1.0e-4;
   Assvet(curpos,Ray.Start);

   if ( OutOfBounds(curpos,World->Wgrid->Min,World->Wgrid->Max) )
   {
     offset = maxdist;
     if (!BoundsIntersect(Ray, World->Wgrid->Min,World->Wgrid->Max, mindist, offset))
     /*
      * Ray never hit grid space.
      */
       return ;
                /*
                 * else
                 *      The ray enters voxel space before it hits
                 *      an unbounded object.
                 */
     curpos[X]=Ray.Start[X]+offset*Ray.Direzione[X];
     curpos[Y]=Ray.Start[Y]+offset*Ray.Direzione[Y];
     curpos[Z]=Ray.Start[Z]+offset*Ray.Direzione[Z];
   } else
       offset = mindist;


        /*
         * tMaxX is the absolute distance from the ray origin we must move
         *              to get to the next voxel in the X
         *              direction.  It is incrementally updated
         *              by DDA as we move from voxel-to-voxel.
         * tDeltaX is the relative amount along the ray we move to
         *              get to the next voxel in the X direction. Thus,
         *              when we decide to move in the X direction,
         *              we increment tMaxX by tDeltaX.
         */
   x = x2voxel(World->Wgrid,curpos[X]);
   if (x == World->Wgrid->Nx)
     x--;
   if (fabs(Ray.Direzione[X]) < EPSILON)
   {
     tMaxX = FAR_AWAY;
     raybounds[0][X] = &curpos[X];
     raybounds[1][X] = &np[X];
     tDeltaX = 0.0;
   } else
       if (Ray.Direzione[X] < 0.0)
       {
         tMaxX = offset + (voxel2x(World->Wgrid,x) - curpos[X]) / Ray.Direzione[X];
         tDeltaX = World->Wgrid->Voxsize[X] / - Ray.Direzione[X];
         stepX = outX = -1;
         raybounds[0][X] = &np[X];
         raybounds[1][X] = &curpos[X];
        }
        else
        {
          tMaxX = offset + (voxel2x(World->Wgrid,x+1) - curpos[X]) / Ray.Direzione[X];
          tDeltaX = World->Wgrid->Voxsize[X] / Ray.Direzione[X];
          stepX = 1;
          outX = World->Wgrid->Nx;
          raybounds[0][X] = &curpos[X];
          raybounds[1][X] = &np[X];
        }

   y = y2voxel(World->Wgrid,curpos[Y]);
   if (y == World->Wgrid->Ny)
     y--;

   if (fabs(Ray.Direzione[Y]) < EPSILON)
   {
     tMaxY = FAR_AWAY;
     raybounds[0][Y] = &curpos[Y];
     raybounds[1][Y] = &np[Y];
     tDeltaY = 0.;
   } else
       if (Ray.Direzione[Y] < 0.)
       {
         tMaxY = offset + (voxel2y(World->Wgrid,y) - curpos[Y]) / Ray.Direzione[Y];
         tDeltaY = World->Wgrid->Voxsize[Y] / - Ray.Direzione[Y];
         stepY = outY = -1;
         raybounds[0][Y] = &np[Y];
         raybounds[1][Y] = &curpos[Y];
        }
        else
        {
          tMaxY = offset + (voxel2y(World->Wgrid,y+1) - curpos[Y]) / Ray.Direzione[Y];
          tDeltaY = World->Wgrid->Voxsize[Y] / Ray.Direzione[Y];
          stepY = 1;
          outY = World->Wgrid->Ny;
          raybounds[0][Y] = &curpos[Y];
          raybounds[1][Y] = &np[Y];
        }

   z = z2voxel(World->Wgrid,curpos[Z]);
   if (z == World->Wgrid->Nz)
   z--;
   if (fabs(Ray.Direzione[Z]) < EPSILON)
   {
     tMaxZ = FAR_AWAY;
     raybounds[0][Z] = &curpos[Z];
     raybounds[1][Z] = &np[Z];
     tDeltaZ = 0.;
   } else
       if (Ray.Direzione[Z] < 0.)
       {
         tMaxZ = offset + (voxel2z(World->Wgrid,z) - curpos[Z]) / Ray.Direzione[Z];
         tDeltaZ = World->Wgrid->Voxsize[Z] / - Ray.Direzione[Z];
         stepZ = outZ = -1;
         raybounds[0][Z] = &np[Z];
         raybounds[1][Z] = &curpos[Z];
        }
        else
        {
          tMaxZ = offset + (voxel2z(World->Wgrid,z+1) - curpos[Z]) / Ray.Direzione[Z];
          tDeltaZ = World->Wgrid->Voxsize[Z] / Ray.Direzione[Z];
          stepZ = 1;
          outZ = World->Wgrid->Nz;
          raybounds[0][Z] = &curpos[Z];
          raybounds[1][Z] = &np[Z];
        }

   Mulvet(pDeltaX,tDeltaX,Ray.Direzione);
   Mulvet(pDeltaY,tDeltaY,Ray.Direzione);
   Mulvet(pDeltaZ,tDeltaZ,Ray.Direzione);

   Addmulvet(nXp,Ray.Start,tMaxX,Ray.Direzione);
   Addmulvet(nYp,Ray.Start,tMaxY,Ray.Direzione);
   Addmulvet(nZp,Ray.Start,tMaxZ,Ray.Direzione);


   while (TRUE)
   {
     list = World->Wgrid->Voxel[x][y][z];
     if (tMaxX < tMaxY && tMaxX < tMaxZ)
     {
       if (list!=NULL)
       {
         Assvet(np,nXp);
         if (CheckVoxel(list,Ray,raybounds,counter,offset,maxdist))
         {
           hit = TRUE;
           maxdist=Hits[0].Parametro;
         }
       }
       x += stepX;
       if (maxdist < tMaxX || x == outX)
         break;

       tMaxX += tDeltaX;
       Assvet(curpos,nXp);
       nXp[X] += pDeltaX[X];
       nXp[Y] += pDeltaX[Y];
       nXp[Z] += pDeltaX[Z];
     }
     else
       if (tMaxZ < tMaxY)
       {
         if (list!=NULL)
         {
           Assvet(np,nZp);
           if (CheckVoxel(list,Ray, raybounds,counter,offset,maxdist))
           {
             hit = TRUE;
             maxdist=Hits[0].Parametro;
           }
         }
         z += stepZ;
         if (maxdist < tMaxZ || z == outZ)
           break;
         tMaxZ += tDeltaZ;
         Assvet(curpos,nZp);
         nZp[X] += pDeltaZ[X];
         nZp[Y] += pDeltaZ[Y];
         nZp[Z] += pDeltaZ[Z];
       }
       else
       {
         if (list!=NULL)
         {
           Assvet(np, nYp);
           if (CheckVoxel(list,Ray,raybounds,counter,offset,maxdist))
           {
             hit = TRUE;
             maxdist=Hits[0].Parametro;
           }
         }
         y += stepY;
         if (maxdist < tMaxY || y == outY)
           break;
         tMaxY += tDeltaY;
         Assvet(curpos,nYp);
         nYp[X] += pDeltaY[X];
         nYp[Y] += pDeltaY[Y];
         nYp[Z] += pDeltaY[Z];
       }
   } // WHILE
  return;
}
