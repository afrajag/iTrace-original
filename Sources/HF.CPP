#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "bounds.h"

extern long int Inthf;
extern long int Inthfok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;
extern char File_parse[1024];


#define pixel2x(g,x) ((x) * g->Pixsize[X] + g->Min[X])
#define pixel2z(g,z) ((z) * g->Pixsize[Z] + g->Min[Z])

#define x2pixel(g,x) (((x) - g->Min[X]) / g->Pixsize[X])
#define z2pixel(g,z) (((z) - g->Min[Z]) / g->Pixsize[Z])

int gi;

#define pixelval(r,h,x,z)                          \
{                                                  \
  if ((h)->Ima->Pal_tipo==PALETTED)                \
  {                                                \
    gi=(z)*(h)->Ima->Larg+(x);                     \
    gi=(h)->Ima->Data[gi];                         \
    (r)=( (h)->Ima->Palette[gi][2] +               \
          (h)->Ima->Palette[gi][1] +               \
          (h)->Ima->Palette[gi][0] )/765.0;        \
  }                                                \
  else                                             \
  {                                                \
    gi=(z)*(h)->Ima->Larg*3+(x)*3;                 \
    (r)=( (h)->Ima->Data[gi+2] +                   \
          (h)->Ima->Data[gi+1] +                   \
          (h)->Ima->Data[gi] )/765.0;              \
  }                                                \
}


typedef struct hftri
{
  Vettore v1,v2,v3,v4;
  Vettore e1[3],e2[3];
  Vettore n1,n2;
  DBL d1,d2;
} hftri;


void Get_normale_hf_tri(int ix,int iz,int n,Tipoprimitiva obj,Vettore Normale)
{
Hf_prim* HF;
hftri Tri;

  HF=obj->Def.Def_hf;

  switch (n)
  {
    case 1:
      Tri.v1[X]=Tri.v2[X]=ix*HF->Pixsize[X];
      Tri.v3[X]=(ix+1)*HF->Pixsize[X];

      Tri.v1[Z]=(iz+1)*HF->Pixsize[Z];
      Tri.v2[Z]=Tri.v3[Z]=iz*HF->Pixsize[Z];

      pixelval(Tri.v1[Y],HF,ix,iz+1);
      pixelval(Tri.v2[Y],HF,ix,iz);
      pixelval(Tri.v3[Y],HF,ix+1,iz);

      Subvet(Tri.e1[0], Tri.v2, Tri.v1);             //lati
      Subvet(Tri.e1[1], Tri.v3, Tri.v2);
      Vetprd(Normale,Tri.e1[0],Tri.e1[1]);            //normale
      Normalizza(Normale);
    break;

    case 2:
      Tri.v1[X]=ix*HF->Pixsize[X];
      Tri.v3[X]=Tri.v4[X]=(ix+1)*HF->Pixsize[X];

      Tri.v1[Z]=Tri.v4[Z]=(iz+1)*HF->Pixsize[Z];
      Tri.v3[Z]=iz*HF->Pixsize[Z];

      pixelval(Tri.v1[Y],HF,ix,iz+1);
      pixelval(Tri.v3[Y],HF,ix+1,iz);
      pixelval(Tri.v4[Y],HF,ix+1,iz+1);

      Subvet(Tri.e2[0], Tri.v4, Tri.v3);
      Subvet(Tri.e2[1], Tri.v1, Tri.v4);
      Vetprd(Normale,Tri.e2[0],Tri.e2[1]);
      Normalizza(Normale);
    break;
  }
}


void Calc_Norm_hf(Tipoprimitiva Prim)
{
int ix,iy;
Vettore **v;
coppianorm **t;
Hf_prim* HF;

  HF=Prim->Def.Def_hf;

  //alloca le normali dei triangoli (malloc)

  if ((HF->Normtri = (coppianorm **) malloc((HF->Ima->Larg-1)* sizeof(coppianorm *)))==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare l'height field\n");

  for (ix = 0; ix<(HF->Ima->Larg-1) ; ix++)
  {
    if ((HF->Normtri[ix] = (coppianorm *) malloc((HF->Ima->Alt-1)* sizeof(coppianorm)))==NULL)
      Messaggio(ERR,"Memoria non sufficiente per allocare l'height field\n");
    for (iy=0; iy<(HF->Ima->Alt-1); iy++)     //z
    {
      HF->Normtri[ix][iy][0][X]=0.0;
      HF->Normtri[ix][iy][0][Y]=0.0;
      HF->Normtri[ix][iy][0][Z]=0.0;
      HF->Normtri[ix][iy][1][X]=0.0;
      HF->Normtri[ix][iy][1][Y]=0.0;
      HF->Normtri[ix][iy][1][Z]=0.0;
    }
  }

  for (ix=0; ix<(HF->Ima->Larg-1); ix++)      //x
  {
    for (iy=0; iy<(HF->Ima->Alt-1); iy++)     //z
    {
      Get_normale_hf_tri(ix,iy,1,Prim,HF->Normtri[ix][iy][0]);
      Get_normale_hf_tri(ix,iy,2,Prim,HF->Normtri[ix][iy][1]);
    }
  }

  if (!Prim->Def.Def_hf->Smooth)
  {
    for (ix = 0; ix <(HF->Ima->Larg-1) ; ix++)
      Addimalloc(HF->Normtri[ix]);
    Addimalloc(HF->Normtri);
    return;
  }

  //alloca le normali dei vertici (imalloc)

  HF->Normvert = (Vettore**) imalloc(HF->Ima->Larg* sizeof(Vettore*),"Memoria non sufficiente per allocare l'height field\n");

  for (ix = 0; ix <HF->Ima->Larg ; ix++)
  {
    HF->Normvert[ix] = (Vettore*) imalloc(HF->Ima->Alt* sizeof(Vettore),"Memoria non sufficiente per allocare l'height field\n");
    for (iy = 0; iy <HF->Ima->Alt ; iy++)
    {
      HF->Normvert[ix][iy][X]=0.0;
      HF->Normvert[ix][iy][Y]=0.0;
      HF->Normvert[ix][iy][Z]=0.0;
    }
  }

  v=HF->Normvert;
  t=HF->Normtri;

  Assvet(v[HF->Ima->Larg-1][0],t[HF->Ima->Larg-2][0][1]);

  Assvet(v[0][HF->Ima->Alt-1],t[0][HF->Ima->Alt-2][0]);

  Assvet(v[0][0],t[0][0][0]);
  Addvet(v[0][0],t[0][0][1],v[0][0]);
  Mulvet(v[0][0],0.5,v[0][0]);

  Assvet(v[HF->Ima->Larg-1][HF->Ima->Alt-1],t[HF->Ima->Larg-2][HF->Ima->Alt-2][0]);
  Addvet(v[HF->Ima->Larg-1][HF->Ima->Alt-1],t[HF->Ima->Larg-2][HF->Ima->Alt-2][1],v[HF->Ima->Larg-1][HF->Ima->Alt-1]);
  Mulvet(v[HF->Ima->Larg-1][HF->Ima->Alt-1],0.5,v[HF->Ima->Larg-1][HF->Ima->Alt-1]);

  for (ix=1; ix<HF->Ima->Larg-1; ix++)      //x
  {
    Assvet(v[ix][0],t[ix-1][0][1]);
    Addvet(v[ix][0],t[ix][0][0],v[ix][0]);
    Addvet(v[ix][0],t[ix][0][1],v[ix][0]);
    Mulvet(v[ix][0],1/3.0,v[ix][0]);
  }

  for (ix=1; ix<HF->Ima->Larg-1; ix++)      //x
  {
    Assvet(v[ix][HF->Ima->Alt-1],t[ix-1][HF->Ima->Alt-2][0]);
    Addvet(v[ix][HF->Ima->Alt-1],t[ix-1][HF->Ima->Alt-2][1],v[ix][HF->Ima->Alt-1]);
    Addvet(v[ix][HF->Ima->Alt-1],t[ix][HF->Ima->Alt-2][0],v[ix][HF->Ima->Alt-1]);
    Mulvet(v[ix][HF->Ima->Alt-1],1/3.0,v[ix][HF->Ima->Alt-1]);
  }

  for (iy=1; iy<HF->Ima->Alt-1; iy++)      //y
  {
    Assvet(v[0][iy],t[0][iy-1][0]);
    Addvet(v[0][iy],t[0][iy][0],v[0][iy]);
    Addvet(v[0][iy],t[0][iy][1],v[0][iy]);
    Mulvet(v[0][iy],1/3.0,v[0][iy]);
  }

  for (iy=1; iy<HF->Ima->Alt-1; iy++)      //y
  {
    Assvet(v[HF->Ima->Larg-1][iy],t[HF->Ima->Larg-2][iy-1][0]);
    Addvet(v[HF->Ima->Larg-1][iy],t[HF->Ima->Larg-2][iy-1][1],v[HF->Ima->Larg-1][iy]);
    Addvet(v[HF->Ima->Larg-1][iy],t[HF->Ima->Larg-2][iy][1],v[HF->Ima->Larg-1][iy]);
    Mulvet(v[HF->Ima->Larg-1][iy],1/3.0,v[HF->Ima->Larg-1][iy]);
  }

  for (ix=1; ix<HF->Ima->Larg-1; ix++)      //x
  {
    for (iy=1; iy<HF->Ima->Alt-1; iy++)     //y
    {
      Assvet(v[ix][iy],t[ix-1][iy-1][0]);
      Addvet(v[ix][iy],t[ix-1][iy-1][1],v[ix][iy]);
      Addvet(v[ix][iy],t[ix][iy][0],v[ix][iy]);
      Addvet(v[ix][iy],t[ix][iy][1],v[ix][iy]);
      Addvet(v[ix][iy],t[ix-1][iy][1],v[ix][iy]);
      Addvet(v[ix][iy],t[ix][iy-1][0],v[ix][iy]);
      Mulvet(v[ix][iy],1/6.0,v[ix][iy]);
    }
  }
  // free normtri

  for (ix = 0; ix <(HF->Ima->Larg-1) ; ix++)
    free(HF->Normtri[ix]);
  free(HF->Normtri);
}


void Init_hf(Tipoprimitiva &Prim)
{
  Prim->Def.Def_hf->Ima = (Image *) imalloc(sizeof(Image),"Memoria non sufficiente per allocare l'height field\n");
  Prim->Def.Def_hf->Ima->Data=NULL;
  Prim->Def.Def_hf->Normtri=NULL;
  Prim->Def.Def_hf->Normvert=NULL;
  Prim->Def.Def_hf->Smooth=FALSE;
  Prim->Intersezioni=Intersezioni_hf;
  Prim->Normale=Normale_hf;
}


void Parse_hf(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
char Appo[1024];

  Prim->Tipo=HF;
  Prim->Def.Def_hf = (Hf_prim *)imalloc(sizeof(Hf_prim),"Memoria non sufficiente per allocare height field\n");
  Init_hf(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);


  Blocco=Get_token();
  switch(Blocco)
  {
    case TGA_TOKEN :
      strcpy(Appo,Parse_string());
      if (Cerca_path(Appo)==TRUE)
        strcpy(Prim->Def.Def_hf->Ima->Nome,Appo);
      else
        Messaggio(ERR,"Non trovo il file %s.",File_parse);
      Prim->Def.Def_hf->Ima->Tipo=TGA;
    break;

    case BMP_TOKEN :
      strcpy(Appo,Parse_string());
      if (Cerca_path(Appo)==TRUE)
        strcpy(Prim->Def.Def_hf->Ima->Nome,Appo);
      else
        Messaggio(ERR,"Non trovo il file %s.",File_parse);
      Prim->Def.Def_hf->Ima->Tipo=BMP;
    break;

    case FINE_FILE_TOKEN :
      Messaggio(ERR,"Fine file prematura");
    break;

    default :
      Messaggio(ERR,"Devi prima specificare un file ; ho trovato invece : %s.",Key_stringa);
    break;
  }


  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case SMOOTH_TOKEN : Prim->Def.Def_hf->Smooth=TRUE; break;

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
  Load_image(*(Prim->Def.Def_hf->Ima));
}


boolean Dentro_hf(Vettore Pos,Tipoprimitiva Prim)
{
int Risultato;

  Risultato=FALSE;


  if (Prim->flags&INVERTITA) return (boolean)(! Risultato);
  else return Risultato;
}


void Assegna_bounding_hf(Tipoprimitiva Prim)
{
DBL v;
int i,j;

   Prim->flags &= ~INFINITA;
   Prim->Bounding.Min[X]=-EPSILON;
   Prim->Bounding.Min[Z]=-EPSILON;
   Prim->Bounding.Max[X]=1.0+EPSILON;
   Prim->Bounding.Max[Z]=1.0+EPSILON;

   Prim->Bounding.Min[Y]=1.0;
   Prim->Bounding.Max[Y]=0.0;

   for (i=0; i<Prim->Def.Def_hf->Ima->Larg; i++)               //x
   {
     for (j=0; j<Prim->Def.Def_hf->Ima->Alt; j++)             //z
     {
       pixelval(v,Prim->Def.Def_hf,i,j);
       Prim->Bounding.Min[Y]=MIN(Prim->Bounding.Min[Y],v);
       Prim->Bounding.Max[Y]=MAX(Prim->Bounding.Max[Y],v);
     }
   }
   Prim->Bounding.Min[Y]-=EPSILON;
   Prim->Bounding.Max[Y]-=EPSILON;
}


void Normale_hf(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
int ix,iz,n;
DBL x,z,fx,fz;
Hf_prim* HF;

  HF=obj->Def.Def_hf;

  x=Pos[X]/obj->Def.Def_hf->Pixsize[X];
  z=Pos[Z]/obj->Def.Def_hf->Pixsize[Z];
  ix=(int)x;
  iz=(int)z;
  fx=x-ix;
  fz=x-iz;

  n=(fz<1-fx)?1:2;

  if  (HF->Smooth)
  {
    Normale[X]=0.0;
    Normale[Y]=1.0;
    Normale[Z]=0.0;
  }
  else
  {
    Assvet(Normale,HF->Normtri[ix][iz][n]);
  }
}



int checktri(Hf_prim *HF,Raggio Ray,int x,int z,double &s1,double &s2)
{
hftri Tri;
int n;
DBL k,qi1,qi2,b0,b1,b2,maxh,minh;

  Tri.v1[X]=Tri.v2[X]=x*HF->Pixsize[X];
  Tri.v3[X]=Tri.v4[X]=(x+1)*HF->Pixsize[X];

  Tri.v1[Z]=Tri.v4[Z]=(z+1)*HF->Pixsize[Z];
  Tri.v2[Z]=Tri.v3[Z]=z*HF->Pixsize[Z];

  pixelval(Tri.v1[Y],HF,x,z+1);
  pixelval(Tri.v2[Y],HF,x,z);
  pixelval(Tri.v3[Y],HF,x+1,z);
  pixelval(Tri.v4[Y],HF,x+1,z+1);

  Ordina(s1,s2);

  maxh=MAX(Tri.v1[Y],Tri.v2[Y]);
  maxh=MAX(maxh,Tri.v3[Y]);
  maxh=MAX(maxh,Tri.v4[Y]);

  if (s1>maxh)
    return 0;

  minh=MIN(Tri.v1[Y],Tri.v2[Y]);
  minh=MIN(minh,Tri.v3[Y]);
  minh=MIN(minh,Tri.v4[Y]);

  if (s2<minh)
    return 0;


  Tri.e1[0][X]=0; Tri.e1[0][Y]=Tri.v2[Y]-Tri.v1[Y]; Tri.e1[0][Z]=-HF->Pixsize[Z];
  Tri.e1[1][X]=HF->Pixsize[X]; Tri.e1[1][Y]=Tri.v3[Y]-Tri.v2[Y]; Tri.e1[1][Z]=0;
  Tri.e1[2][X]=-HF->Pixsize[X]; Tri.e1[2][Y]=Tri.v1[Y]-Tri.v3[Y]; Tri.e1[2][Z]=HF->Pixsize[Z];
  Vetprd(Tri.n1,Tri.e1[0],Tri.e1[1]);            //normale
  Tri.e1[0][Z]=HF->Nx+1;
  Tri.e1[1][X]=-HF->Nz-1;
  Tri.e1[2][X]=HF->Nz+1; Tri.e1[2][Z]=-HF->Nx-1;
  Normalizza(Tri.n1);
  Tri.d1 = Scaprd(Tri.n1,Tri.v1);

  k = Scaprd(Tri.n1, Ray.Direzione);                  //TRIANGOLO 1
  if (fabs(k) > 1.0e-4)
  {
    s1 = (Tri.d1 - Scaprd(Tri.n1, Ray.Start)) / k;

      qi1 = Ray.Start[X] + s1 * Ray.Direzione[X];
      qi2 = Ray.Start[Z] + s1 * Ray.Direzione[Z];
      b0 = Tri.e1[1][Z] * (qi1 - Tri.v2[X]) -
           Tri.e1[1][X] * (qi2 - Tri.v2[Z]);
      if (b0 > 0.0 && b0 < 1.0)
      {
        b1 = Tri.e1[2][Z] * (qi1 - Tri.v3[X]) -
             Tri.e1[2][X] * (qi2 - Tri.v3[Z]);
        if (b1 > 0.0 && b1 < 1.0)
        {
          b2 = Tri.e1[0][Z] * (qi1 - Tri.v1[X]) -
               Tri.e1[0][X] * (qi2 - Tri.v1[Z]);
          if (b2 < 0.0 || b2 > 1.0)
            s1=1.0e8;
        }
        else s1=1.0e8;
      }
      else s1=1.0e8;
  }
  else s1=1.0e8;


  Tri.e2[0][X]=0; Tri.e2[0][Y]=Tri.v4[Y]-Tri.v3[Y]; Tri.e2[0][Z]=HF->Pixsize[Z];
  Tri.e2[1][X]=-HF->Pixsize[X]; Tri.e2[1][Y]=Tri.v1[Y]-Tri.v4[Y]; Tri.e2[1][Z]=0;
  Tri.e2[2][X]=HF->Pixsize[X]; Tri.e2[2][Y]=Tri.v3[Y]-Tri.v1[Y]; Tri.e2[2][Z]=-HF->Pixsize[Z];
  Vetprd(Tri.n2,Tri.e2[0],Tri.e2[1]);
  Tri.e2[0][Z]=-HF->Nx-1;
  Tri.e2[1][X]=HF->Nz+1;
  Tri.e2[2][X]=-HF->Nz-1; Tri.e2[2][Z]=HF->Nx+1;
  Normalizza(Tri.n2);
  Tri.d2 = Scaprd(Tri.n2,Tri.v3);

  k = Scaprd(Tri.n2, Ray.Direzione);                  //TRIANGOLO 2
  if (fabs(k) > 1.0e-4)
  {
    s2 = (Tri.d2 - Scaprd(Tri.n2, Ray.Start)) / k;

      qi1 = Ray.Start[X] + s2 * Ray.Direzione[X];
      qi2 = Ray.Start[Z] + s2 * Ray.Direzione[Z];
      b0 = Tri.e2[1][Z] * (qi1 - Tri.v4[X]) -
           Tri.e2[1][X] * (qi2 - Tri.v4[Z]);
      if (b0 > 0.0 && b0 < 1.0)
      {
        b1 = Tri.e2[2][Z] * (qi1 - Tri.v1[X]) -
             Tri.e2[2][X] * (qi2 - Tri.v1[Z]);
        if (b1 > 0.0 && b1 < 1.0)
        {
          b2 = Tri.e2[0][Z] * (qi1 - Tri.v3[X]) -
               Tri.e2[0][X] * (qi2 - Tri.v3[Z]);
          if (b2 < 0.0 || b2 > 1.0)
            s2=1.0e8;
        }
        else s2=1.0e8;
      }
      else s2=1.0e8;
  }
  else s2=1.0e8;

  Ordina(s1,s2);

  n=2;
  if (s2==1.0e8)
    n--;
  if (s1==1.0e8)
    n--;
  return n;
}



byte Intersezioni_hf(Raggio Ray,Tipoprimitiva hf,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
  DBL Stretch, offset, tMaxX, tMaxZ ,s1 ,s2;
  DBL tDeltaX, tDeltaZ;
  int stepX, stepZ, outX, outZ, x, z, Inth, ohits;
  Vettore curpos;


  #define HF hf->Def.Def_hf

  Stretch=1.0;
  if(hf->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,hf->Prim_trasf->Inv);
  Mindist*=Stretch;
  Maxdist*=Stretch;

  Inthf++;

   /*
   * If outside of the bounding box, check to see if we
   * hit it.
   */

   if ( OutOfBounds(curpos,HF->Min,HF->Max) )
   {
     offset = Maxdist;
     if (!BoundsIntersect(Ray,HF->Min,HF->Max, Mindist, offset))
       return 0;  /*  Ray never hit hf.  */
   }
   else
     offset = Mindist;

   curpos[X]=Ray.Start[X]+offset*Ray.Direzione[X];
   curpos[Y]=Ray.Start[Y]+offset*Ray.Direzione[Y];
   curpos[Z]=Ray.Start[Z]+offset*Ray.Direzione[Z];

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


   x = x2pixel(HF,curpos[X]);
   if (x == HF->Nx)
     x--;
   if (fabs(Ray.Direzione[X]) < EPSILON)
   {
     tMaxX = FAR_AWAY;
     tDeltaX = 0.0;
   } else
       if (Ray.Direzione[X] < 0.0)
       {
         tMaxX = offset + (pixel2x(HF,x) - curpos[X]) / Ray.Direzione[X];
         tDeltaX = -(HF->Pixsize[X] / Ray.Direzione[X]);
         stepX = outX = -1;
        }
        else
        {
          tMaxX = offset + (pixel2x(HF,x+1) - curpos[X]) / Ray.Direzione[X];
          tDeltaX = HF->Pixsize[X] / Ray.Direzione[X];
          stepX = 1;
          outX = HF->Nx;
        }

   z = z2pixel(HF,curpos[Z]);
   if (z == HF->Nz)
   z--;
   if (fabs(Ray.Direzione[Z]) < EPSILON)
   {
     tMaxZ = FAR_AWAY;
     tDeltaZ = 0.0;
   } else
       if (Ray.Direzione[Z] < 0.0)
       {
         tMaxZ = offset + (pixel2z(HF,z) - curpos[Z]) / Ray.Direzione[Z];
         tDeltaZ = -(HF->Pixsize[Z] / Ray.Direzione[Z]);
         stepZ = outZ = -1;
        }
        else
        {
          tMaxZ = offset + (pixel2z(HF,z+1) - curpos[Z]) / Ray.Direzione[Z];
          tDeltaZ = HF->Pixsize[Z] / Ray.Direzione[Z];
          stepZ = 1;
          outZ = HF->Nz;
        }

  ohits=Numhits;

  while (TRUE)
  {
    if (tMaxX < tMaxZ)
    {
      s1=Ray.Start[Y]+tMaxX*Ray.Direzione[Y]*0.9;
      s2=Ray.Start[Y]+(tMaxX+tDeltaX)*Ray.Direzione[Y]*1.1;
      if (!Tutte)
      {
        Inth=0;
        // check tri
        switch(checktri(HF,Ray,x,z,s1,s2))
        {
          case 1 :
            if ((s1 < Maxdist) && (s1 > Mindist))
            {
              Int[0].Parametro=s1/Stretch;
              Int[0].Posizione[X]=Ray.Start[X]+s1*Ray.Direzione[X];
              Int[0].Posizione[Y]=Ray.Start[Y]+s1*Ray.Direzione[Y];
              Int[0].Posizione[Z]=Ray.Start[Z]+s1*Ray.Direzione[Z];
              Int[0].Int_prim=hf;
              return 1;
            }
          break;

          case 2:
            if ((s1 < Maxdist) && (s1 > Mindist))
            {
              Inth++;
              Int[0].Parametro=Maxdist=s1;
              Int[0].Posizione[X]=Ray.Start[X]+s1*Ray.Direzione[X];
              Int[0].Posizione[Y]=Ray.Start[Y]+s1*Ray.Direzione[Y];
              Int[0].Posizione[Z]=Ray.Start[Z]+s1*Ray.Direzione[Z];
              Int[0].Int_prim=hf;
            }

            if ((s2 < Maxdist) && (s2 > Mindist))
            {
              Inthfok++;
              Int[0].Parametro=s2/Stretch;
              Int[0].Posizione[X]=Ray.Start[X]+s2*Ray.Direzione[X];
              Int[0].Posizione[Y]=Ray.Start[Y]+s2*Ray.Direzione[Y];
              Int[0].Posizione[Z]=Ray.Start[Z]+s2*Ray.Direzione[Z];
              Int[0].Int_prim=hf;
              return 1;
            }

            if (Inth>0)
            {
              Inthfok++;
              Int[0].Parametro/=Stretch;
              return 1;
            }
          break;

          default :
          break;
        }  // fine switch
      }
      else
      {
        switch(checktri(HF,Ray,x,z,s1,s2))
        {
          case 1:
            if ((s1< Maxdist) && (s1> Mindist))
            {
              Inthfok++;
              Int[Numhits].Parametro=s1/Stretch;
              Int[Numhits].Posizione[X]=Ray.Start[X]+s1*Ray.Direzione[X];
              Int[Numhits].Posizione[Y]=Ray.Start[Y]+s1*Ray.Direzione[Y];
              Int[Numhits].Posizione[Z]=Ray.Start[Z]+s1*Ray.Direzione[Z];
              Int[Numhits].Int_prim=hf;
              Numhits++;
            }
          break;
          case 2:
            if ((s1< Maxdist) && (s1> Mindist))
            {
              Inthfok++;
              Int[Numhits].Parametro=s1/Stretch;
              Int[Numhits].Posizione[X]=Ray.Start[X]+s1*Ray.Direzione[X];
              Int[Numhits].Posizione[Y]=Ray.Start[Y]+s1*Ray.Direzione[Y];
              Int[Numhits].Posizione[Z]=Ray.Start[Z]+s1*Ray.Direzione[Z];
              Int[Numhits].Int_prim=hf;
              Numhits++;
            }

            if ((s2 < Maxdist) && (s2 > Mindist))
            {
              Inthfok++;
              Int[Numhits].Parametro=s2/Stretch;
              Int[Numhits].Posizione[X]=Ray.Start[X]+s2*Ray.Direzione[X];
              Int[Numhits].Posizione[Y]=Ray.Start[Y]+s2*Ray.Direzione[Y];
              Int[Numhits].Posizione[Z]=Ray.Start[Z]+s2*Ray.Direzione[Z];
              Int[Numhits].Int_prim=hf;
              Numhits++;
            }
          break;
          default:
          break;
        }
      }

      x += stepX;
      if (Maxdist < tMaxX || x == outX)
        break;
      tMaxX += tDeltaX;
    }

    else
    {
      s1=Ray.Start[Y]+tMaxZ*Ray.Direzione[Y]*0.9;
      s2=Ray.Start[Y]+(tMaxZ+tDeltaZ)*Ray.Direzione[Y]*1.1;
      if (!Tutte)
      {
        Inth=0;

        // check tri
        switch(checktri(HF,Ray,x,z,s1,s2))
        {
          case 1 :
            if ((s1 < Maxdist) && (s1 > Mindist))
            {
              Int[0].Parametro=s1/Stretch;
              Int[0].Posizione[X]=Ray.Start[X]+s1*Ray.Direzione[X];
              Int[0].Posizione[Y]=Ray.Start[Y]+s1*Ray.Direzione[Y];
              Int[0].Posizione[Z]=Ray.Start[Z]+s1*Ray.Direzione[Z];
              Int[0].Int_prim=hf;
              Inthfok++;
              return 1;
            }
          break;

          case 2:
            if ((s1 < Maxdist) && (s1 > Mindist))
            {
              Inth++;
              Int[0].Parametro=Maxdist=s1;
              Int[0].Posizione[X]=Ray.Start[X]+s1*Ray.Direzione[X];
              Int[0].Posizione[Y]=Ray.Start[Y]+s1*Ray.Direzione[Y];
              Int[0].Posizione[Z]=Ray.Start[Z]+s1*Ray.Direzione[Z];
              Int[0].Int_prim=hf;
            }

            if ((s2 < Maxdist) && (s2 > Mindist))
            {
              Inthfok++;
              Int[0].Parametro=s2/Stretch;
              Int[0].Posizione[X]=Ray.Start[X]+s2*Ray.Direzione[X];
              Int[0].Posizione[Y]=Ray.Start[Y]+s2*Ray.Direzione[Y];
              Int[0].Posizione[Z]=Ray.Start[Z]+s2*Ray.Direzione[Z];
              Int[0].Int_prim=hf;
              return 1;
            }

            if (Inth>0)
            {
              Inthfok++;
              Int[0].Parametro/=Stretch;
              return 1;
            }
          break;

          default :
          break;
        }  // fine switch
      }
      else
      {
        switch(checktri(HF,Ray,x,z,s1,s2))
        {
          case 1:
            if ((s1< Maxdist) && (s1> Mindist))
            {
              Inthfok++;
              Int[Numhits].Parametro=s1/Stretch;
              Int[Numhits].Posizione[X]=Ray.Start[X]+s1*Ray.Direzione[X];
              Int[Numhits].Posizione[Y]=Ray.Start[Y]+s1*Ray.Direzione[Y];
              Int[Numhits].Posizione[Z]=Ray.Start[Z]+s1*Ray.Direzione[Z];
              Int[Numhits].Int_prim=hf;
              Numhits++;
            }
          break;
          case 2:
            if ((s1< Maxdist) && (s1> Mindist))
            {
              Inthfok++;
              Int[Numhits].Parametro=s1/Stretch;
              Int[Numhits].Posizione[X]=Ray.Start[X]+s1*Ray.Direzione[X];
              Int[Numhits].Posizione[Y]=Ray.Start[Y]+s1*Ray.Direzione[Y];
              Int[Numhits].Posizione[Z]=Ray.Start[Z]+s1*Ray.Direzione[Z];
              Int[Numhits].Int_prim=hf;
              Numhits++;
            }

            if ((s2 < Maxdist) && (s2 > Mindist))
            {
              Inthfok++;
              Int[Numhits].Parametro=s2/Stretch;
              Int[Numhits].Posizione[X]=Ray.Start[X]+s2*Ray.Direzione[X];
              Int[Numhits].Posizione[Y]=Ray.Start[Y]+s2*Ray.Direzione[Y];
              Int[Numhits].Posizione[Z]=Ray.Start[Z]+s2*Ray.Direzione[Z];
              Int[Numhits].Int_prim=hf;
              Numhits++;
            }
          break;
          default:
          break;
        }
      }
      z += stepZ;
      if (Maxdist < tMaxZ || z == outZ)
        break;
      tMaxZ += tDeltaZ;
    }
  } // WHILE
  return (Numhits-ohits);
}
