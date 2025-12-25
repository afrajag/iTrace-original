#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Mondo *World;
extern Osservatore *Oss;
extern Vettore2d *Jitt;
extern long int Numray;
Vettore *horizdir,*vertdir;
extern Punt_strata Strat_samp;

void InitJitter()
{
int i;

  for (i = 0; i <World->Nsamp; i++)
    multisamp(Jitt[i],2,nrand());
}

void Initialize_camera()
{
DBL magnitude,hincr,vincr;
Trasformazione Tmp,Tmp1;
int i;
Vettore iv,jv;

  if (Oss->Camera_trasf!=NULL)
  {
    Trasforma_punto(Oss->Target,Oss->Camera_trasf->Dir,Oss->Target);
    Trasforma_punto(Oss->Posizione,Oss->Camera_trasf->Dir,Oss->Posizione);
    Trasforma_vettore(Oss->Up,Oss->Camera_trasf->Dir);
  }

  switch(Oss->tipo)
  {
    case PERSPECTIVE:
      Subvet(Oss->Vista_dir,Oss->Target,Oss->Posizione);
      Oss->Target_dist=Lungvet(Oss->Vista_dir);

      Assvet(Oss->Primo_raggio,Oss->Vista_dir);

      Oss->Lung_vers=2.0*Oss->Target_dist*tan(Oss->fov/2.0)/(Oss->Larg_schermo);

      Normalizza(Oss->Vista_dir);

      Normalizza(Oss->Up);
      Vetprd(Oss->X_vers,Oss->Up,Oss->Vista_dir);
      Normalizza(Oss->X_vers);

      Vetprd(Oss->Y_vers,Oss->X_vers,Oss->Vista_dir);
      Normalizza(Oss->Y_vers);

      Mulvet(Oss->X_vers, Oss->Lung_vers * Oss->aspetto , Oss->X_vers);
      Mulvet(Oss->Y_vers, Oss->Lung_vers * Oss->Larg_schermo / Oss->Alt_schermo,Oss->Y_vers);

      if (Oss->Tilt_ang!=0.0)
      {
        Componi_rotazione_su_asse(Tmp,Oss->Vista_dir,Oss->Tilt_ang*180.0/PI);
        Trasforma_vettore(Oss->X_vers,Tmp.Inv);
        Trasforma_vettore(Oss->Y_vers,Tmp.Inv);
      }

      Oss->Primo_raggio[X] = Oss->Primo_raggio[X] - (0.5*Oss->X_vers[X]*Oss->Larg_schermo) - (0.5*Oss->Y_vers[X]*Oss->Alt_schermo);
      Oss->Primo_raggio[Y] = Oss->Primo_raggio[Y] - (0.5*Oss->X_vers[Y]*Oss->Larg_schermo) - (0.5*Oss->Y_vers[Y]*Oss->Alt_schermo);
      Oss->Primo_raggio[Z] = Oss->Primo_raggio[Z] - (0.5*Oss->X_vers[Z]*Oss->Larg_schermo) - (0.5*Oss->Y_vers[Z]*Oss->Alt_schermo);


      if (Oss->Apertura>0.0)
      {
         Oss->Blur=TRUE;
         if (Oss->Lung_foc<0.0) Oss->Lung_foc=Oss->Target_dist;
      }
      else
        if (Oss->Lung_foc>0.0)
        {
          Oss->Blur=TRUE;
          Oss->Apertura=0.1;
        }
    break;

    case ORTHOGRAFIC:

      Subvet(Oss->Vista_dir,Oss->Target,Oss->Posizione);
      Oss->Target_dist=Lungvet(Oss->Vista_dir);

      Assvet(Oss->Primo_raggio,Oss->Vista_dir);

      Oss->Lung_vers=2.0*Oss->Target_dist*tan(Oss->fov/2.0)/(Oss->Larg_schermo);

      Normalizza(Oss->Vista_dir);

      Normalizza(Oss->Up);
      Vetprd(Oss->X_vers,Oss->Up,Oss->Vista_dir);
      Normalizza(Oss->X_vers);

      Vetprd(Oss->Y_vers,Oss->X_vers,Oss->Vista_dir);
      Normalizza(Oss->Y_vers);

      Mulvet(Oss->X_vers, Oss->Lung_vers * Oss->aspetto , Oss->X_vers);
      Mulvet(Oss->Y_vers, Oss->Lung_vers * Oss->Larg_schermo / Oss->Alt_schermo,Oss->Y_vers);

      if (Oss->Tilt_ang!=0.0)
      {
        Componi_rotazione_su_asse(Tmp,Oss->Vista_dir,Oss->Tilt_ang*180.0/PI);
        Trasforma_vettore(Oss->X_vers,Tmp.Inv);
        Trasforma_vettore(Oss->Y_vers,Tmp.Inv);
      }

      Oss->Primo_raggio[X] = Oss->Posizione[X] - (0.5*Oss->X_vers[X]*Oss->Larg_schermo) + (0.5*Oss->Y_vers[X]*Oss->Alt_schermo);
      Oss->Primo_raggio[Y] = Oss->Posizione[Y] - (0.5*Oss->X_vers[Y]*Oss->Larg_schermo) + (0.5*Oss->Y_vers[Y]*Oss->Alt_schermo);
      Oss->Primo_raggio[Z] = Oss->Posizione[Z] - (0.5*Oss->X_vers[Z]*Oss->Larg_schermo) + (0.5*Oss->Y_vers[Z]*Oss->Alt_schermo);

    break;

    case PANORAMIC:
      Subvet(Oss->Vista_dir,Oss->Target,Oss->Posizione);

      Assvet(Oss->Primo_raggio,Oss->Vista_dir);

      Oss->Target_dist=Lungvet(Oss->Vista_dir);
      Normalizza(Oss->Vista_dir);

      Normalizza(Oss->Up);
      Vetprd(iv,Oss->Up,Oss->Vista_dir);
      Normalizza(iv);

      Vetprd(jv,iv,Oss->Vista_dir);
      Normalizza(jv);

      Oss->Target_dist = 1.0;
      magnitude = Oss->fov * Oss->aspetto;
      hincr = magnitude / Oss->Larg_schermo;

      Assvet(Oss->X_vers,Oss->Vista_dir);
      Componi_rotazione_su_asse(Tmp,Oss->Up,(-0.5*magnitude)*180/PI);
      Trasforma_vettore(Oss->X_vers,Tmp.Dir);

      if (Oss->Tilt_ang!=0.0)
        Componi_rotazione_su_asse(Tmp1,Oss->Vista_dir,Oss->Tilt_ang*180.0/PI);

      horizdir = (Vettore *)imalloc((Oss->Larg_schermo+1)*sizeof(Vettore),"Memoria non sufficiente per allocare i versori di schermo");
      for ( i=0; i<=Oss->Larg_schermo; i++ )
      {
        Assvet(horizdir[i],Oss->X_vers);
        Componi_rotazione_su_asse(Tmp,Oss->Up,(i*hincr)*180/PI);
        Trasforma_vettore(horizdir[i],Tmp.Dir);

        if (Oss->Tilt_ang!=0.0)
          Trasforma_vettore(horizdir[i],Tmp1.Inv);
      }


      vincr=2.0*Oss->Target_dist*tan(Oss->fov/2.0)/(Oss->Alt_schermo);
      Mulvet(Oss->Y_vers,vincr,jv);

      vertdir = (Vettore *)imalloc((Oss->Alt_schermo+1)*sizeof(Vettore),"Memoria non sufficiente per allocare i versori di schermo");
      for ( i=0; i<=Oss->Alt_schermo; i++ )
      {
        Assvet(vertdir[i],Oss->Y_vers);
        magnitude = 0.5*Oss->fov - Oss->fov * ((DBL)i/Oss->Alt_schermo);
        magnitude = tan(magnitude);
        Mulvet(vertdir[i],-magnitude,jv);

        if (Oss->Tilt_ang!=0.0)
          Trasforma_vettore(vertdir[i],Tmp1.Inv);
      }
    break;

    default :
      Messaggio(ERR,"Tipo di camera non conosciuto");
    break;
  }
}


void focus_blur_ray(Raggio &Ray,int Samples)
{
Vettore Circle_point, Aperture_inc;
DBL cosfi,senfi;
         /*
         * Find a point on a unit circle and scale by aperture size.
         * This simulates rays passing thru different parts of the aperture.
         * Treat the point as a vector and rotate it so the circle lies
         * in the plane of the screen.  Add the aperture increment to the
         * starting position of the ray.  Stretch the ray to be focaldist
         * in length.  Subtract the aperture increment from the end of the
         * long ray.  This insures that the ray heads toward a point at
         * the specified focus distance, so that point will be in focus.
         * Normalize the ray, and that's it.  Really.
         */
  multisamp(Circle_point,2,nrand());
  Circle_point[X]=sqrt(Circle_point[X]);   // raggio [0.0 : 1.0]
  Circle_point[Y]=2*PI*Circle_point[Y];    // fi  [0 : 2*PI]
  cosfi=cos(Circle_point[Y]);
  senfi=sin(Circle_point[Y]);

  Combvett(Aperture_inc,
           Oss->Apertura * Circle_point[X] * cosfi , Oss->X_vers,
           Oss->Apertura * Circle_point[X] * senfi , Oss->Y_vers);

  Addvet(Ray.Start,Aperture_inc, Ray.Start);
  Mulvet(Ray.Direzione,Oss->Lung_foc, Ray.Direzione);
  Subvet(Ray.Direzione,Ray.Direzione,Aperture_inc);
  Normalizza(Ray.Direzione);
}


int Create_ray(int x,int y,Raggio &Ray)
{
int i,j;

  if ((World->Act_samp==0) && (Oss->Renderer==PATH))
    Shuffle_strata(Strat_samp,MAX_STRAT_DIM);

  switch (Oss->tipo)
  {
    case PERSPECTIVE :
      Ray.Start[X]=Oss->Posizione[X];
      Ray.Start[Y]=Oss->Posizione[Y];
      Ray.Start[Z]=Oss->Posizione[Z];

      if (World->Nsamp>1)
      {
        Ray.Direzione[X]=Oss->Primo_raggio[X]+(x-Jitt[World->Act_samp][X])*Oss->X_vers[X]+(y-Jitt[World->Act_samp][Y])*Oss->Y_vers[X];
        Ray.Direzione[Y]=Oss->Primo_raggio[Y]+(x-Jitt[World->Act_samp][X])*Oss->X_vers[Y]+(y-Jitt[World->Act_samp][Y])*Oss->Y_vers[Y];
        Ray.Direzione[Z]=Oss->Primo_raggio[Z]+(x-Jitt[World->Act_samp][X])*Oss->X_vers[Z]+(y-Jitt[World->Act_samp][Y])*Oss->Y_vers[Z];
      }
      else
      {
        Ray.Direzione[X]=Oss->Primo_raggio[X]+(x-0.5)*Oss->X_vers[X]+(y-0.5)*Oss->Y_vers[X];
        Ray.Direzione[Y]=Oss->Primo_raggio[Y]+(x-0.5)*Oss->X_vers[Y]+(y-0.5)*Oss->Y_vers[Y];
        Ray.Direzione[Z]=Oss->Primo_raggio[Z]+(x-0.5)*Oss->X_vers[Z]+(y-0.5)*Oss->Y_vers[Z];
      }

      World->Actual_ior_depth=0;
      World->Rifl_poss=TRUE;
      World->Pila_ior[0].Prim=NULL;
      World->Pila_ior[0].IOR=World->Atmosf_IOR;
      World->Pila_ior[0].Entrante=FALSE;
      World->Rifl_poss=TRUE;

      Ray.Intensita=1.0;
      Ray.Tipo=VP;
      World->Actrecur=1;
      Numray++;

      if (Oss->Blur==TRUE)
      {
        Normalizza(Ray.Direzione);
        focus_blur_ray(Ray,World->Act_samp);
      }
      else
        Normalizza(Ray.Direzione);
    break;

    case ORTHOGRAFIC :
      Assvet(Ray.Direzione,Oss->Vista_dir);
      if (World->Nsamp>0)
      {
        Ray.Start[X]=Oss->Primo_raggio[X]+(x-Jitt[World->Act_samp][X])*Oss->X_vers[X]-(y-Jitt[World->Act_samp][Y])*Oss->Y_vers[X];
        Ray.Start[Y]=Oss->Primo_raggio[Y]+(x-Jitt[World->Act_samp][X])*Oss->X_vers[Y]-(y-Jitt[World->Act_samp][Y])*Oss->Y_vers[Y];
        Ray.Start[Z]=Oss->Primo_raggio[Z]+(x-Jitt[World->Act_samp][X])*Oss->X_vers[Z]-(y-Jitt[World->Act_samp][Y])*Oss->Y_vers[Z];
      }
      else
      {
        Ray.Start[X]=Oss->Primo_raggio[X]+(x-0.5)*Oss->X_vers[X]-(y-0.5)*Oss->Y_vers[X];
        Ray.Start[Y]=Oss->Primo_raggio[Y]+(x-0.5)*Oss->X_vers[Y]-(y-0.5)*Oss->Y_vers[Y];
        Ray.Start[Z]=Oss->Primo_raggio[Z]+(x-0.5)*Oss->X_vers[Z]-(y-0.5)*Oss->Y_vers[Z];
      }

      World->Actual_ior_depth=0;
      World->Rifl_poss=TRUE;
      World->Pila_ior[0].Prim=NULL;
      World->Pila_ior[0].IOR=World->Atmosf_IOR;
      World->Pila_ior[0].Entrante=FALSE;
      World->Rifl_poss=TRUE;

      Ray.Intensita=1.0;
      Ray.Tipo=VP;
      World->Actrecur=1;
      Numray++;
      Normalizza(Ray.Direzione);
    break;

    case PANORAMIC :
      Ray.Start[X]=Oss->Posizione[X];
      Ray.Start[Y]=Oss->Posizione[Y];
      Ray.Start[Z]=Oss->Posizione[Z];
      if (World->Nsamp>1)
      {
        Ray.Direzione[X] = horizdir[x-1][X] + (horizdir[x][X] - horizdir[x-1][X]) * Jitt[World->Act_samp][X] +
                           vertdir[y-1][X] + (vertdir[y][X] - vertdir[y-1][X]) * Jitt[World->Act_samp][Y] ;

        Ray.Direzione[Y] = horizdir[x-1][Y] + (horizdir[x][Y] - horizdir[x-1][Y]) * Jitt[World->Act_samp][X] +
                           vertdir[y-1][Y] + (vertdir[y][Y] - vertdir[y-1][Y]) * Jitt[World->Act_samp][Y] ;

        Ray.Direzione[Z] = horizdir[x-1][Z] + (horizdir[x][Z] - horizdir[x-1][Z]) * Jitt[World->Act_samp][X] +
                           vertdir[y-1][Z] + (vertdir[y][Z] - vertdir[y-1][Z]) * Jitt[World->Act_samp][Y] ;
      }
      else
      {
        Ray.Direzione[X] = horizdir[x-1][X] + (horizdir[x][X] - horizdir[x-1][X]) * 0.5 +
                           vertdir[y-1][X] + (vertdir[y][X] - vertdir[y-1][X]) * -0.5;

        Ray.Direzione[Y] = horizdir[x-1][Y] + (horizdir[x][Y] - horizdir[x-1][Y]) * -0.5 +
                           vertdir[y-1][Y] + (vertdir[y][Y] - vertdir[y-1][Y]) * -0.5;

        Ray.Direzione[Z] = horizdir[x-1][Z] + (horizdir[x][Z] - horizdir[x-1][Z]) * -0.5 +
                           vertdir[y-1][Z] + (vertdir[y][Z] - vertdir[y-1][Z]) * -0.5;
      }

      World->Actual_ior_depth=0;
      World->Rifl_poss=TRUE;
      World->Pila_ior[0].Prim=NULL;
      World->Pila_ior[0].IOR=World->Atmosf_IOR;
      World->Pila_ior[0].Entrante=FALSE;
      World->Rifl_poss=TRUE;

      Ray.Intensita=1.0;
      Ray.Tipo=VP;
      World->Actrecur=1;
      Numray++;

      Normalizza(Ray.Direzione);
    break;

  }
  return TRUE;
}


