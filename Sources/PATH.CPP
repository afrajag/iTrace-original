#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Numrrifr;
extern long int Numrrifl;
extern long int Numtrasm;
extern long int Numshad;
extern Mondo *World;
extern Punt_int Hits;
extern int Numhits;
extern int max_ric;
extern Punttree mytree;
extern int State;
Tipofonte LP;
extern Punt_strata Strat_samp;

#define TETA_DIV 4
#define FI_DIV 8
#define TOT_DIV 32

DBL select_diff_teta_fi(DBL &teta,DBL &fi,Vettore pos,Vettore n,Vettore u,Vettore v)
{
DBL rc,s[2];
Tipocolore col,Treepos;
DBL val[TOT_DIV],rfi[TOT_DIV],rteta[TOT_DIV],sum;
int i,j,indx;
Vettore a,b,dir;

    if (treepos3(Treepos,pos))
    {
      sum=0.0;
      for(i=0;i<TETA_DIV;i++)
      {
        for(j=0;j<FI_DIV;j++)
        {
          indx=i*FI_DIV+j;

          s[0]=i+nrand();
          s[0]=s[0]/TETA_DIV;

          s[1]=j+nrand();
          s[1]=s[1]/FI_DIV;

          teta=acos(sqrt(1.0-s[0]));
          rteta[indx]=teta;

          fi=2.0*PI*s[1];
          rfi[indx]=fi;

          Mulvet(a,sin(teta)*cos(fi),u);
          Mulvet(b,sin(teta)*sin(fi),v);

          Mulvet(dir,cos(teta),n);
          Addvet(dir,a,dir);
          Addvet(dir,b,dir);

          Treepos[TETA]=(dir[Y]+1.0)/2.0;

          Treepos[FI]=(atan2(dir[Z],dir[X])+PI)/(2*PI);

          val_from_tree(mytree,col,Treepos);
          val[indx]=bright(col);
          sum+=val[indx];
        }
      }
    }
    else
    {
      s[0]=Strat_samp[World->Act_samp][DIFF_TETA]+nrand();
      s[0]=s[0]/World->Nsamp;

      s[1]=Strat_samp[World->Act_samp][DIFF_FI]+nrand();
      s[1]=s[1]/World->Nsamp;

      teta= acos(sqrt(1.0-s[0]));
      fi = 2*PI*s[1];

      return cos(teta);
    }

    rc=Strat_samp[World->Act_samp][LIGHT_SELECT]+nrand();
    rc=rc*sum/World->Nsamp;

    for(i=0;i<TETA_DIV;i++)
    {
      for(j=0;j<FI_DIV;j++)
      {
        indx=i*FI_DIV+j;
        if (rc<=val[indx])
        {
          teta=rteta[indx];
          fi=rfi[indx];

          return cos(teta)*val[indx]/sum;
        }
        else
          rc-=val[indx];
      }
    }
    return 1.0;
}


void Trace_light(Raggio Ray,Tipofonte Punt_luc)
{
DBL fi,teta,d,Cos_a,rc,sc,dc,mc,prob,s[2];
Intersezione Intersez;
Vettore Normale,u,v,Ldir,Vdir,Rdir,UN;
Tipocolore Col_tree,Col_sup,Filter_for_refr;
Puntfinish Fin;
Raggio Light_ray,Temp_ray;
Shader_struct Shad;

  World->Ricerca_intersezione(Ray);

  if (Hits[0].Int_prim==NULL)
    return;

  d=Hits[0].Parametro;
  if (d<0.001)
    return;

  Punt_luc->Actmaxric=World->Actrecur-1;
  //Calcolo la normale;
  Hits[0].Int_prim->Normale(Hits[0].Posizione,Hits[0].Int_prim,Hits[0].Normale);

  //trasformo la normale

  if (Hits[0].Int_prim->Prim_trasf!=NULL)
    Trasforma_normale(Hits[0].Normale,Hits[0].Int_prim->Prim_trasf->Inv);

  if (Hits[0].Int_prim->flags&INVERTITA)
    Mulvet(Hits[0].Normale,-1.0,Hits[0].Normale);

  Hits[0].Interno=((Scaprd(Ray.Direzione,Hits[0].Normale)>0)?TRUE:FALSE);

  //Calcolo dove e' il punto in coordinate world;
  Mulvet(Hits[0].Posizione,Hits[0].Parametro,Ray.Direzione);
  Addvet(Hits[0].Posizione,Ray.Start,Hits[0].Posizione);
  Hits[0].Texture=Hits[0].Int_prim->Texture;

  Intersez=Hits[0];

  if (Intersez.Int_prim->Texture->Tipo!=NOTILE)
    Sceglitext(Intersez);
  else
    Intersez.Texture=Intersez.Int_prim->Texture;

  Assvet(UN,Intersez.Normale);
  if (Intersez.Texture->Bump!=NULL)
    Assegna_bump(Intersez,Intersez.Texture->Bump,Intersez.Normale);

  if (Scaprd(Ray.Direzione,Intersez.Normale)>0)
  {
    Mulvet(UN,-1.0,UN);
    Mulvet(Normale,-1.0,Intersez.Normale)
  }
  else
    Assvet(Normale,Intersez.Normale);

  Assegna_text(Intersez,Intersez.Texture->Pattern,Col_sup,Filter_for_refr);

  Fin=Intersez.Texture->Finish;

  Assvet(Punt_luc->Light_path[World->Actrecur-1].Pos,Intersez.Posizione);
  Mulvet(Punt_luc->Light_path[World->Actrecur-1].Inc_dir,-1.0,Ray.Direzione);
  Assvet(Punt_luc->Light_path[World->Actrecur-1].Normale,Normale);
  Punt_luc->Light_path[World->Actrecur-1].Filter_for_refr[R]=Filter_for_refr[R];
  Punt_luc->Light_path[World->Actrecur-1].Filter_for_refr[G]=Filter_for_refr[G];
  Punt_luc->Light_path[World->Actrecur-1].Filter_for_refr[B]=Filter_for_refr[B];
  Punt_luc->Light_path[World->Actrecur-1].Filter_for_refr[F]=Filter_for_refr[F];
  Punt_luc->Light_path[World->Actrecur-1].Filter_for_refr[T]=Filter_for_refr[T];
  Punt_luc->Light_path[World->Actrecur-1].Col_sup[R]=Col_sup[R];
  Punt_luc->Light_path[World->Actrecur-1].Col_sup[G]=Col_sup[G];
  Punt_luc->Light_path[World->Actrecur-1].Col_sup[B]=Col_sup[B];
  Punt_luc->Light_path[World->Actrecur-1].Col_sup[F]=Col_sup[F];
  Punt_luc->Light_path[World->Actrecur-1].Fin=Fin;

/*
  if (World->Actrecur>2)
  {
    Col_tree[R]=Punt_luc->Light_path[World->Actrecur-1].Inc_col[R]/((1.0+d)*(1.0+d));
    Col_tree[G]=Punt_luc->Light_path[World->Actrecur-1].Inc_col[G]/((1.0+d)*(1.0+d));
    Col_tree[B]=Punt_luc->Light_path[World->Actrecur-1].Inc_col[B]/((1.0+d)*(1.0+d));

    insert_in_tree(mytree,
                   Col_tree,
                   Intersez.Posizione,
                   Punt_luc->Light_path[World->Actrecur-1].Inc_dir);
  }
*/

  if ((World->Actrecur<World->Maxrecur) && (Ray.Intensita>World->Cutoff))
  {
    sc=Fin->Specbright;
    dc=Fin->Diffbright;
    rc=nrand()*(sc+dc);
    if (rc<=dc)          //raggio diffuso
    {
        prob=dc/(sc+dc);
        Light_ray.Intensita=Ray.Intensita*mbright(Col_sup,Fin->Diffuso)*0.5;
        Trova_assi(Normale, u, v);

        s[0]=Strat_samp[World->Act_samp][DIFF_TETA]+nrand();
        s[0]=s[0]/World->Nsamp;

        s[1]=Strat_samp[World->Act_samp][DIFF_FI]+nrand();
        s[1]=s[1]/World->Nsamp;

        teta= acos(sqrt(1-s[0]));
        fi = 2*PI*s[1];

        Mulvet(u,sin(teta)*cos(fi),u);
        Mulvet(v,sin(teta)*sin(fi),v);

        Mulvet(Light_ray.Direzione,cos(teta),Normale);
        Addvet(Light_ray.Direzione,u,Light_ray.Direzione);
        Addvet(Light_ray.Direzione,v,Light_ray.Direzione);
    }
    else      //raggio speculare
    {
        prob=sc/(sc+dc);
        Light_ray.Intensita=Ray.Intensita*mbright(Col_sup,Fin->Specular)*0.5;
        Create_reflection_dir(Ray.Direzione,Normale,Rdir);
        Trova_assi(Rdir, u, v);

        s[0]=Strat_samp[World->Act_samp][SPEC_TETA]+nrand();
        s[0]=s[0]/World->Nsamp;

        s[1]=Strat_samp[World->Act_samp][SPEC_FI]+nrand();
        s[1]=s[1]/World->Nsamp;

        teta= acos(pow(1-s[0],Fin->Rugosita/(1+Fin->Rugosita)));
        fi = 2*PI*s[1];

        Mulvet(u,sin(teta)*cos(fi),u);
        Mulvet(v,sin(teta)*sin(fi),v);

        Mulvet(Light_ray.Direzione,cos(teta),Rdir);
        Addvet(Light_ray.Direzione,u,Light_ray.Direzione);
        Addvet(Light_ray.Direzione,v,Light_ray.Direzione);

        if (Scaprd(UN,Temp_ray.Direzione)<EPSILON)
          Assvet(Temp_ray.Direzione,Rdir);
    }

    Numrrifl++;
    Light_ray.Tipo=AMBIENT;
    Assvet(Light_ray.Start,Intersez.Posizione);

    World->Actrecur++;
    check_max_ricorsione(World->Actrecur);

      //------------ calcolo colore riflesso -------------------------

      Assvet(Shad.Ldir,Punt_luc->Light_path[World->Actrecur-2].Inc_dir);
      Mulvet(Vdir,-1.0,Light_ray.Direzione);

      Cos_a=Scaprd(Shad.Ldir,Normale); //LO USIAMO DOPO PER DIFFUSE

      if ( (Cos_a>0) || (Col_sup[F]>0.0) )
      {
        Temp_ray.Tipo=SHADOW;
        Numshad++;
        Cos_a=fabs(Cos_a);
        Shad.Filtro[R]=Shad.Filtro[G]=Shad.Filtro[B]=1;

        Punt_luc->Light_path[World->Actrecur-1].Inc_col[R]=0.0;
        Punt_luc->Light_path[World->Actrecur-1].Inc_col[G]=0.0;
        Punt_luc->Light_path[World->Actrecur-1].Inc_col[B]=0.0;

        Assvet(Shad.Normale,Normale);
        Assvet(Shad.Vdir,Vdir);
        Shad.Col_sup[R]=Col_sup[R];
        Shad.Col_sup[G]=Col_sup[G];
        Shad.Col_sup[B]=Col_sup[B];
        Shad.Col_luc[R]=Punt_luc->Light_path[World->Actrecur-2].Inc_col[R];
        Shad.Col_luc[G]=Punt_luc->Light_path[World->Actrecur-2].Inc_col[G];
        Shad.Col_luc[B]=Punt_luc->Light_path[World->Actrecur-2].Inc_col[B];
        Shad.Cos_a=Cos_a;
        Shad.Fin=Fin;

        Fin->Shader(Punt_luc->Light_path[World->Actrecur-1].Inc_col,&Shad);
      }
/*
      Punt_luc->Light_path[World->Actrecur-1].Inc_col[R]/=prob;
      Punt_luc->Light_path[World->Actrecur-1].Inc_col[G]/=prob;
      Punt_luc->Light_path[World->Actrecur-1].Inc_col[B]/=prob;
*/
      //--------------------------------------------------

    Trace_light(Light_ray,Punt_luc);

    World->Actrecur--;
  }
}



void Shade_Path(Intersezione Intersez,Raggio Ray,Tipocolore Colore)
{
Vettore Normale,UN,Refl_dir,u,v,a,Vdir,Ldir,Rdir;
Tipofonte Punt_luc;
Raggio Temp_ray;
Tipocolore neecol,Col_sup,Col_shad,Filter_for_refr,Filtro;
DBL Intens_luce,Dist_luce,Dist,Cos_a,t,teta,fi,rc,sc,dc,ms,md,s[2],tmp;
DBL Actual_ior,Next_ior,cprob,dluc,prob;
int Actual_depth,i,j,mlp,calccolor;
Puntfinish Fin;
Shader_struct Shad,LShad;

  Colore[R]=0.0;
  Colore[G]=0.0;
  Colore[B]=0.0;

  if (Intersez.Int_prim->Texture->Tipo!=NOTILE)
    Sceglitext(Intersez);
  else
    Intersez.Texture=Intersez.Int_prim->Texture;

  Assegna_text(Intersez,Intersez.Texture->Pattern,Col_sup,Filter_for_refr);

  Fin=Intersez.Texture->Finish;

  Assvet(UN,Intersez.Normale);
  if (Intersez.Texture->Bump!=NULL)
    Assegna_bump(Intersez,Intersez.Texture->Bump,Intersez.Normale);

  if (Scaprd(Ray.Direzione,Intersez.Normale)>0)
  {
    Mulvet(Normale,-1.0,Intersez.Normale);
    Mulvet(UN,-1.0,UN);
  }
  else
    Assvet(Normale,Intersez.Normale);

  if (World->Actrecur==1)
  {
    rc=Strat_samp[World->Act_samp][LIGHT_SELECT]+nrand();
    rc=rc/World->Nsamp;

    for (i=0;i<World->Numluci;i++)
    {
      if (rc<=World->Light_list[i]->pprob)
      {
        LP=World->Light_list[i];
        break;
      }
      else
        rc-=World->Light_list[i]->pprob;
    }

    if (World->Actrecur<World->Maxrecur)
    {
      s[0]=Strat_samp[World->Act_samp][LIGHT_TETA]+nrand();
      s[0]=s[0]/World->Nsamp;

      s[1]=Strat_samp[World->Act_samp][LIGHT_FI]+nrand();
      s[1]=s[1]/World->Nsamp;

      teta = PI*s[0];
      fi = 2*PI*s[1];

      Temp_ray.Direzione[X]=sin(teta)*cos(fi);
      Temp_ray.Direzione[Y]=cos(teta);
      Temp_ray.Direzione[Z]=sin(teta)*sin(fi);

      Numrrifl++;
      Temp_ray.Tipo=AMBIENT;
      Assvet(Temp_ray.Start,LP->Posizione);
      Temp_ray.Intensita=1.0;

      World->Actrecur++;
      check_max_ricorsione(World->Actrecur);

      LP->Light_path[World->Actrecur-1].Inc_col[R]=LP->Colore[R]*LP->Intensita;
      LP->Light_path[World->Actrecur-1].Inc_col[G]=LP->Colore[G]*LP->Intensita;
      LP->Light_path[World->Actrecur-1].Inc_col[B]=LP->Colore[B]*LP->Intensita;

      Trace_light(Temp_ray,LP);

      World->Actrecur--;
    }
  }

  if ((World->Actrecur<World->Maxrecur) && (Ray.Intensita>World->Cutoff))
  {
    sc=Fin->Specbright;
    dc=Fin->Diffbright;
    rc=nrand()*(sc+dc);
    if (rc<=dc)          //raggio diffuso
    {
        prob=dc/(sc+dc);
        Temp_ray.Intensita=Ray.Intensita*mbright(Col_sup,Fin->Diffuso)*0.5;
        Trova_assi(Normale, u, v);

        if (!World->usetree)
        {
          s[0]=Strat_samp[World->Act_samp][DIFF_TETA]+nrand();
          s[0]=s[0]/World->Nsamp;

          s[1]=Strat_samp[World->Act_samp][DIFF_FI]+nrand();
          s[1]=s[1]/World->Nsamp;

          teta = acos(sqrt(1-s[0]));
          fi = 2*PI*s[1];
        }
        else
          select_diff_teta_fi(teta,fi,Intersez.Posizione,Normale,u,v);

        Mulvet(u,sin(teta)*cos(fi),u);
        Mulvet(v,sin(teta)*sin(fi),v);

        Mulvet(Temp_ray.Direzione,cos(teta),Normale);
        Addvet(Temp_ray.Direzione,u,Temp_ray.Direzione);
        Addvet(Temp_ray.Direzione,v,Temp_ray.Direzione);

        Cos_a=cos(teta);
    }
    else //raggio speculare
    {
        prob=sc/(sc+dc);
        Temp_ray.Intensita=Ray.Intensita*mbright(Col_sup,Fin->Specular)*0.5;
        Create_reflection_dir(Ray.Direzione,Normale,Rdir);
        Trova_assi(Rdir, u, v);

        s[0]=Strat_samp[World->Act_samp][SPEC_TETA]+nrand();
        s[0]=s[0]/World->Nsamp;

        s[1]=Strat_samp[World->Act_samp][SPEC_FI]+nrand();
        s[1]=s[1]/World->Nsamp;

        teta= acos(pow(1-s[0],Fin->Rugosita/(1+Fin->Rugosita)));
        fi = 2*PI*s[1];

        Mulvet(u,sin(teta)*cos(fi),u);
        Mulvet(v,sin(teta)*sin(fi),v);

        Mulvet(Temp_ray.Direzione,cos(teta),Rdir);
        Addvet(Temp_ray.Direzione,u,Temp_ray.Direzione);
        Addvet(Temp_ray.Direzione,v,Temp_ray.Direzione);

        if (Scaprd(UN,Temp_ray.Direzione)<EPSILON)
          Assvet(Temp_ray.Direzione,Rdir);

        Cos_a=Scaprd(Normale,Temp_ray.Direzione);
    }

      Numrrifl++;
      Temp_ray.Tipo=AMBIENT;
      Assvet(Temp_ray.Start,Intersez.Posizione);

      World->Actrecur++;
      check_max_ricorsione(World->Actrecur);

      Dist=Raytrace(Temp_ray,Col_shad);

      if (World->usetree)
        insert_in_tree(mytree,Col_shad,Intersez.Posizione,Temp_ray.Direzione);

      World->Actrecur--;

      //**************************************************************

      if ( (Cos_a>0) || (Col_sup[F]>0.0) )
      {
        if (Cos_a<0)
        {
          Shad.Filtro[R]=Filter_for_refr[R]*Filter_for_refr[F]+Filter_for_refr[T];
          Shad.Filtro[G]=Filter_for_refr[G]*Filter_for_refr[F]+Filter_for_refr[T];
          Shad.Filtro[B]=Filter_for_refr[B]*Filter_for_refr[F]+Filter_for_refr[T];
          Cos_a=fabs(Cos_a);
        }
        else
        {
          Shad.Filtro[R]=Shad.Filtro[G]=Shad.Filtro[B]=1.0;
        }

        Assvet(Shad.Normale,Normale);
        Assvet(Shad.Vdir,Ray.Direzione);
        Assvet(Shad.Ldir,Temp_ray.Direzione);
        Shad.Col_sup[R]=Col_sup[R];
        Shad.Col_sup[G]=Col_sup[G];
        Shad.Col_sup[B]=Col_sup[B];
        Shad.Col_luc[R]=Col_shad[R];
        Shad.Col_luc[G]=Col_shad[G];
        Shad.Col_luc[B]=Col_shad[B];
        Shad.Cos_a=Cos_a;
        Shad.Fin=Fin;

        Fin->Shader(Colore,&Shad);
      }

/*      Colore[R]/=prob;
      Colore[G]/=prob;
      Colore[B]/=prob;
      */

      //**************************************************************

  }

       // SAMPLING ESPLICITO DELLE FONTI DI LUCE

      cprob=0.0;
      for (i=0;i<World->Numluci;i++)
      {
        Punt_luc=World->Light_list[i];
        Subvet(Ldir , Punt_luc->Posizione , Intersez.Posizione)
        dluc=Scaprd(Ldir,Ldir);
        Normalizza(Ldir);
        Cos_a=Scaprd(Ldir,Normale);

        if (Cos_a>0.01)
          Punt_luc->prob=Cos_a/dluc;
        else
        if (Cos_a>=0.0)
          Punt_luc->prob=-1.0;
        else
        if (Cos_a<-0.01)
        {
          if (Col_sup[F]>0.01)
            Punt_luc->prob=(fabs(Cos_a)*Col_sup[F])/dluc;
          else
            Punt_luc->prob=-1.0;
        }
        else
        if (Cos_a<0.0)
        {
          Punt_luc->prob=-1.0;
        }

        if (Punt_luc->prob>0.0)
        {
          Punt_luc->prob=Punt_luc->prob*Punt_luc->pprob;
          cprob=cprob+Punt_luc->prob;
        }
      }

      if (cprob>0.0)
      {
        for (i=0;i<World->Numluci;i++)
        {
          Punt_luc=World->Light_list[i];
          if (Punt_luc->prob>0.0)
            Punt_luc->prob=Punt_luc->prob/cprob;
        }
      }
      else
      {
        for (i=0;i<World->Numluci;i++)
          World->Light_list[i]->prob=World->Light_list[i]->pprob;
      }

      rc=Strat_samp[World->Act_samp][LIGHT_SELECT]+nrand();
      rc=rc/World->Nsamp;

      Punt_luc=World->Light_list[0];    //per sicurezza
      for (i=0;i<World->Numluci;i++)
      {
        if (rc<=World->Light_list[i]->prob)
        {
          Punt_luc=World->Light_list[i];
          break;
        }
        else
          rc-=World->Light_list[i]->prob;
      }


      Subvet(Temp_ray.Direzione , Punt_luc->Posizione , Intersez.Posizione)

      switch(Punt_luc->Tipo)
      {
        case OMNI   :
        case SPOT   :
          Dist_luce=Lungvet(Temp_ray.Direzione);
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
        break;
        default     : break;
      }

      if (Dist_luce>0.001)
      {
        Mulvet(Temp_ray.Direzione,1/Dist_luce,Temp_ray.Direzione);

        Cos_a=Scaprd(Temp_ray.Direzione,Normale); //LO USIAMO DOPO PER DIFFUSE
        if ( (Cos_a>0) || (Col_sup[F]>0.0) )
        {
          if (Punt_luc->Tipo==SPOT)
            Intens_luce=Spot_intens(Punt_luc,Temp_ray.Direzione);
          else
            Intens_luce=Punt_luc->Intensita;

          if (Intens_luce>0.0)
          {
            if (Cos_a<0)
            {
              Filtro[R]=Filter_for_refr[R]*Filter_for_refr[F]+Filter_for_refr[T];
              Filtro[G]=Filter_for_refr[G]*Filter_for_refr[F]+Filter_for_refr[T];
              Filtro[B]=Filter_for_refr[B]*Filter_for_refr[F]+Filter_for_refr[T];
              Filtro[F]=Col_sup[F];
              Cos_a=fabs(Cos_a);
            }
            else
            {
              Filtro[R]=Filtro[G]=Filtro[B]=Filtro[F]=1.0;
            }

            Temp_ray.Tipo=SHADOW;
            Numshad++;
            Assvet(Temp_ray.Start,Intersez.Posizione);


            if (!(Intersez.Int_prim->flags&NO_SHADOW))
              World->Check_shadow(Filtro,Punt_luc->Cache_object[World->Actrecur-1],Temp_ray,Dist_luce);


            if (Filtro[F]>0.0)
            {
              Intens_luce=Intens_luce*pow((1+Dist_luce),-Punt_luc->Attenuazione)/Punt_luc->prob;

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
      }

    // SAMPLING ESPLICITO DEL LIGHT PATH
    j=0;
    neecol[R]=0.0;
    neecol[G]=0.0;
    neecol[B]=0.0;
    mlp=LP->Actmaxric/World->Actrecur;  //limita il numero di punti
    for (i=1;i<=mlp;i++)
    {
        Subvet(Temp_ray.Direzione , LP->Light_path[i].Pos , Intersez.Posizione);

        Dist_luce=Lungvet(Temp_ray.Direzione);

        if (Dist_luce<0.001)      //troppo vicino
          continue;

        Mulvet(Temp_ray.Direzione,1/Dist_luce,Temp_ray.Direzione);

        Cos_a=Scaprd(Temp_ray.Direzione,Normale); //LO USIAMO DOPO PER DIFFUSE

        if ( (Cos_a>0) || (Col_sup[F]>0.0) )
        {
          if (Cos_a<0)   //punto del LP sul lato opposto dell'osservatore
          {
            Filtro[R]=Filter_for_refr[R]*Filter_for_refr[F]+Filter_for_refr[T];
            Filtro[G]=Filter_for_refr[G]*Filter_for_refr[F]+Filter_for_refr[T];
            Filtro[B]=Filter_for_refr[B]*Filter_for_refr[F]+Filter_for_refr[T];
            Filtro[F]=Col_sup[F];
            Cos_a=fabs(Cos_a);
          }
          else   //punto del LP sullo stesso lato dell'osservatore
          {
            Filtro[R]=Filtro[G]=Filtro[B]=Filtro[F]=1.0;
          }

          Temp_ray.Tipo=SHADOW;
          Numshad++;
          Assvet(Temp_ray.Start,Intersez.Posizione);


          if (!(Intersez.Int_prim->flags&NO_SHADOW))
            World->Check_shadow(Filtro,LP->Light_path[i].Cache_object[World->Actrecur-1],Temp_ray,Dist_luce-EPSILON);


          if (Filtro[F]>0.0)
          {
            j++;
            Intens_luce=pow((1+Dist_luce),-LP->Attenuazione);

            Assvet(Shad.Normale,Normale);
            Assvet(Shad.Vdir,Ray.Direzione);
            Assvet(Shad.Ldir,Temp_ray.Direzione);
            Shad.Col_sup[R]=Col_sup[R];
            Shad.Col_sup[G]=Col_sup[G];
            Shad.Col_sup[B]=Col_sup[B];
            Shad.Filtro[R]=Filtro[R]*Intens_luce;
            Shad.Filtro[G]=Filtro[G]*Intens_luce;
            Shad.Filtro[B]=Filtro[B]*Intens_luce;
            Shad.Cos_a=Cos_a;
            Shad.Fin=Fin;

            //--- calcolo colore proveniente dal punto del light path ------------

            Shad.Col_luc[R]=0.0;
            Shad.Col_luc[G]=0.0;
            Shad.Col_luc[B]=0.0;

            if (Scaprd(Temp_ray.Direzione,LP->Light_path[i].Normale)>0)
              Mulvet(Normale,-1.0,LP->Light_path[i].Normale)
            else
              Assvet(Normale,LP->Light_path[i].Normale);

            Assvet(Ldir,LP->Light_path[i].Inc_dir);
            Assvet(Vdir,Temp_ray.Direzione);

            Cos_a=Scaprd(Ldir,Normale); //LO USIAMO DOPO PER DIFFUSE

            if ( (Cos_a>0) || (LP->Light_path[i].Col_sup[F]>0.0) )
            {
              if (Cos_a<0)
              {
                LShad.Filtro[R]=LP->Light_path[i].Filter_for_refr[R]*LP->Light_path[i].Filter_for_refr[F]+LP->Light_path[i].Filter_for_refr[T];
                LShad.Filtro[G]=LP->Light_path[i].Filter_for_refr[G]*LP->Light_path[i].Filter_for_refr[F]+LP->Light_path[i].Filter_for_refr[T];
                LShad.Filtro[B]=LP->Light_path[i].Filter_for_refr[B]*LP->Light_path[i].Filter_for_refr[F]+LP->Light_path[i].Filter_for_refr[T];
                Cos_a=fabs(Cos_a);
              }
              else
              {
                LShad.Filtro[R]=LShad.Filtro[G]=LShad.Filtro[B]=1.0;
              }
              Temp_ray.Tipo=SHADOW;
              Numshad++;

              Assvet(LShad.Normale,Normale);
              Assvet(LShad.Vdir,Vdir);
              Assvet(LShad.Ldir,Ldir);
              LShad.Col_sup[R]=LP->Light_path[i].Col_sup[R];
              LShad.Col_sup[G]=LP->Light_path[i].Col_sup[G];
              LShad.Col_sup[B]=LP->Light_path[i].Col_sup[B];
              LShad.Col_luc[R]=LP->Light_path[i].Inc_col[R];
              LShad.Col_luc[G]=LP->Light_path[i].Inc_col[G];
              LShad.Col_luc[B]=LP->Light_path[i].Inc_col[B];
              LShad.Cos_a=Cos_a;
              LShad.Fin=LP->Light_path[i].Fin;

              LP->Light_path[i].Fin->Shader(Shad.Col_luc,&LShad);
            }

            //---------------------------------------------------------

            Fin->Shader(neecol,&Shad);
          }
        }
    }
    if (j>0)
    {
      Colore[R]+=(neecol[R]);
      Colore[G]+=(neecol[G]);
      Colore[B]+=(neecol[B]);
    }
}
