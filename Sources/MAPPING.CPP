#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

static double am;


void Load_image(Image &Immagine)
{
  switch(Immagine.Tipo)
  {
    case TGA : Load_TGA(Immagine); break;
    case BMP : Load_BMP(Immagine); break;
    /*case PCX : Load_PCX(Immagine);
    case RAW : Load_RAW(Immagine);
    case GIF : Load_GIF(Immagine);*/
    default : break;
  }
}


void index_color(int ix,int iy,Image &Ima,Tipocolore Colore)
{
int Index;

  if (ix>(Ima.Larg-1)) ix=0;
  if (iy>(Ima.Alt-1)) iy=0;
  if (ix<0) ix=Ima.Larg-1;
  if (iy<0) iy=Ima.Alt-1;

  if (Ima.Pal_tipo==PALETTED)
  {
    Index=(iy*Ima.Larg)+ix;
    Index=Ima.Data[Index];
    Colore[R]=Ima.Palette[Index][2]/255.0;
    Colore[G]=Ima.Palette[Index][1]/255.0;
    Colore[B]=Ima.Palette[Index][0]/255.0;
    Colore[F]=Ima.Palette[Index][3]/255.0;
    Colore[T]=Ima.Palette[Index][4]/255.0;
  }
  else
  {
    Index=(iy*Ima.Larg*3)+ix*3;

    Colore[R]=(DBL)Ima.Data[Index+2]/(DBL)255;
    Colore[G]=(DBL)Ima.Data[Index+1]/(DBL)255;
    Colore[B]=(DBL)Ima.Data[Index]/(DBL)255;
    Colore[F]=Ima.Global_filter;
    Colore[T]=Ima.Global_trasmit;
  }

}

#define Comb_color(C1,C2,FX)  C1[R]=C1[R]*(1.0-FX)+C2[R]*FX; \
                              C1[G]=C1[G]*(1.0-FX)+C2[G]*FX; \
                              C1[B]=C1[B]*(1.0-FX)+C2[B]*FX; \
                              C1[F]=C1[F]*(1.0-FX)+C2[F]*FX; \
                              C1[T]=C1[T]*(1.0-FX)+C2[T]*FX

void Map_index_to_color(DBL u,DBL v,Image &Ima,Tipocolore  Col_sup)
{
Tipocolore c1,c2,c3,c4;
int ix,iy;
DBL fx,fy;

  if (Ima.Smooth==0)
  {
    ix=(int)( u*(Ima.Larg-1) );  //ix =[0 , Larg-1]
    iy=(int)( v*(Ima.Alt-1) );   //iy =[0 , Alt-1]

    index_color(ix,iy,Ima,Col_sup);

  }
  else        // SMOOTH
  {
    u=(u-1.0e-8)*Ima.Larg;  //u =[0.0 , Larg)
    v=(v-1.0e-8)*Ima.Alt;   //v =[0.0 , Alt)

    ix=(int)u;     //ix =[0 , Larg-1]
    iy=(int)v;     //iy =[0 , Alt-1]

    fx=u-ix;           //fx = [0.0 , 1.0)
    fy=v-iy;           //fy = [0.0 , 1.0)

    if (fx>0.5)
    {
      fx=fx-0.5;
      index_color(ix,iy,Ima,c1);
      index_color(ix+1,iy,Ima,c2);
      Comb_color(c1,c2,fx);
      if(fy>0.5)
      {
        fy=fy-0.5;
        index_color(ix,iy+1,Ima,c3);
        index_color(ix+1,iy+1,Ima,c4);
        Comb_color(c3,c4,fx);
      }
      else
      {
        fy=0.5-fy;
        index_color(ix,iy-1,Ima,c3);
        index_color(ix+1,iy-1,Ima,c4);
        Comb_color(c3,c4,fx);
      }
      Comb_color(c1,c3,fy);
    }
    else
    {
      fx=0.5-fx;
      index_color(ix,iy,Ima,c1);
      index_color(ix-1,iy,Ima,c2);
      Comb_color(c1,c2,fx);
      if(fy>0.5)
      {
        fy=fy-0.5;
        index_color(ix,iy+1,Ima,c3);
        index_color(ix-1,iy+1,Ima,c4);
        Comb_color(c3,c4,fx);
      }
      else
      {
        fy=0.5-fy;
        index_color(ix,iy-1,Ima,c3);
        index_color(ix-1,iy-1,Ima,c4);
        Comb_color(c3,c4,fx);
      }
      Comb_color(c1,c3,fy);
    }
    Col_sup[R]=c1[R];
    Col_sup[G]=c1[G];
    Col_sup[B]=c1[B];
    Col_sup[F]=c1[F];
    Col_sup[T]=c1[T];
  }
}


int Map_index_to_index(DBL u,DBL v,Image &Ima)
{
int Index,ix,iy;

  ix=(int)( u*(Ima.Larg-1) );  //ix =[0 , Larg-1]
  iy=(int)( v*(Ima.Alt-1) );   //iy =[0 , Alt-1]
  Index=(ix*Ima.Larg)+iy;
  return(Ima.Data[Index]);
}

void Planar_mapping(Vettore Pos,DBL &u,DBL &v)
{

  if (Pos[X]<0)
    u=1.0-modf(fabs(Pos[X]),&am);
  else
    u=modf(fabs(Pos[X]),&am);

  if (Pos[Y]<0)
    v=1.0-modf(fabs(Pos[Y]),&am);
  else
    v=modf(fabs(Pos[Y]),&am);
}


void Spherical_mapping(Vettore Pos,DBL &u,DBL &v)
{
DBL Lun;

  Normalizza(Pos);
  if (Pos[Y]==1.0)
    v=0;
  else
    if (Pos[Y]==-1.0)
      v=1;
    else
      v=0.5 - (atan(Pos[Y]/sqrt(1-sqr(Pos[Y])))/PI);

  Lun= sqrt(Pos[X]*Pos[X] + Pos[Z]*Pos[Z]);
  if (Lun==0.0)
    u=0;
  else
  {
    Pos[X]/=Lun;
    Pos[Z]/=Lun;
    u=(atan2(Pos[Z],Pos[X])+PI)/(2*PI);
  }
}


void Cilindrical_mapping(Vettore Pos,DBL &u,DBL &v)
{
DBL Lun;

  if (Pos[Y]>0)
    v=1.0-modf(fabs(Pos[Y]),&am);
  else
    v=modf(fabs(Pos[Y]),&am);

  Lun=sqrt(Pos[X]*Pos[X] + Pos[Z]*Pos[Z]);
  if (Lun==0.0)
    u=0;
  else
  {
    Pos[X]/=Lun;
    Pos[Z]/=Lun;
    u=atan2(Pos[Z],Pos[X])/(2*PI);
  }

}


int Image_map_planare_text(Vettore Pos,Image &Ima,Tipocolore Col_sup,int index)
{
DBL u,v;

  if (!Ima.Once)
  {
    Planar_mapping(Pos,u,v);
    if (index==TRUE)
      return(Map_index_to_index(u,v,Ima));
    else
      Map_index_to_color(u,v,Ima,Col_sup);
  }
  else
  {
    if ((Pos[X]<=1.0) && (Pos[X]>0.0) && (Pos[Y]<=1.0) && (Pos[Y]>0.0))
    {
      Planar_mapping(Pos,u,v);
      if (index==TRUE)
        return(Map_index_to_index(u,v,Ima));
      else
      Map_index_to_color(u,v,Ima,Col_sup);
    }
    else
    {
      Col_sup[R]=0.0;
      Col_sup[G]=0.0;
      Col_sup[B]=0.0;
      Col_sup[F]=0.0;
      Col_sup[T]=1.0;
    }
  }
  return 0;
}

int Image_map_sferica_text(Vettore Pos,Image &Ima,Tipocolore Col_sup,int index)
{
DBL u,v;

  Spherical_mapping(Pos,u,v);
  if (index==TRUE)
    return(Map_index_to_index(u,v,Ima));
  else
    Map_index_to_color(u,v,Ima,Col_sup);
  return 0;
}


int Image_map_cilindrica_text(Vettore Pos,Image &Ima,Tipocolore Col_sup,int index)
{
DBL u,v;

  if (!Ima.Once)
  {
    Cilindrical_mapping(Pos,u,v);
    if (index==TRUE)
      return(Map_index_to_index(u,v,Ima));
    else
      Map_index_to_color(u,v,Ima,Col_sup);
  }
  else
  {
    if ((Pos[Y]<=1.0) && (Pos[Y]>0.0))
    {
      Cilindrical_mapping(Pos,u,v);
      if (index==TRUE)
        return(Map_index_to_index(u,v,Ima));
      else
      Map_index_to_color(u,v,Ima,Col_sup);
    }
    else
    {
      Col_sup[R]=0.0;
      Col_sup[G]=0.0;
      Col_sup[B]=0.0;
      Col_sup[F]=0.0;
      Col_sup[T]=1.0;
    }
  }
  return 0;
}


void Image_map_bump(Vettore Pos,Image &Ima,Vettore Normale)
{
Vettore p1,p2,p3;
Vettore xprime, yprime, zprime, Temp ,bump_normal;
DBL u,v;
Tipocolore c1,c2,c3;
DBL Length;


  switch (Ima.Proiezione)
  {
    case PLANARE :
      if ((Ima.Once) && ((Pos[X]>1.0) || (Pos[X]<0.0) || (Pos[Y]>1.0) || (Pos[Y]<0.0)) )
        return;
      Planar_mapping(Pos,u,v);
    break;

    case SFERICA :
      Spherical_mapping(Pos,u,v);
    break;

    case CILINDRICA :
      if ((Ima.Once) && ((Pos[Y]>1.0) || (Pos[Y]<0.0)) )
        return;
      Cilindrical_mapping(Pos,u,v);
    break;

    default :
      return;
    break;
  }

  Map_index_to_color(u,v,Ima,c1);

  u-=(1.0/Ima.Larg);
  v+=(1.0/Ima.Alt);

  if (u < 0.0)
    u+= 1.0;
  else
    if (u >= 1.0)
      u -= 1.0;

  if (v < 0.0)
    v += 1.0;
  else
    if (v >= 1.0)
      v -= 1.0;
  Map_index_to_color(u,v,Ima,c2);

  u +=(2-0/Ima.Larg);
  if (u < 0.0)
    u += 1.0;
  else
    if (u >= 1.0 )
      u -= 1.0;
  Map_index_to_color(u,v,Ima,c3);

  p1[X]=0;
  p1[Y]=Ima.Amount*(0.229*c1[R]+0.587*c1[G]+0.114*c1[B]);
  p1[Z]=0;

  p2[X]=0;
  p2[Y]=Ima.Amount*(0.229*c2[R]+0.587*c2[G]+0.114*c2[B]);
  p2[Z]=1;

  p3[X]=1;
  p3[Y]=Ima.Amount*(0.229*c3[R]+0.587*c3[G]+0.114*c3[B]);
  p3[Z]=1;

  Subvet (xprime,p1,p2);
  Subvet (yprime,p3,p2);
  Vetprd (bump_normal, yprime, xprime);
  Normalizza(bump_normal);

  yprime[X]=Normale[X];
  yprime[Y]=Normale[Y];
  yprime[Z]=Normale[Z];
  Temp[X]=0.0;
  Temp[Y]=1.0;
  Temp[Z]=0.0;
  Vetprd(xprime,yprime,Temp);
  Length=Lungvet(xprime);

  if(Length < 1.0e-9)
  {
    if(fabs(Normale[Y] - 1.0)<0.001)
    {
      yprime[X]=0.0; yprime[Y]=1.0; yprime[Z]=0.0;
      xprime[X]=1.0; xprime[Y]=0.0; xprime[Z]=0.0;
      Length = 1.0;
    }
    else
    {
      yprime[X]=0.0; yprime[Y]=-1.0; yprime[Z]=0.0;
      xprime[X]=1.0; xprime[Y]=0.0;  xprime[Z]=0.0;
      Length = 1.0;
    }
  }

  Mulvet(xprime,1.0/Length,xprime);
  Vetprd(zprime,xprime,yprime);
  Normalizza(zprime);
  Mulvet(xprime,bump_normal[X],xprime);
  Mulvet(yprime,bump_normal[Y],yprime);
  Mulvet(zprime,bump_normal[Z],zprime);
  Addvet(Temp,xprime,yprime);
  Addvet(Normale,Temp,zprime);
  Normalizza(Normale);
}

