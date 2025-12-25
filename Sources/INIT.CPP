#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Punt_int Hits;
extern int Numhits;
extern Vettore2d *Jitt;
extern long int Numsfere,Numtubi,Numconi,Numpiani,
                Numdischi,Numboxes,Numcsg,Numquad,
                Numtori,Numtri,Numlucis,Numpol,Numnurbs,
                Numsrev,Numlinext,Numhf,Numblob,
                Numlucio,Numlucie,Numlucia;

extern Mondo *World;
extern Osservatore *Oss;
extern DBL deltaT,Shutter_speed;
extern Tipocolore  ambval;           /* global ambient component */
extern DBL  ambacc;          /* ambient accuracy */
extern int  ambres;             /* ambient resolution */
extern int  ambdiv;             /* number of divisions for calculation */
extern int  ambssamp;           /* number of super-samples */
extern int  ambounce;           /* number of ambient bounces */

extern Punt_strata Strat_samp;

int inutile(Tipoprimitiva p)
{
  if ((p->Tipo==SURF_REV) ||
      (p->Tipo==LIN_EXT) ||
      (p->Tipo==BEZIER_PATCH) ||
      (p->Tipo==NURBS))
    return TRUE;
  return FALSE;
}

void Elimina_inutili(Tipoprimitiva &Prim)
{
Tipoprimitiva Scanprim,prec;

  while (inutile(Prim))
    Prim=Prim->Prossima_prim;

  prec=Prim;
  Scanprim=Prim->Prossima_prim;
  while(Scanprim!=NULL)
  {
    if (inutile(Scanprim))
    {
      prec->Prossima_prim=Scanprim->Prossima_prim;
      Scanprim=Scanprim->Prossima_prim;
    }
    else
    {
      prec=Scanprim;
      Scanprim=Scanprim->Prossima_prim;
    }
  }
}


void Inizializza_primitiva(Tipoprimitiva &Scanprim,Tipoprimitiva &agg)
{
Tipoprimitiva ulttriangolo;
Vettore Vector,Nrm,e0,e1;
Tipoprimitiva Prim;
DBL d;
int i;
NurbSurface_prim * surf;
bcomp *comp;

  Prim=Scanprim->Clip;
  while (Prim!=NULL)
  {
    Inizializza_primitiva(Prim,World->Primitive);
    Prim=Prim->Prossima_prim;
  }

  switch (Scanprim->Tipo)
  {
    case SFERA :
      Numsfere++;
      Scanprim->Def.Def_sfera->Raggio_2=pow(Scanprim->Def.Def_sfera->Raggio,2);
      Assegna_bounding_sfera(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case PIANO :
      Numpiani++;
      Normalizza(Scanprim->Def.Def_piano->Normale);
      //Scanprim->Texture->Finish->Pieno=TRUE;
      Scanprim->flags |= INFINITA;
      Assegna_bounding_piano(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case TUBO :
      Numtubi++;
      Scanprim->Def.Def_tubo->Raggio_2=pow(Scanprim->Def.Def_tubo->Raggio,2);
      Scanprim->Def.Def_tubo->Altezzadiv2=Scanprim->Def.Def_tubo->Altezza/2;
      /*if (! Scanprim->Def.Def_tubo->Chiuso)
        Scanprim->Texture->Finish->Pieno=FALSE;*/
      Assegna_bounding_tubo(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case CONO :
      Numconi++;
      Scanprim->Def.Def_cono->Altezzadiv2=Scanprim->Def.Def_cono->Altezza/2;
      Scanprim->Def.Def_cono->a=(Scanprim->Def.Def_cono->Raggio2-Scanprim->Def.Def_cono->Raggio1)/
      Scanprim->Def.Def_cono->Altezza;
      Scanprim->Def.Def_cono->b=(Scanprim->Def.Def_cono->Raggio2+Scanprim->Def.Def_cono->Raggio1)/2;
      Scanprim->Def.Def_cono->Normaley=cos(fabs(atan(Scanprim->Def.Def_cono->a)));
      /*if (! Scanprim->Def.Def_cono->Chiuso)
        Scanprim->Texture->Finish->Pieno=FALSE;*/
      Assegna_bounding_cono(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case BOX :
      Numboxes++;
      Assegna_bounding_box(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case DISCO :
      Numdischi++;
      Scanprim->Def.Def_disco->Raggio_est_2=sqr(Scanprim->Def.Def_disco->Raggio_est);
      Scanprim->Def.Def_disco->Raggio_int_2=sqr(Scanprim->Def.Def_disco->Raggio_int);
      Vetprd(Scanprim->Def.Def_disco->Normale,Scanprim->Def.Def_disco->v,Scanprim->Def.Def_disco->w);
      //Scanprim->Texture->Finish->Pieno=FALSE;
      Assegna_bounding_disco(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case QUADRICA :
      Numquad++;
      Scanprim->flags |= INFINITA;
      Assegna_bounding_quadrica(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case TORO :
      Numtori++;
      Scanprim->Def.Def_toro->R_min_2=sqr(Scanprim->Def.Def_toro->R_min);
      Scanprim->Def.Def_toro->R_mag_2=sqr(Scanprim->Def.Def_toro->R_mag);
      Assegna_bounding_toro(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case TRIANGOLO :
      Numtri++;
      //Scanprim->Texture[i].Finish->Pieno=FALSE;
      Subvet(Scanprim->Def.Def_triangolo->e[0],Scanprim->Def.Def_triangolo->p[1],Scanprim->Def.Def_triangolo->p[0]);
      Subvet(Scanprim->Def.Def_triangolo->e[1],Scanprim->Def.Def_triangolo->p[2],Scanprim->Def.Def_triangolo->p[1]);
      Subvet(Scanprim->Def.Def_triangolo->e[2],Scanprim->Def.Def_triangolo->p[0],Scanprim->Def.Def_triangolo->p[2]);
      /* Find plane normal. */

      Vetprd(Nrm,Scanprim->Def.Def_triangolo->e[0],Scanprim->Def.Def_triangolo->e[1]);
      Assvet(Scanprim->Def.Def_triangolo->Normale,Nrm);

      Normalizza(Scanprim->Def.Def_triangolo->Normale);

      if (Scanprim->flags&INVERTITA)
        Mulvet(Scanprim->Def.Def_triangolo->Normale,-1,Scanprim->Def.Def_triangolo->Normale);

      Scanprim->Def.Def_triangolo->d = Scaprd(Scanprim->Def.Def_triangolo->Normale,Scanprim->Def.Def_triangolo->p[0]);

      if (Scanprim->Def.Def_triangolo->Phong)
      {
        Normalizza(Scanprim->Def.Def_triangolo->vnorm[0]);
        Normalizza(Scanprim->Def.Def_triangolo->vnorm[1]);
        Normalizza(Scanprim->Def.Def_triangolo->vnorm[2]);

        if (Scanprim->flags&INVERTITA)
        {
          // Flip the vertex normals
          Mulvet(Scanprim->Def.Def_triangolo->vnorm[0],-1,Scanprim->Def.Def_triangolo->vnorm[0]);
          Mulvet(Scanprim->Def.Def_triangolo->vnorm[1],-1,Scanprim->Def.Def_triangolo->vnorm[1]);
          Mulvet(Scanprim->Def.Def_triangolo->vnorm[2],-1,Scanprim->Def.Def_triangolo->vnorm[2]);
        }
        else
          if (Scaprd(Scanprim->Def.Def_triangolo->vnorm[0], Scanprim->Def.Def_triangolo->Normale) < 0.)
          {
            /*
             * Reverse direction of surface normal on Phong
             * triangle if the surface normal points "away"
             * from the first vertex normal.
             * Note that this means that we trust the vertex
             * normals rather than trust that the user gave the
             * vertices in the correct order.
             */
            Mulvet(Scanprim->Def.Def_triangolo->Normale,-1,Scanprim->Def.Def_triangolo->Normale);
            Mulvet(Nrm,-1,Nrm);
            Scanprim->Def.Def_triangolo->d = -Scanprim->Def.Def_triangolo->d;
            Mulvet(Scanprim->Def.Def_triangolo->e[0],-1,Scanprim->Def.Def_triangolo->e[0]);
            Mulvet(Scanprim->Def.Def_triangolo->e[1],-1,Scanprim->Def.Def_triangolo->e[1]);
            Mulvet(Scanprim->Def.Def_triangolo->e[2],-1,Scanprim->Def.Def_triangolo->e[2]);
          }
      } //fine phong

      /*
       * Find "dominant" part of normal vector.
       */
      Vector[X] = fabs(Nrm[X]);
      Vector[Y] = fabs(Nrm[Y]);
      Vector[Z] = fabs(Nrm[Z]);

      /*
       * Scale edges by dominant part of normal.  This makes intersection
       * testing a bit faster.
       */
      if (Vector[X] >Vector[Y] && Vector[X] > Vector[Z])
      {
        Scanprim->Def.Def_triangolo->Index = X;
        d = 1. / Nrm[X];
      }
      else
        if (Vector[Y]> Vector[Z])
        {
          Scanprim->Def.Def_triangolo->Index = Y;
          d = 1. / Nrm[Y];
        }
        else
        {
          Scanprim->Def.Def_triangolo->Index = Z;
          d = 1. / Nrm[Z];
        }

      Mulvet (Scanprim->Def.Def_triangolo->e[0],d,Scanprim->Def.Def_triangolo->e[0]);
      Mulvet (Scanprim->Def.Def_triangolo->e[1],d,Scanprim->Def.Def_triangolo->e[1]);
      Mulvet (Scanprim->Def.Def_triangolo->e[2],d,Scanprim->Def.Def_triangolo->e[2]);
      Assegna_bounding_triangolo(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case POLIGONO :
      Numpol++;
      //Scanprim->Texture->Finish->Pieno=FALSE;
      Subvet(e0,Scanprim->Def.Def_poligono->p[1],Scanprim->Def.Def_poligono->p[0]);
      Subvet(e1,Scanprim->Def.Def_poligono->p[2],Scanprim->Def.Def_poligono->p[1]);

      /* Find plane normal. */

      Vetprd(Scanprim->Def.Def_poligono->Normale,e0,e1);
      Normalizza(Scanprim->Def.Def_poligono->Normale);

      if (Scanprim->flags&INVERTITA)
        Mulvet(Scanprim->Def.Def_poligono->Normale,-1,Scanprim->Def.Def_poligono->Normale);

      Scanprim->Def.Def_poligono->d = Scaprd(Scanprim->Def.Def_poligono->Normale,Scanprim->Def.Def_poligono->p[0]);

      /*
       * Find "dominant" part of normal vector.
       */
      Vector[X] = fabs(Scanprim->Def.Def_poligono->Normale[X]);
      Vector[Y] = fabs(Scanprim->Def.Def_poligono->Normale[Y]);
      Vector[Z] = fabs(Scanprim->Def.Def_poligono->Normale[Z]);

      /*
       * Scale edges by dominant part of normal.  This makes intersection
       * testing a bit faster.
       */
      if (Vector[X] >Vector[Y] && Vector[X] > Vector[Z])
      {
        Scanprim->Def.Def_poligono->Dominante = X;
        for (i=0; i<Scanprim->Def.Def_poligono->Num_verts ; i++)
        {
          Scanprim->Def.Def_poligono->p2d[i][0]=Scanprim->Def.Def_poligono->p[i][Z];
          Scanprim->Def.Def_poligono->p2d[i][1]=Scanprim->Def.Def_poligono->p[i][Y];
        }

      }
      else
        if (Vector[Y]> Vector[Z])
        {
          Scanprim->Def.Def_poligono->Dominante = Y;
          for (i=0; i<Scanprim->Def.Def_poligono->Num_verts ; i++)
          {
            Scanprim->Def.Def_poligono->p2d[i][0]=Scanprim->Def.Def_poligono->p[i][X];
            Scanprim->Def.Def_poligono->p2d[i][1]=Scanprim->Def.Def_poligono->p[i][Z];
          }
        }
        else
        {
          Scanprim->Def.Def_poligono->Dominante = Z;
          for (i=0; i<Scanprim->Def.Def_poligono->Num_verts ; i++)
          {
            Scanprim->Def.Def_poligono->p2d[i][0]=Scanprim->Def.Def_poligono->p[i][Y];
            Scanprim->Def.Def_poligono->p2d[i][1]=Scanprim->Def.Def_poligono->p[i][X];
          }
        }
      Assegna_bounding_poligono(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case SURF_REV :
    case LIN_EXT  :
    case BEZIER_PATCH :
    case NURBS    :
      switch (Scanprim->Tipo)
      {
        case SURF_REV : Numsrev++; break;
        case LIN_EXT  : Numlinext++; break;
        case NURBS    : Numnurbs++; break;
      }
      surf=Scanprim->Def.Def_nurbs;
      surf->flatV = FALSE;
      surf->flatU = FALSE;
      surf->strU0 = FALSE;
      surf->strUn = FALSE;
      surf->strV0 = FALSE;
      surf->strVn = FALSE;

      /*
       * Initialize the projected corners of the surface
       * and the normals.
       */
      DIVW( &(surf->points[0L][0L]),                       &surf->c00.point );
      DIVW( &(surf->points[0L][surf->numU-1L]),            &surf->c0n.point );
      DIVW( &(surf->points[surf->numV-1L][0L]),            &surf->cn0.point );
      DIVW( &(surf->points[surf->numV-1L][surf->numU-1L]), &surf->cnn.point );

      GetNormal( surf, 0L, 0L );
      GetNormal( surf, 0L, maxU(surf) );
      GetNormal( surf, maxV(surf), 0L );
      GetNormal( surf, maxV(surf), maxU(surf) );
      Nurbs_to_tri( surf, surf->SubdivTolerance, TRUE, 0L, surf->triangoli );

      Prim=surf->triangoli;
      while (Prim != NULL)
      {
        Prim->Texture=Scanprim->Texture;
        Prim->Prim_trasf=Scanprim->Prim_trasf;

#ifdef __WATCOMC__
                Inizializza_primitiva(Prim,NULL);
#endif

#ifdef _MSC_VER
                Tipoprimitiva pippo;
                pippo=NULL;
                Inizializza_primitiva(Prim,pippo);
#endif
        ulttriangolo=Prim;
        Prim=Prim->Prossima_prim;
      }

      ulttriangolo->Prossima_prim=agg;
      agg=surf->triangoli;

    break;

    case HF :
      Numhf++;
      Scanprim->Def.Def_hf->Min[X]=0.0;
      Scanprim->Def.Def_hf->Min[Y]=0.0;
      Scanprim->Def.Def_hf->Min[Z]=0.0;

      Scanprim->Def.Def_hf->Max[X]=1.0;
      Scanprim->Def.Def_hf->Max[Y]=1.0;
      Scanprim->Def.Def_hf->Max[Z]=1.0;

      Scanprim->Def.Def_hf->Nx=Scanprim->Def.Def_hf->Ima->Larg-2;
      Scanprim->Def.Def_hf->Nz=Scanprim->Def.Def_hf->Ima->Alt-2;

      Scanprim->Def.Def_hf->Pixsize[X]=1.0/(Scanprim->Def.Def_hf->Ima->Larg-1);
      Scanprim->Def.Def_hf->Pixsize[Y]=1.0;
      Scanprim->Def.Def_hf->Pixsize[Z]=1.0/(Scanprim->Def.Def_hf->Ima->Alt-1);

      Calc_Norm_hf(Scanprim);

      Assegna_bounding_hf(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case BLOB :
      Numblob++;
      for(i=0;i<Scanprim->Def.Def_blob->components;i++)
      {
        comp=&(Scanprim->Def.Def_blob->Carray[i]);
        comp->ri2=comp->ri*comp->ri;
        comp->c0=comp->si;
        comp->c2=-2*comp->si/comp->ri2;
        comp->c4=comp->si/(comp->ri2*comp->ri2);
        comp->c[4]=comp->c4;
      }
      Assegna_bounding_blob(Scanprim);
      Trasforma_bounding(Scanprim);
    break;

    case CSG :
      Numcsg++;
      switch (Scanprim->Def.Def_CSG->Operazione)
      {
        case CSG_DI :
        case CSG_IN :
          for (Prim=Scanprim->Def.Def_CSG->Primitive; Prim->Prossima_prim->Prossima_prim!=NULL; Prim=Prim->Prossima_prim) ;
          Prim->Prossima_prim->Prossima_prim=Scanprim->Def.Def_CSG->Primitive;
          Scanprim->Def.Def_CSG->Primitive=Prim->Prossima_prim;
          Prim->Prossima_prim=NULL;
          Scanprim->Intersezioni=Intersezioni_intersezione;
        break;
        case CSG_UN :
          Scanprim->Intersezioni=Intersezioni_unione;
        break;
        case CSG_FU :
          Scanprim->Intersezioni=Intersezioni_fusione;
        break;
      }

      if (
           (
             (Scanprim->Def.Def_CSG->Operazione==CSG_DI) ||
             (Scanprim->Def.Def_CSG->Operazione==CSG_IN)
           )
             &&
           (
             (Scanprim->Def.Def_CSG->Primitive->Tipo==SURF_REV) ||
             (Scanprim->Def.Def_CSG->Primitive->Tipo==LIN_EXT) ||
             (Scanprim->Def.Def_CSG->Primitive->Tipo==BEZIER_PATCH) ||
             (Scanprim->Def.Def_CSG->Primitive->Tipo==NURBS)
           )
         )
        Messaggio(MSG,"Init ha trovato una Difference o una Intersection il cui primo oggetto e' una Nurbs\n");


      Prim=Scanprim->Def.Def_CSG->Primitive;
      while (Prim!=NULL) //cicla su tutte le primitive della CSG
      {
        Inizializza_primitiva(Prim,Scanprim->Def.Def_CSG->Primitive);
        Prim=Prim->Prossima_prim;
      }

      Elimina_inutili(Scanprim->Def.Def_CSG->Primitive);
      // DEVO ELIMINARE GLI INUTILI

      Assegna_bounding_CSG(Scanprim);
    break;
    default : break;
  }
}

void Add_parent_to_CSG(Tipoprimitiva S,Tipoprimitiva P)
{
Tipoprimitiva A;

  A=S;
  while(A!=NULL)
  {
    A->Parent=P;
    if (A->Tipo==CSG)
      Add_parent_to_CSG(A->Def.Def_CSG->Primitive,P);

    A=A->Prossima_prim;
  }
}


void Initconst()
{
Tipoprimitiva Scanprim;
Tipofonte Scanluc,L;
boolean rip;
int i,j,k,numl;
DBL cprob;

  printf("Sto inizializzando il rendering.\n");

  Hits = (Punt_int)imalloc(sizeof(Intersezione)*256,"Memoria non sufficiente per allocare la lista delle intersezioni\n");
  Numhits=0;

  Initialize_camera();

  switch(Oss->Renderer)
  {
    case RAY:
      World->Shade=Shade_Ray;
    break;
    case PATH :
      World->Shade=Shade_Path;
    break;
    default :
      Messaggio(ERR,"Tipo di renderer sconosciuto\n");
    break;
  }

  if (World->Nsamp>1)
  {
    deltaT=Shutter_speed/(World->Nsamp-1);

    Jitt = (Vettore2d *) imalloc(sizeof(Vettore2d)*World->Nsamp,"Memoria non sufficiente per allocare la tavola del jittering\n");
    InitJitter();

    if (Oss->Renderer==PATH)
      Init_strata(Strat_samp,World->Nsamp);
  }

  World->Numluci=0;
  Scanluc=World->Luci;
  while (Scanluc!=NULL)
  {
    Scanluc->Cache_object = (Tipoprimitiva *) imalloc(World->Maxrecur*sizeof(Tipoprimitiva),"Memoria non sufficiente per allocare il cache object\n");
    for(i=0;i<World->Maxrecur;i++)
      Scanluc->Cache_object[i]=NULL;


    World->Numluci++;
    if (Scanluc->L_trasf!=NULL)
    {
      Trasforma_punto(Scanluc->Posizione,Scanluc->L_trasf->Dir,Scanluc->Posizione);
      Trasforma_punto(Scanluc->Spot_centro,Scanluc->L_trasf->Dir,Scanluc->Spot_centro);
      Trasforma_vettore(Scanluc->assex,Scanluc->L_trasf->Dir);
      Trasforma_vettore(Scanluc->assey,Scanluc->L_trasf->Dir);
    }

    switch(Scanluc->Tipo)
    {
      case SPOT   : Numlucis++;
                    Subvet(Scanluc->Spot_dir,Scanluc->Spot_centro,Scanluc->Posizione);
                    Normalizza(Scanluc->Spot_dir);
                    break;

      case ESTESA : Numlucie++;
                    break;
      case OMNI   : Numlucio++;
                    break;
      case AREA   : Numlucia++;
                    break;
    }
    Scanluc=Scanluc->Next_luce;
  }

  if (Oss->Renderer==PATH)
  {
    World->Light_list = (Tipofonte *) imalloc(World->Numluci*sizeof(Tipofonte),"Memoria non sufficiente per allocare la lista delle luci\n");

    i=0;
    L=World->Luci;
    while (L!=NULL)
    {
      World->Light_list[i]=L;
      i++;
      L=L->Next_luce;
    }

    World->tsef=0.0;
    for (i=0;i<World->Numluci;i++)
    {
      L=World->Light_list[i];
      L->Light_path = (path *) imalloc(World->Maxrecur*sizeof(path),"Memoria non sufficiente per allocare il light path\n");

      for(k=1;k<World->Maxrecur;k++)
      {
        L->Light_path[k].Cache_object = (Tipoprimitiva *) imalloc(World->Maxrecur*sizeof(Tipoprimitiva),"Memoria non sufficiente per allocare il cache object\n");
        for(j=0;j<World->Maxrecur;j++)
          L->Light_path[k].Cache_object[j]=NULL;
      }
      L->ser=bright(L->Colore)*L->Intensita;
      World->tsef+=L->ser;
      L->Actmaxric=0;
    }

    cprob=0.0;
    for (i=0;i<World->Numluci;i++)
    {
      World->Light_list[i]->pprob=World->Light_list[i]->ser/World->tsef;
      cprob=cprob+World->Light_list[i]->pprob;
    }

    for (i=0;i<World->Numluci;i++)
      World->Light_list[i]->pprob/=cprob;
  }

  if (World->Luci==NULL)
    Messaggio(ERR,"Nella scena non e' presente nessuna sorgente luminosa esplicita\n");

  printf("Inizializzo le primitive\n");

  Scanprim=World->Primitive;
  while (Scanprim!=NULL)
  {
    Inizializza_primitiva(Scanprim,World->Primitive);
    Scanprim=Scanprim->Prossima_prim;
  }
  //DEVO ELIMINARE GLI INUTILI
  Elimina_inutili(World->Primitive);


  World->Pila_ior[0].Prim=NULL;
  World->Pila_ior[0].IOR=World->Atmosf_IOR;
  World->Pila_ior[0].Entrante=FALSE;
  World->Actual_ior_depth=0;

  printf("Inizializzo le strutture per le ottimizzazioni\n");
  switch(World->Opt)
  {
    case BF :
      World->Ricerca_intersezione=Ricerca_intersezione_BF;
      World->Check_shadow=Check_shadow_BF;
    break;
    case GRID :
      World->Ricerca_intersezione=Ricerca_intersezione_Grid;
      World->Check_shadow=Check_shadow_Grid;
      rip=TRUE;
      while(rip==TRUE)
        rip=De_union(World->Primitive);   //Stacca le unioni
      Separa_liste(World->Primitive);  //toglie gli unbounded
      World->Wgrid->Primitive=World->Primitive;
      DimGrid(World->Wgrid);      //dimensiona la grid
      AllocaVoxel(World->Wgrid);   //alloca spazio per i voxel
      InitGrid(World->Wgrid);     //inizializza la grid con gli oggetti
    break;
    default :
      Messaggio(ERR,"Tipo di ottimizzazione sconosciuto\n");
    break;
  }

  Scanprim=World->Primitive;
  while (Scanprim!=NULL)
  {
    Scanprim->Parent=Scanprim;
    if (Scanprim->Tipo==CSG)
      Add_parent_to_CSG(Scanprim->Def.Def_CSG->Primitive,Scanprim);

    if (Check_obj_opacity(Scanprim)==TRUE)
      Scanprim->flags |= OPACA;
    else
      Scanprim->flags &= ~OPACA;

    Scanprim=Scanprim->Prossima_prim;
  }

  Scanprim=World->Unbounded;
  while (Scanprim!=NULL)
  {
    Scanprim->Parent=Scanprim;
    if (Scanprim->Tipo==CSG)
      Add_parent_to_CSG(Scanprim->Def.Def_CSG->Primitive,Scanprim);

    if (Check_obj_opacity(Scanprim)==TRUE)
      Scanprim->flags |= OPACA;
    else
      Scanprim->flags &= ~OPACA;

    Scanprim=Scanprim->Prossima_prim;
  }

  if (World->Ambient_sampling==TRUE)
    setambient();        /* initialize calculation */

  ambval[R]=World->Diffuse_color[R];
  ambval[G]=World->Diffuse_color[G];
  ambval[B]=World->Diffuse_color[B];

}

