#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "grid.h"
#include "bounds.h"

extern unsigned long int raynumber;
extern long int Numrrifr;
extern long int Numrrifl;
extern long int Numtrasm;
extern long int Numshad;
extern long int Numbshad;
extern long int Num_shadow_cache;
extern Mondo *World;
extern Punt_int Hits;
extern int Numhits;


DBL Spot_intens(Tipofonte Luc,Vettore Luc_ray)
{
DBL Ang,Min,Max;

  Ang=-Scaprd(Luc->Spot_dir,Luc_ray);
  Min=cos(Luc->Apertura);
  Max=cos(Luc->Falloff);
  if (Ang<Max) return(-0.1);         // esterno

  if ((Ang<Min) && (Ang>Max))                       // falloff
  {
    Ang=(Ang-Max)/(Min-Max);
    Ang=pow(Ang,Luc->Vel_falloff);
    return(Ang*Luc->Intensita);
  }

  if (Ang>Min) return (Luc->Intensita);                // Interno
  return 0;
}

void Assegna_text(Intersezione Intersez,Puntpattern Scanpattern,Tipocolore Col_sup,Tipocolore Filtro)
{
Vettore Pos;
Tipocolore Local_col,c1,c2,f1,f2;
DBL ind,val1,val2,dir,tra;
int tipo,primo;
Puntmap prev,cur;

  //Scanpattern=Intersez.Texture->Pattern;

  primo=TRUE;
  tra=2.0;

  while ( (Scanpattern!=NULL) && (tra>1.0e-4) ) //ciclo sugli strati
  {                                                    //fino a che ho F o T.
    tipo=Scanpattern->patt.Patt3d;

    if (tipo&PATT_MAPPED)
    {
      tipo=tipo-PATT_MAPPED;

      if (Scanpattern->Warps!=NULL)
        Warp_punto(Pos,Scanpattern->Warps,Intersez.Posizione);
      else
        Assvet(Pos,Intersez.Posizione);

      switch (tipo)
      {
        case BI_PATT :        //CHECHER,HEXAGON,BRICK ........
          ind=Scanpattern->Patt_fun(Pos,&(Scanpattern->patt));
        break;

        case COLOR_MAPPED :      //WOOD,MARBLE,AGATE .......
          ind=Scanpattern->Patt_fun(Pos,&(Scanpattern->patt));
          Correct_patt_val(ind,&(Scanpattern->patt));
        break;

        default : break;
      }

      Search_in_map(ind,Scanpattern->Colormap,Scanpattern->numcmap,prev,cur);

      if (prev==cur)
      {
        Assegna_text(Intersez,prev->vals.patt,c1,f1);
      }
      else
      {
        Assegna_text(Intersez,prev->vals.patt,c1,f1);
        Assegna_text(Intersez,cur->vals.patt,c2,f2);
        val2=(ind-prev->ind)/(cur->ind-prev->ind);
        val1=1.0-val2;
        c1[R]=c1[R]*val1+c2[R]*val2;
        c1[G]=c1[G]*val1+c2[G]*val2;
        c1[B]=c1[B]*val1+c2[B]*val2;

        f1[R]=f1[R]*val1+f2[R]*val2;
        f1[G]=f1[G]*val1+f2[G]*val2;
        f1[B]=f1[B]*val1+f2[B]*val2;
        f1[F]=f1[F]*val1+f2[F]*val2;
        f1[T]=f1[T]*val1+f2[T]*val2;
      }

      if (primo)
      {
        primo=FALSE;
        Col_sup[R]=c1[R];
        Col_sup[G]=c1[G];
        Col_sup[B]=c1[B];

        Filtro[R]=f1[R];
        Filtro[G]=f1[G];
        Filtro[B]=f1[B];
        Filtro[F]=f1[F];
        Filtro[T]=f1[T];
      }
      else
      {
        Col_sup[R]=Col_sup[R]+c1[R]*(Filtro[R]*Filtro[F]+Filtro[T]);
        Col_sup[G]=Col_sup[G]+c1[G]*(Filtro[G]*Filtro[F]+Filtro[T]);
        Col_sup[B]=Col_sup[B]+c1[B]*(Filtro[B]*Filtro[F]+Filtro[T]);

        Filtro[R]=Filtro[R]*f1[R];
        Filtro[G]=Filtro[G]*f1[G];
        Filtro[B]=Filtro[B]*f1[B];
        Filtro[F]=Filtro[F]*f1[F];
        Filtro[T]=Filtro[T]*f1[T];
      }

      tra=bright(Filtro)*Filtro[F]+Filtro[T];  //
    }
    else
    {
      if (Scanpattern->patt.Patt3d != NOPATT)
      {
        if (Scanpattern->Warps!=NULL)
          Warp_punto(Pos,Scanpattern->Warps,Intersez.Posizione);
        else
          Assvet(Pos,Intersez.Posizione);

        switch (Scanpattern->patt.Patt3d)
        {
          case BI_PATT :        //CHECHER,HEXAGON,BRICK ........
            ind=Scanpattern->Patt_fun(Pos,&(Scanpattern->patt));
            if (ind==0)
            {
              Local_col[R]=Scanpattern->Colore1[R];
              Local_col[G]=Scanpattern->Colore1[G];
              Local_col[B]=Scanpattern->Colore1[B];
              Local_col[F]=Scanpattern->Colore1[F];
              Local_col[T]=Scanpattern->Colore1[T];
            }
            else
              if (ind==1)
              {
                Local_col[R]=Scanpattern->Colore2[R];
                Local_col[G]=Scanpattern->Colore2[G];
                Local_col[B]=Scanpattern->Colore2[B];
                Local_col[F]=Scanpattern->Colore2[F];
                Local_col[T]=Scanpattern->Colore2[T];
              }
              else
              {
                Local_col[R]=Scanpattern->Colore3[R];
                Local_col[G]=Scanpattern->Colore3[G];
                Local_col[B]=Scanpattern->Colore3[B];
                Local_col[F]=Scanpattern->Colore3[F];
                Local_col[T]=Scanpattern->Colore3[T];
              }
          break;

          case COLOR_MAPPED :      //WOOD,MARBLE,AGATE .......
            ind=Scanpattern->Patt_fun(Pos,&(Scanpattern->patt));
            Correct_patt_val(ind,&(Scanpattern->patt));
            if (Scanpattern->Colormap!=NULL)
              Computecolor(Local_col,Scanpattern->Colormap,Scanpattern->numcmap,ind);
          break;

          case IMAGE_MAP :
            switch (Scanpattern->Imagemap->Proiezione)
            {
              case PLANARE    : Image_map_planare_text(Pos,*(Scanpattern->Imagemap),Local_col,FALSE); break;
              case SFERICA    : Image_map_sferica_text(Pos,*(Scanpattern->Imagemap),Local_col,FALSE); break;
              case CILINDRICA : Image_map_cilindrica_text(Pos,*(Scanpattern->Imagemap),Local_col,FALSE); break;
              default         : break;
            }
          break;

          default : break;
        }
      }
      else
      {
        Local_col[R]=Scanpattern->Color[R];
        Local_col[G]=Scanpattern->Color[G];
        Local_col[B]=Scanpattern->Color[B];
        Local_col[F]=Scanpattern->Color[F];
        Local_col[T]=Scanpattern->Color[T];
      }

      dir = 1.0-min(1.0,Local_col[F]+Local_col[T]);
      if (primo)
      {
        primo=FALSE;
        Col_sup[R]=Local_col[R]*dir;
        Col_sup[G]=Local_col[G]*dir;
        Col_sup[B]=Local_col[B]*dir;

        Filtro[R]=Local_col[R];
        Filtro[G]=Local_col[G];
        Filtro[B]=Local_col[B];
        Filtro[F]=Local_col[F];
        Filtro[T]=Local_col[T];
      }
      else
      {
        Col_sup[R]=Col_sup[R]+Local_col[R]*dir*(Filtro[R]*Filtro[F]+Filtro[T]);
        Col_sup[G]=Col_sup[G]+Local_col[G]*dir*(Filtro[G]*Filtro[F]+Filtro[T]);
        Col_sup[B]=Col_sup[B]+Local_col[B]*dir*(Filtro[B]*Filtro[F]+Filtro[T]);

        Filtro[R]=Filtro[R]*Local_col[R];
        Filtro[G]=Filtro[G]*Local_col[G];
        Filtro[B]=Filtro[B]*Local_col[B];
        Filtro[F]=Filtro[F]*Local_col[F];
        Filtro[T]=Filtro[T]*Local_col[T];
      }

      tra=bright(Filtro)*Filtro[F]+Filtro[T];  //
    }
    Scanpattern=Scanpattern->Next_pattern;
  }

  if (tra>1.0e-4)
    Col_sup[F]=tra;
  else
    Col_sup[F]=0.0;
}


void Assegna_bump(Intersezione &Intersez,Puntbump Scanbump,Vettore Normale)
{
Vettore Pos,n1,n2;
DBL ind,val1,val2;
Puntmap prev,cur;

  while (Scanbump!=NULL)
  {
    if (Scanbump->Bump3d&NORMAL_MAPPED)
    {
      if (Scanbump->Warps!=NULL)
        Warp_punto(Pos,Scanbump->Warps,Intersez.Posizione);
      else
        Assvet(Pos,Intersez.Posizione);

      switch (Scanbump->patt.Patt3d)
      {
        case BI_PATT :        //CHECHER,HEXAGON,BRICK ........
          ind=Scanbump->Patt_fun(Pos,&(Scanbump->patt));
        break;

        case COLOR_MAPPED :      //WOOD,MARBLE,AGATE .......
          ind=Scanbump->Patt_fun(Pos,&(Scanbump->patt));
          Correct_patt_val(ind,&(Scanbump->patt));
        break;

        default : break;
      }

      Search_in_map(ind,Scanbump->Slopemap,Scanbump->numsmap,prev,cur);

      if (prev==cur)
      {
        Assegna_bump(Intersez,prev->vals.bump,Normale);
      }
      else
      {
        Assvet(n1,Normale);
        Assvet(n2,Normale);
        Assegna_bump(Intersez,prev->vals.bump,n1);
        Assegna_bump(Intersez,cur->vals.bump,n2);
        val2=(ind-prev->ind)/(cur->ind-prev->ind);
        val1=1.0-val2;
        Normale[X]=n1[X]*val1+n2[X]*val2;
        Normale[Y]=n1[Y]*val1+n2[Y]*val2;
        Normale[Z]=n1[Z]*val1+n2[Z]*val2;
      }
    }
    else
    {
      if (Scanbump->Warps!=NULL)
        Warp_punto(Pos,Scanbump->Warps,Intersez.Posizione);
      else
        Assvet(Pos,Intersez.Posizione);

      switch (Scanbump->Bump3d)
      {
        case NORMAL_BUMP :   //RIPPLES,BUMPS,DENTS ......
          ind=Scanbump->Bump_fun(Pos,*Scanbump,Normale);
        break;
        case SLOPE_MAPPED :  //WOOD,MARBLE,AGATE .......
          ind=Scanbump->Bump_fun(Pos,*Scanbump,Normale);
        break;

        case BUMP_MAP :
          Image_map_bump(Pos,*(Scanbump->Bumpmap),Normale);
        break;
      }
    }
    Scanbump=Scanbump->Next_bump;
  }
}


void Sceglitext(Intersezione &Intersez)
{
Vettore Pos;
DBL ind;
int i;
Tipocolore dummy;

  if (Intersez.Texture->Tilepattern->Warps!=NULL)
    Warp_punto(Pos,Intersez.Texture->Tilepattern->Warps,Intersez.Posizione);
  else
    Assvet(Pos,Intersez.Posizione);

  switch(Intersez.Texture->Tipo)
  {
    case MATERIAL_MAP :
      switch(Intersez.Texture->Tilepattern->patt.Patt3d)
      {
        case BI_PATT :   //CHECHER,HEXAGON,BRICK ........
          ind=Intersez.Texture->Tilepattern->Patt_fun(Pos,&(Intersez.Texture->Tilepattern->patt));
          if (ind<0.5) i=0;
          else if (ind<1.5) i=1;
          else i=2;
        break;

        case IMAGE_MAP :
          switch (Intersez.Texture->Tilepattern->Imagemap->Proiezione)
          {
            case PLANARE    : i=Image_map_planare_text(Pos,*(Intersez.Texture->Tilepattern->Imagemap),dummy,TRUE); break;
            case SFERICA    : i=Image_map_sferica_text(Pos,*(Intersez.Texture->Tilepattern->Imagemap),dummy,TRUE); break;
            case CILINDRICA : i=Image_map_cilindrica_text(Pos,*(Intersez.Texture->Tilepattern->Imagemap),dummy,TRUE); break;
            default         : i=0; break;
          }
        break;
      }
      Intersez.Texture=Intersez.Texture->Tiles[i];
    break;
    default : break;
  }

  if (Intersez.Texture->Tipo!=NOTILE)
    Sceglitext(Intersez);
}


void Check_shadow_BF(Tipocolore Filtro,Tipoprimitiva &Cache_prim,Raggio Temp_ray,DBL Dist_luce)
{
Vettore savepos;
Tipocolore Dummy_col,Shade_col;
Tipoprimitiva Punt_prim;
int Int_trov,i;
DBL Cos_a;

    Int_trov=0;

    if (Cache_prim!=NULL)        // shadow cache
    {
      Numhits=0;

      if (Cache_prim->flags&OPACA)
      {
        Int_trov=Cache_prim->Intersezioni(Temp_ray,Cache_prim,Hits,1.0e-4,Dist_luce,FALSE);

        if (Int_trov>0)
        {
          if (!(Hits[0].Int_prim->flags&NO_BLOCKING))
          {
            Num_shadow_cache++;
            Filtro[F]=0;
            return;
          }
        }
      }
      else
      {
        Int_trov=Cache_prim->Intersezioni(Temp_ray,Cache_prim,Hits,1.0e-4,Dist_luce,TRUE);

        if (Int_trov>0)
        {
          for(i=0; i<Int_trov;i++)
          {
            if (!(Hits[i].Int_prim->flags&NO_BLOCKING))
            {
              Assvet(savepos,Hits[i].Posizione);
              Addmulvet(Hits[i].Posizione,Temp_ray.Start,Hits[i].Parametro,Temp_ray.Direzione);

              if (Hits[i].Int_prim->Texture->Tipo!=NOTILE)
                Sceglitext(Hits[i]);
              else Hits[i].Texture=Hits[i].Int_prim->Texture;

              Assegna_text(Hits[i],Hits[i].Texture->Pattern,Dummy_col,Shade_col);

              if (Dummy_col[F]>0)
              {
                Assvet(Hits[i].Posizione,savepos);
                Hits[i].Int_prim->Normale(Hits[i].Posizione,Hits[i].Int_prim,Hits[i].Normale);

                if (Hits[i].Int_prim->Prim_trasf!=NULL)
                  Trasforma_normale(Hits[i].Normale,Hits[i].Int_prim->Prim_trasf->Inv);

                if (Hits[i].Int_prim->flags&INVERTITA) Mulvet(Hits[i].Normale,-1.0,Hits[i].Normale);

                if (Hits[i].Texture->Bump!=NULL)
                  Assegna_bump(Hits[i],Hits[i].Texture->Bump,Hits[i].Normale);

                Cos_a=fabs(Scaprd(Temp_ray.Direzione,Hits[i].Normale));

                if (Hits[i].Texture->Finish->Caustint>0.0)
                {
                  Cos_a=Cos_a+Hits[i].Texture->Finish->Caustint*pow(Cos_a,Hits[i].Texture->Finish->Caustpow);
                }

                Filtro[R]=Filtro[R]*Cos_a*(Shade_col[R]*Shade_col[F]+Shade_col[T]);
                Filtro[G]=Filtro[G]*Cos_a*(Shade_col[G]*Shade_col[F]+Shade_col[T]);
                Filtro[B]=Filtro[B]*Cos_a*(Shade_col[B]*Shade_col[F]+Shade_col[T]);
                Filtro[F]=bright(Filtro);

              }
              else
              {
                Num_shadow_cache++;
                Filtro[F]=0;
                return;
              }
            } // if ! .... no_Blocking
          } // for (i=0 .......
        } // intersezione non trovata
      } //
    } // fine shadow cache


    Punt_prim=World->Primitive;
    while (Punt_prim!=NULL)
    {
      if (Punt_prim!=Cache_prim)
      {
        Numhits=0;

        if (Punt_prim->flags&OPACA)
        {
          Int_trov=Punt_prim->Intersezioni(Temp_ray,Punt_prim,Hits,1.0e-4,Dist_luce,FALSE);

          if (Int_trov>0)
          {
            if (!(Hits[0].Int_prim->flags&NO_BLOCKING))
            {
              Numbshad++;
              Filtro[F]=0;
              Cache_prim=Punt_prim;
              return;
            }
          }
        }
        else
        {
          Int_trov=Punt_prim->Intersezioni(Temp_ray,Punt_prim,Hits,1.0e-4,Dist_luce,TRUE);

          if (Int_trov>0)
          {
            for(i=0; i<Int_trov;i++)
            {
              if (!(Hits[i].Int_prim->flags&NO_BLOCKING))
              {
                Assvet(savepos,Hits[i].Posizione);
                Addmulvet(Hits[i].Posizione,Temp_ray.Start,Hits[i].Parametro,Temp_ray.Direzione);

                if (Hits[i].Int_prim->Texture->Tipo!=NOTILE)
                  Sceglitext(Hits[i]);
                else Hits[i].Texture=Hits[i].Int_prim->Texture;

                Assegna_text(Hits[i],Hits[i].Texture->Pattern,Dummy_col,Shade_col);

                if (Dummy_col[F]>0)
                {
                  Assvet(Hits[i].Posizione,savepos);
                  Hits[i].Int_prim->Normale(Hits[i].Posizione,Hits[i].Int_prim,Hits[i].Normale);

                  if (Hits[i].Int_prim->Prim_trasf!=NULL)
                    Trasforma_normale(Hits[i].Normale,Hits[i].Int_prim->Prim_trasf->Inv);

                  if (Hits[i].Int_prim->flags&INVERTITA) Mulvet(Hits[i].Normale,-1.0,Hits[i].Normale);

                  if (Hits[i].Texture->Bump!=NULL)
                    Assegna_bump(Hits[i],Hits[i].Texture->Bump,Hits[i].Normale);

                  Cos_a=fabs(Scaprd(Temp_ray.Direzione,Hits[i].Normale));

                  if (Hits[i].Texture->Finish->Caustint>0.0)
                  {
                    Cos_a=Cos_a+Hits[i].Texture->Finish->Caustint*pow(Cos_a,Hits[i].Texture->Finish->Caustpow);
                  }

                  Filtro[R]=Filtro[R]*Cos_a*(Shade_col[R]*Shade_col[F]+Shade_col[T]);
                  Filtro[G]=Filtro[G]*Cos_a*(Shade_col[G]*Shade_col[F]+Shade_col[T]);
                  Filtro[B]=Filtro[B]*Cos_a*(Shade_col[B]*Shade_col[F]+Shade_col[T]);
                  Filtro[F]=bright(Filtro);
                }
                else
                {
                  Numbshad++;
                  Filtro[F]=0;
                  Cache_prim=Punt_prim;
                  return;
                }
                if (Filtro[F]==0)
                {
                  Numbshad++;
                  return;
                }
              } // if ! .... no_Blocking
            } // for (i=0 .......
          } // intersezione non trovata
        }
      } // fine shadow cache
      Punt_prim=Punt_prim->Prossima_prim;
    } // finite le primitive
}


boolean CheckVoxel_for_Shadow(VoxData *list,Tipoprimitiva &Cache_prim,Raggio Temp_ray,DBL *raybounds[2][3],Tipocolore Filtro,unsigned long counter,DBL mindist,DBL maxdist)
{
Tipocolore Dummy_col,Shade_col;
int Int_trov,i;
Tipoprimitiva obj;
DBL lx, hx, ly, hy, lz, hz,Cos_a;
Vettore savepos;


  lx = *raybounds[0][X];
  hx = *raybounds[1][X];
  ly = *raybounds[0][Y];
  hy = *raybounds[1][Y];
  lz = *raybounds[0][Z];
  hz = *raybounds[1][Z];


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
      Numhits=0;

      if (obj->flags&OPACA)
      {
        Int_trov=obj->Intersezioni(Temp_ray,obj,Hits,1.0e-4,maxdist,FALSE);

        if (Int_trov>0)
        {
          if (!(Hits[0].Int_prim->flags&NO_BLOCKING))
          {
            Numbshad++;
            Filtro[F]=0;
            Cache_prim=obj;
            return TRUE;
          }
        }
      }
      else
      {
        Int_trov=obj->Intersezioni(Temp_ray,obj,Hits,1.0e-4,maxdist,TRUE);

        if (Int_trov>0)
        {
          for(i=0; i<Int_trov;i++)
          {
            if (!(Hits[i].Int_prim->flags&NO_BLOCKING))
            {
              Assvet(savepos,Hits[i].Posizione);
              Addmulvet(Hits[i].Posizione,Temp_ray.Start,Hits[i].Parametro,Temp_ray.Direzione);

              if (Hits[i].Int_prim->Texture->Tipo!=NOTILE)
                Sceglitext(Hits[i]);
              else Hits[i].Texture=Hits[i].Int_prim->Texture;
              Assegna_text(Hits[i],Hits[i].Texture->Pattern,Dummy_col,Shade_col);

              if (Dummy_col[F]>0)
              {
                Assvet(Hits[i].Posizione,savepos);
                Hits[i].Int_prim->Normale(Hits[i].Posizione,Hits[i].Int_prim,Hits[i].Normale);

                if (Hits[i].Int_prim->Prim_trasf!=NULL)
                  Trasforma_normale(Hits[i].Normale,Hits[i].Int_prim->Prim_trasf->Inv);

                if (Hits[i].Int_prim->flags&INVERTITA) Mulvet(Hits[i].Normale,-1.0,Hits[i].Normale);

                if (Hits[i].Texture->Bump!=NULL)
                  Assegna_bump(Hits[i],Hits[i].Texture->Bump,Hits[i].Normale);

                Cos_a=fabs(Scaprd(Temp_ray.Direzione,Hits[i].Normale));

                if (Hits[i].Texture->Finish->Caustint>0.0)
                {
                  Cos_a=Cos_a+Hits[i].Texture->Finish->Caustint*pow(Cos_a,Hits[i].Texture->Finish->Caustpow);
                }

                Filtro[R]=Filtro[R]*Cos_a*(Shade_col[R]*Shade_col[F]+Shade_col[T]);
                Filtro[G]=Filtro[G]*Cos_a*(Shade_col[G]*Shade_col[F]+Shade_col[T]);
                Filtro[B]=Filtro[B]*Cos_a*(Shade_col[B]*Shade_col[F]+Shade_col[T]);
                Filtro[F]=bright(Filtro);
              }
              else
              {
                Numbshad++;
                Filtro[F]=0;
                Cache_prim=obj;
                return TRUE;
              }
              if (Filtro[F]==0)
              {
                Numbshad++;
                return TRUE;
              }
            } // if ! .... no_Blocking
          } // for (i=0 .......
        } // intersezione non trovata
      }
    }
    list=list->Next;
  } while (list != NULL);

  return FALSE;
}



void Check_shadow_Grid(Tipocolore Filtro,Tipoprimitiva &Cache_prim,Raggio Temp_ray,DBL Dist_luce)
{

  VoxData *list;
  DBL maxdist,mindist,offset, tMaxX, tMaxY, tMaxZ;
  DBL tDeltaX, tDeltaY, tDeltaZ;
  DBL *raybounds[2][3];
  int stepX, stepY, stepZ, outX, outY, outZ, x, y, z;
  Vettore curpos, nXp, nYp, nZp, np, pDeltaX, pDeltaY, pDeltaZ;
  unsigned long counter;


Tipocolore Dummy_col,Shade_col;
Tipoprimitiva Punt_prim;
int Int_trov,i;
DBL Cos_a;
Vettore savepos;

    counter = raynumber++;

    if (Cache_prim!=NULL)        // shadow cache
    {
      Numhits=0;
      Cache_prim->counter=counter;

      if (Cache_prim->flags&OPACA)
      {
        Int_trov=Cache_prim->Intersezioni(Temp_ray,Cache_prim,Hits,1.0e-4,Dist_luce,FALSE);

        if (Int_trov>0)
        {
          if (!(Hits[0].Int_prim->flags&NO_BLOCKING))
          {
            Num_shadow_cache++;
            Filtro[F]=0;
            return;
          }
        }
      }
      else
      {
        Int_trov=Cache_prim->Intersezioni(Temp_ray,Cache_prim,Hits,1.0e-4,Dist_luce,TRUE);

        if (Int_trov>0)
        {
          for(i=0; i<Int_trov;i++)
          {
            if (!(Hits[i].Int_prim->flags&NO_BLOCKING))
            {
              Assvet(savepos,Hits[i].Posizione);
              Addmulvet(Hits[i].Posizione,Temp_ray.Start,Hits[i].Parametro,Temp_ray.Direzione);

              if (Hits[i].Int_prim->Texture->Tipo!=NOTILE)
                Sceglitext(Hits[i]);
              else Hits[i].Texture=Hits[i].Int_prim->Texture;
              Assegna_text(Hits[i],Hits[i].Texture->Pattern,Dummy_col,Shade_col);

              if (Dummy_col[F]>0)
              {
                Assvet(Hits[i].Posizione,savepos);
                Hits[i].Int_prim->Normale(Hits[i].Posizione,Hits[i].Int_prim,Hits[i].Normale);

                if (Hits[i].Int_prim->Prim_trasf!=NULL)
                  Trasforma_normale(Hits[i].Normale,Hits[i].Int_prim->Prim_trasf->Inv);

                if (Hits[i].Int_prim->flags&INVERTITA) Mulvet(Hits[i].Normale,-1.0,Hits[i].Normale);

                if (Hits[i].Texture->Bump!=NULL)
                  Assegna_bump(Hits[i],Hits[i].Texture->Bump,Hits[i].Normale);

                Cos_a=fabs(Scaprd(Temp_ray.Direzione,Hits[i].Normale));

                if (Hits[i].Texture->Finish->Caustint>0.0)
                {
                  Cos_a=Cos_a+Hits[i].Texture->Finish->Caustint*pow(Cos_a,Hits[i].Texture->Finish->Caustpow);
                }

                Filtro[R]=Filtro[R]*Cos_a*(Shade_col[R]*Shade_col[F]+Shade_col[T]);
                Filtro[G]=Filtro[G]*Cos_a*(Shade_col[G]*Shade_col[F]+Shade_col[T]);
                Filtro[B]=Filtro[B]*Cos_a*(Shade_col[B]*Shade_col[F]+Shade_col[T]);
                Filtro[F]=bright(Filtro);
              }
              else
              {
                Num_shadow_cache++;
                Filtro[F]=0;
                return;
              }
            } // if ! .... no_Blocking
          } // for (i=0 .......
        } // intersezione non trovata
      }
    }    // fine shadow cache


    Punt_prim=World->Unbounded;
    while (Punt_prim!=NULL)
    {
      if (Punt_prim!=Cache_prim)
      {
        Numhits=0;
        if (Punt_prim->flags&OPACA)
        {
          Int_trov=Punt_prim->Intersezioni(Temp_ray,Punt_prim,Hits,1.0e-4,Dist_luce,FALSE);

          if (Int_trov>0)
          {
            if (!(Hits[0].Int_prim->flags&NO_BLOCKING))
            {
              Numbshad++;
              Filtro[F]=0;
              Cache_prim=Punt_prim;
              return;
            }
          }
        }
        else
        {
          Int_trov=Punt_prim->Intersezioni(Temp_ray,Punt_prim,Hits,1.0e-4,Dist_luce,TRUE);

          if (Int_trov>0)
          {
            for(i=0; i<Int_trov;i++)
            {
              if (!(Hits[i].Int_prim->flags&NO_BLOCKING))
              {
                Assvet(savepos,Hits[i].Posizione);
                Addmulvet(Hits[i].Posizione,Temp_ray.Start,Hits[i].Parametro,Temp_ray.Direzione);

                if (Hits[i].Int_prim->Texture->Tipo!=NOTILE)
                  Sceglitext(Hits[i]);
                else Hits[i].Texture=Hits[i].Int_prim->Texture;
                Assegna_text(Hits[i],Hits[i].Texture->Pattern,Dummy_col,Shade_col);

                if (Dummy_col[F]>0)
                {
                  Assvet(Hits[i].Posizione,savepos);
                  Hits[i].Int_prim->Normale(Hits[i].Posizione,Hits[i].Int_prim,Hits[i].Normale);

                  if (Hits[i].Int_prim->Prim_trasf!=NULL)
                    Trasforma_normale(Hits[i].Normale,Hits[i].Int_prim->Prim_trasf->Inv);

                  if (Hits[i].Int_prim->flags&INVERTITA) Mulvet(Hits[i].Normale,-1.0,Hits[i].Normale);

                  if (Hits[i].Texture->Bump!=NULL)
                    Assegna_bump(Hits[i],Hits[i].Texture->Bump,Hits[i].Normale);

                  Cos_a=fabs(Scaprd(Temp_ray.Direzione,Hits[i].Normale));

                  if (Hits[i].Texture->Finish->Caustint>0.0)
                  {
                    Cos_a=Cos_a+Hits[i].Texture->Finish->Caustint*pow(Cos_a,Hits[i].Texture->Finish->Caustpow);
                  }
                  Filtro[R]=Filtro[R]*Cos_a*(Shade_col[R]*Shade_col[F]+Shade_col[T]);
                  Filtro[G]=Filtro[G]*Cos_a*(Shade_col[G]*Shade_col[F]+Shade_col[T]);
                  Filtro[B]=Filtro[B]*Cos_a*(Shade_col[B]*Shade_col[F]+Shade_col[T]);
                  Filtro[F]=bright(Filtro);
                }
                else
                {
                  Numbshad++;
                  Filtro[F]=0;
                  Cache_prim=Punt_prim;
                  return ;
                }
                if (Filtro[F]==0)
                {
                  Numbshad++;
                  return ;
                }
              } // if ! .... no_Blocking
            } // for (i=0 .......
          } // intersezione non trovata
        }
      }
      Punt_prim=Punt_prim->Prossima_prim;
    } // finite le primitive


    /*
     * If outside of the bounding box, check to see if we
     * hit it.
     */

    mindist=1.0e-4;
    maxdist=Dist_luce;
    Assvet(curpos,Temp_ray.Start);

    if ( OutOfBounds(curpos,World->Wgrid->Min,World->Wgrid->Max) )
    {
      offset = maxdist;
      if (!BoundsIntersect(Temp_ray, World->Wgrid->Min,World->Wgrid->Max, mindist, offset))
      /*
       * Ray never hit grid space.
       */
        return ;
                /*
                 * else
                 *      The ray enters voxel space before it hits
                 *      an unbounded object.
                 */
      curpos[X]=Temp_ray.Start[X]+offset*Temp_ray.Direzione[X];
      curpos[Y]=Temp_ray.Start[Y]+offset*Temp_ray.Direzione[Y];
      curpos[Z]=Temp_ray.Start[Z]+offset*Temp_ray.Direzione[Z];
    }
    else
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
    if (fabs(Temp_ray.Direzione[X]) < EPSILON)
    {
      tMaxX = FAR_AWAY;
      raybounds[0][X] = &curpos[X];
      raybounds[1][X] = &np[X];
      tDeltaX = 0.0;
    } else
        if (Temp_ray.Direzione[X] < 0.0)
        {
          tMaxX = offset + (voxel2x(World->Wgrid,x) - curpos[X]) / Temp_ray.Direzione[X];
          tDeltaX = World->Wgrid->Voxsize[X] / - Temp_ray.Direzione[X];
          stepX = outX = -1;
          raybounds[0][X] = &np[X];
          raybounds[1][X] = &curpos[X];
        }
        else
        {
          tMaxX = offset + (voxel2x(World->Wgrid,x+1) - curpos[X]) / Temp_ray.Direzione[X];
          tDeltaX = World->Wgrid->Voxsize[X] / Temp_ray.Direzione[X];
          stepX = 1;
          outX = World->Wgrid->Nx;
          raybounds[0][X] = &curpos[X];
          raybounds[1][X] = &np[X];
        }

    y = y2voxel(World->Wgrid,curpos[Y]);
    if (y == World->Wgrid->Ny)
      y--;

    if (fabs(Temp_ray.Direzione[Y]) < EPSILON)
    {
      tMaxY = FAR_AWAY;
      raybounds[0][Y] = &curpos[Y];
      raybounds[1][Y] = &np[Y];
      tDeltaY = 0.;
    }
    else
      if (Temp_ray.Direzione[Y] < 0.)
      {
        tMaxY = offset + (voxel2y(World->Wgrid,y) - curpos[Y]) / Temp_ray.Direzione[Y];
        tDeltaY = World->Wgrid->Voxsize[Y] / - Temp_ray.Direzione[Y];
        stepY = outY = -1;
        raybounds[0][Y] = &np[Y];
        raybounds[1][Y] = &curpos[Y];
      }
      else
      {
        tMaxY = offset + (voxel2y(World->Wgrid,y+1) - curpos[Y]) / Temp_ray.Direzione[Y];
        tDeltaY = World->Wgrid->Voxsize[Y] / Temp_ray.Direzione[Y];
        stepY = 1;
        outY = World->Wgrid->Ny;
        raybounds[0][Y] = &curpos[Y];
        raybounds[1][Y] = &np[Y];
      }

    z = z2voxel(World->Wgrid,curpos[Z]);
    if (z == World->Wgrid->Nz)
      z--;
    if (fabs(Temp_ray.Direzione[Z]) < EPSILON)
    {
      tMaxZ = FAR_AWAY;
      raybounds[0][Z] = &curpos[Z];
      raybounds[1][Z] = &np[Z];
      tDeltaZ = 0.;
    }
    else
    if (Temp_ray.Direzione[Z] < 0.)
    {
      tMaxZ = offset + (voxel2z(World->Wgrid,z) - curpos[Z]) / Temp_ray.Direzione[Z];
      tDeltaZ = World->Wgrid->Voxsize[Z] / - Temp_ray.Direzione[Z];
      stepZ = outZ = -1;
      raybounds[0][Z] = &np[Z];
      raybounds[1][Z] = &curpos[Z];
    }
    else
    {
      tMaxZ = offset + (voxel2z(World->Wgrid,z+1) - curpos[Z]) / Temp_ray.Direzione[Z];
      tDeltaZ = World->Wgrid->Voxsize[Z] / Temp_ray.Direzione[Z];
      stepZ = 1;
      outZ = World->Wgrid->Nz;
      raybounds[0][Z] = &curpos[Z];
      raybounds[1][Z] = &np[Z];
    }

    Mulvet(pDeltaX,tDeltaX,Temp_ray.Direzione);
    Mulvet(pDeltaY,tDeltaY,Temp_ray.Direzione);
    Mulvet(pDeltaZ,tDeltaZ,Temp_ray.Direzione);


    Addmulvet(nXp,Temp_ray.Start,tMaxX,Temp_ray.Direzione);
    Addmulvet(nYp,Temp_ray.Start,tMaxY,Temp_ray.Direzione);
    Addmulvet(nZp,Temp_ray.Start,tMaxZ,Temp_ray.Direzione);

   while (TRUE)
   {
     list = World->Wgrid->Voxel[x][y][z];
     if (tMaxX < tMaxY && tMaxX < tMaxZ)
     {
       if (list!=NULL)
       {
         Assvet(np,nXp);
         if (CheckVoxel_for_Shadow(list,Cache_prim,Temp_ray,raybounds,Filtro,counter,offset,maxdist))
           return;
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
           if (CheckVoxel_for_Shadow(list,Cache_prim,Temp_ray,raybounds,Filtro,counter,offset,maxdist))
             return;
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
           if (CheckVoxel_for_Shadow(list,Cache_prim,Temp_ray,raybounds,Filtro,counter,offset,maxdist))
             return;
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

void Shade_Ray(Intersezione Intersez,Raggio Ray,Tipocolore Colore)
{
Vettore Normale,u,v,a;
Tipofonte Punt_luc;
Puntfinish Fin;
Raggio Temp_ray;
Tipocolore Col_rif,Intamb,Filtro,Col_sup,Filter_for_refr;
DBL Intens_luce,Dist_luce,Cos_a,Intrifl,Intrifr,s[2],tmp;
Shader_struct Shad;

  if (Intersez.Int_prim->Texture->Tipo!=NOTILE)
    Sceglitext(Intersez);
  else
    Intersez.Texture=Intersez.Int_prim->Texture;

  if (Intersez.Texture->Bump!=NULL)
    Assegna_bump(Intersez,Intersez.Texture->Bump,Intersez.Normale);

  if (Scaprd(Ray.Direzione,Intersez.Normale)>0)
    Mulvet(Normale,-1,Intersez.Normale)
  else
    Assvet(Normale,Intersez.Normale);

  Assegna_text(Intersez,Intersez.Texture->Pattern,Col_sup,Filter_for_refr);

  Fin=Intersez.Texture->Finish;

  Intens_luce=Ray.Intensita*bright(Fin->Ambiente);
  if ((World->Actrecur < World->Maxrecur) && (Intens_luce>World->Cutoff))
  {
    Radambient(Intamb,&Ray,Intersez,Normale,Intens_luce);
    Colore[R]=Col_sup[R]*Intamb[R]*Fin->Ambiente[R];
    Colore[G]=Col_sup[G]*Intamb[G]*Fin->Ambiente[G];
    Colore[B]=Col_sup[B]*Intamb[B]*Fin->Ambiente[B];
  }
  else
  {
    Colore[R]=Col_sup[R]*World->Diffuse_color[R]*Fin->Ambiente[R];
    Colore[G]=Col_sup[G]*World->Diffuse_color[G]*Fin->Ambiente[G];
    Colore[B]=Col_sup[B]*World->Diffuse_color[B]*Fin->Ambiente[B];
  }

  Punt_luc=World->Luci;
  while (Punt_luc!=NULL)
  {
    Subvet(Temp_ray.Direzione , Punt_luc->Posizione , Intersez.Posizione)
    Assvet(Temp_ray.Start,Intersez.Posizione);

    switch(Punt_luc->Tipo)
    {
      case OMNI   :
      case SPOT   :
        Dist_luce=Lungvet(Temp_ray.Direzione);
        Mulvet(Temp_ray.Direzione,1/Dist_luce,Temp_ray.Direzione);
      break;
      case AREA   :
        if (World->Act_samp>0)
          multisamp(s,2,nrand());
        else
        {
          s[0]=0.5;
          s[1]=0.5;
        }
        Combvett(a , s[0], Punt_luc->assex , s[1] , Punt_luc->assey);
        Addvet(Temp_ray.Direzione,a,Temp_ray.Direzione);
        Dist_luce=Lungvet(Temp_ray.Direzione);
        Mulvet(Temp_ray.Direzione,1/Dist_luce,Temp_ray.Direzione);
      break;
      case ESTESA :
        if (World->Act_samp>0)
        {
          Assvet(a,Temp_ray.Direzione);
          Normalizza(a);
          Trova_assi(a, u, v);
          multisamp(s,2,nrand());
          s[0]=sqrt(s[0]);
          s[1]=2*PI*s[1];
          tmp=s[0];
          s[0]=Punt_luc->Raggio*tmp*cos(s[1]);
          s[1]=Punt_luc->Raggio*tmp*sin(s[1]);
          Combvett(a , s[0], u , s[1] , v);
          Addvet(Temp_ray.Direzione,a,Temp_ray.Direzione);
        }
        Dist_luce=Lungvet(Temp_ray.Direzione);
        Mulvet(Temp_ray.Direzione,1/Dist_luce,Temp_ray.Direzione);
      break;
      default     : break;
    }


    Cos_a=Scaprd(Temp_ray.Direzione,Normale); //LO USIAMO DOPO PER DIFFUSE
    if ( (Cos_a>EPSILON) || (Col_sup[F]>0.0) )
    {
      if (Punt_luc->Tipo==SPOT)
        Intens_luce=Spot_intens(Punt_luc,Temp_ray.Direzione);
      else
        Intens_luce=Punt_luc->Intensita;


      if (Intens_luce>0.0)
      {
        Filtro[R]=1; Filtro[G]=1; Filtro[B]=1; Filtro[F]=1;
        Temp_ray.Tipo=SHADOW;
        Numshad++;


        if ( !((Intersez.Int_prim->flags&NO_SHADOW) || (Punt_luc->flags&NO_CAST_SHADOW)) )
          World->Check_shadow(Filtro,Punt_luc->Cache_object[World->Actrecur-1],Temp_ray,Dist_luce);


        if (Filtro[F]>0.0)
        {
          Intens_luce=Intens_luce*pow((1+Dist_luce),-Punt_luc->Attenuazione);
          Cos_a=fabs(Cos_a);

          Assvet(Shad.Normale,Normale);
          Assvet(Shad.Vdir,Ray.Direzione);
          Assvet(Shad.Ldir,Temp_ray.Direzione);
          Shad.Col_sup[R]=Col_sup[R];
          Shad.Col_sup[G]=Col_sup[G];
          Shad.Col_sup[B]=Col_sup[B];
          Shad.Filtro[R]=Filtro[R]*Intens_luce;
          Shad.Filtro[G]=Filtro[G]*Intens_luce;
          Shad.Filtro[B]=Filtro[B]*Intens_luce;
          Shad.Col_luc[R]=Punt_luc->Colore[R];
          Shad.Col_luc[G]=Punt_luc->Colore[G];
          Shad.Col_luc[B]=Punt_luc->Colore[B];
          Shad.Cos_a=Cos_a;
          Shad.Fin=Fin;

          Fin->Shader(Colore,&Shad);
        }
      }
    }
    Punt_luc=Punt_luc->Next_luce;  //passo alla prossima
  }  // While


  if(Fin->Emittenza>0.0)
  {
    Colore[R]+=(Col_sup[R]*Fin->Emittenza);
    Colore[G]+=(Col_sup[G]*Fin->Emittenza);
    Colore[B]+=(Col_sup[B]*Fin->Emittenza);
  }


  if (World->Actrecur < World->Maxrecur )
  {
    World->Actrecur++;
    check_max_ricorsione(World->Actrecur);

    Col_rif[F]=Ray.Intensita*Col_sup[F];
    if (Col_rif[F]>World->Cutoff)
    {
      Intrifl=Do_refraction(Col_rif,Ray,Intersez,Normale);
      if (Intrifl>=0.0)
      {
        Colore[R]+=(Col_rif[R]*(Filter_for_refr[R]*Filter_for_refr[F]+Filter_for_refr[T]));
        Colore[G]+=(Col_rif[G]*(Filter_for_refr[G]*Filter_for_refr[F]+Filter_for_refr[T]));
        Colore[B]+=(Col_rif[B]*(Filter_for_refr[B]*Filter_for_refr[F]+Filter_for_refr[T]));
      }
      else
        Intrifl=-Intrifl; //TIR
    }
    else
      Intrifl=0.0;


    Col_rif[F]=bright(Intersez.Texture->Finish->Riflesso)+Intrifl;
    if (Col_rif[F]>1.0)
      Col_rif[F]=1.0;

    Col_rif[F]*=Ray.Intensita;

    if ((Col_rif[F]>World->Cutoff) && (World->Rifl_poss))
    {
      Do_reflection(Col_rif,Ray,Intersez,Normale);
      Colore[R]+=(Col_rif[R]*(Intersez.Texture->Finish->Riflesso[R]+Intrifl));
      Colore[G]+=(Col_rif[G]*(Intersez.Texture->Finish->Riflesso[G]+Intrifl));
      Colore[B]+=(Col_rif[B]*(Intersez.Texture->Finish->Riflesso[B]+Intrifl));
    }

    World->Actrecur--;
  }
}

