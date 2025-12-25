#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

static Mat3x3 Tmp;
static Matrix mTmp;
static byte i,j;
static Vettore vTmp;
static DBL Lun;

void Trasf_init(Punttrasf &Trasf)
{
  Trasf = (Punttrasf) imalloc(sizeof(Trasformazione),"Memoria non sufficiente per allocare la trasformazione\n");
  Mat_ident(Trasf->Dir);
  Mat_ident(Trasf->Inv);
}

void Mat_tra(Mat3x3 Matd,Mat3x3 Mats)
{

  for (i=0; i<3; i++)
  {
    for (j=0; j<3; j++)
    {
      Tmp[i][j]=Mats[j][i];
    }
  }

  for (i=0; i<3; i++)
  {
    for (j=0; j<3; j++)
    {
      Matd[i][j]=Tmp[i][j];
    }
  }
}


void Mat_ident(Matrix &Matd)
{
  for (byte i=0; i<3; i++)
  {
    for (byte j=0; j<3; j++)
    {
      if (i==j) Matd.Mat[i][j]=1.0; else Matd.Mat[i][j]=0.0;
    }
  }
  Matd.Trasl[X]=Matd.Trasl[Y]=Matd.Trasl[Z]=0.0;
}


void Mat_prd(Matrix &Matd,Matrix Mat1,Matrix Mat2)
{

  for (i = 0; i < 3; i++)
  {
    mTmp.Mat[i][0] = Mat1.Mat[i][0] * Mat2.Mat[0][0] +
                     Mat1.Mat[i][1] * Mat2.Mat[1][0] +
                     Mat1.Mat[i][2] * Mat2.Mat[2][0];

    mTmp.Mat[i][1] = Mat1.Mat[i][0] * Mat2.Mat[0][1] +
                     Mat1.Mat[i][1] * Mat2.Mat[1][1] +
                     Mat1.Mat[i][2] * Mat2.Mat[2][1];

    mTmp.Mat[i][2] = Mat1.Mat[i][0] * Mat2.Mat[0][2] +
                     Mat1.Mat[i][1] * Mat2.Mat[1][2] +
                     Mat1.Mat[i][2] * Mat2.Mat[2][2];
  }


  mTmp.Trasl[X] = Mat1.Trasl[X] * Mat2.Mat[0][0] +
                  Mat1.Trasl[Y] * Mat2.Mat[1][0] +
                  Mat1.Trasl[Z] * Mat2.Mat[2][0] + Mat2.Trasl[X];

  mTmp.Trasl[Y] = Mat1.Trasl[X] * Mat2.Mat[0][1] +
                  Mat1.Trasl[Y] * Mat2.Mat[1][1] +
                  Mat1.Trasl[Z] * Mat2.Mat[2][1] + Mat2.Trasl[Y];

  mTmp.Trasl[Z] = Mat1.Trasl[X] * Mat2.Mat[0][2] +
                  Mat1.Trasl[Y] * Mat2.Mat[1][2] +
                  Mat1.Trasl[Z] * Mat2.Mat[2][2] + Mat2.Trasl[Z];

  for (i=0; i<3; i++)
  {
    for (j=0; j<3; j++)
    {
      Matd.Mat[i][j]=mTmp.Mat[i][j];
    }
  }

  Matd.Trasl[X]=mTmp.Trasl[X];
  Matd.Trasl[Y]=mTmp.Trasl[Y];
  Matd.Trasl[Z]=mTmp.Trasl[Z];
}


void Mat_inv(Matrix &Matd,Matrix Mat)
{
DBL d;

  Matd.Mat[0][0] = Mat.Mat[1][1]*Mat.Mat[2][2] -
                   Mat.Mat[1][2]*Mat.Mat[2][1];
  Matd.Mat[1][0] = Mat.Mat[1][0]*Mat.Mat[2][2] -
                   Mat.Mat[1][2]*Mat.Mat[2][0];
  Matd.Mat[2][0] = Mat.Mat[1][0]*Mat.Mat[2][1] -
                   Mat.Mat[1][1]*Mat.Mat[2][0];

  Matd.Mat[0][1] = Mat.Mat[0][1]*Mat.Mat[2][2] -
                   Mat.Mat[0][2]*Mat.Mat[2][1];
  Matd.Mat[1][1] = Mat.Mat[0][0]*Mat.Mat[2][2] -
                   Mat.Mat[0][2]*Mat.Mat[2][0];
  Matd.Mat[2][1] = Mat.Mat[0][0]*Mat.Mat[2][1] -
                   Mat.Mat[0][1]*Mat.Mat[2][0];

  Matd.Mat[0][2] = Mat.Mat[0][1]*Mat.Mat[1][2] -
                   Mat.Mat[0][2]*Mat.Mat[1][1];
  Matd.Mat[1][2] = Mat.Mat[0][0]*Mat.Mat[1][2] -
                   Mat.Mat[0][2]*Mat.Mat[1][0];
  Matd.Mat[2][2] = Mat.Mat[0][0]*Mat.Mat[1][1] -
                   Mat.Mat[0][1]*Mat.Mat[1][0];

  d = Mat.Mat[0][0]*Matd.Mat[0][0] -
      Mat.Mat[0][1]*Matd.Mat[1][0] +
      Mat.Mat[0][2]*Matd.Mat[2][0];

  if (fabs(d) < 1.0e-8)
    Messaggio(ERR,"Matrice singolare");

  Matd.Mat[0][0] /= d;
  Matd.Mat[0][2] /= d;
  Matd.Mat[1][1] /= d;
  Matd.Mat[2][0] /= d;
  Matd.Mat[2][2] /= d;

  d = -d;

  Matd.Mat[0][1] /= d;
  Matd.Mat[1][0] /= d;
  Matd.Mat[1][2] /= d;
  Matd.Mat[2][1] /= d;

  Matd.Trasl[X] = -(Matd.Mat[0][0]*Mat.Trasl[X] +
                    Matd.Mat[1][0]*Mat.Trasl[Y] +
                    Matd.Mat[2][0]*Mat.Trasl[Z]);
  Matd.Trasl[Y] = -(Matd.Mat[0][1]*Mat.Trasl[X] +
                    Matd.Mat[1][1]*Mat.Trasl[Y] +
                    Matd.Mat[2][1]*Mat.Trasl[Z]);
  Matd.Trasl[Z] = -(Matd.Mat[0][2]*Mat.Trasl[X] +
                    Matd.Mat[1][2]*Mat.Trasl[Y] +
                    Matd.Mat[2][2]*Mat.Trasl[Z]);
}


void Componi_trasf(Trasformazione &Ris,Trasformazione &T1,Trasformazione &T2)
{
  Mat_prd(Ris.Dir,T1.Dir,T2.Dir);
  Mat_prd(Ris.Inv,T2.Inv,T1.Inv);
}

void Copia_trasf(Trasformazione &Td,Trasformazione &Ts)
{
  Mat_ident(Td.Dir);
  Mat_ident(Td.Inv);
  Componi_trasf(Td,Td,Ts);
}


/*
 * Apply a transformation to a point (translation affects the point).
 */
void Trasforma_punto(Vettore Vetd,Matrix &Trasf,Vettore Vet)
{

  vTmp[X] = Vet[X] * Trasf.Mat[0][0] + Vet[Y] * Trasf.Mat[1][0] +
           Vet[Z] * Trasf.Mat[2][0] + Trasf.Trasl[X];

  vTmp[Y] = Vet[X] * Trasf.Mat[0][1] + Vet[Y] * Trasf.Mat[1][1] +
           Vet[Z] * Trasf.Mat[2][1] + Trasf.Trasl[Y];

  vTmp[Z] = Vet[X] * Trasf.Mat[0][2] + Vet[Y] * Trasf.Mat[1][2] +
           Vet[Z] * Trasf.Mat[2][2] + Trasf.Trasl[Z];

  Vetd[X] = vTmp[X];
  Vetd[Y] = vTmp[Y];
  Vetd[Z] = vTmp[Z];
}

/*
 * Apply transformation to a vector (translations have no effect).
 */
void Trasforma_vettore(Vettore Vet,Matrix &Trasf)
{

  vTmp[X] = Vet[X] * Trasf.Mat[0][0] + Vet[Y] * Trasf.Mat[1][0] +
           Vet[Z] * Trasf.Mat[2][0] ;

  vTmp[Y] = Vet[X] * Trasf.Mat[0][1] + Vet[Y] * Trasf.Mat[1][1] +
           Vet[Z] * Trasf.Mat[2][1] ;

  vTmp[Z] = Vet[X] * Trasf.Mat[0][2] + Vet[Y] * Trasf.Mat[1][2] +
           Vet[Z] * Trasf.Mat[2][2] ;

  Vet[X] = vTmp[X];
  Vet[Y] = vTmp[Y];
  Vet[Z] = vTmp[Z];
}



/*
 * Transform normal -- multiply by the transpose of the given
 * matrix (which is the inverse of the 'desired' transformation).
 */

void Trasforma_normale(Vettore Norm,Matrix &Trasf)
{

  vTmp[X] = Norm[X];
  vTmp[Y] = Norm[Y];
  vTmp[Z] = Norm[Z];

  Norm[X] = vTmp[X]*Trasf.Mat[0][0] + vTmp[Y]*Trasf.Mat[0][1] +
            vTmp[Z]*Trasf.Mat[0][2];
  Norm[Y] = vTmp[X]*Trasf.Mat[1][0] + vTmp[Y]*Trasf.Mat[1][1] +
            vTmp[Z]*Trasf.Mat[1][2];
  Norm[Z] = vTmp[X]*Trasf.Mat[2][0] + vTmp[Y]*Trasf.Mat[2][1] +
            vTmp[Z]*Trasf.Mat[2][2];

  Normalizza(Norm);
}

/*
 * Transform "ray" by transforming the origin point and direction vector.
 */
DBL Trasforma_raggio(Raggio &Ray,Matrix &Trasf)
{

  Trasforma_punto(Ray.Start,Trasf,Ray.Start);
  Trasforma_vettore(Ray.Direzione,Trasf);
  Lun=Lungvet(Ray.Direzione);
  Mulvet(Ray.Direzione,1/Lun,Ray.Direzione);
  return(Lun);
}

void Componi_traslazione(Trasformazione &Trasf,Vettore Vet)
{
  Mat_ident(Trasf.Dir);
  Trasf.Dir.Trasl[X] = Vet[X];
  Trasf.Dir.Trasl[Y] = Vet[Y];
  Trasf.Dir.Trasl[Z] = Vet[Z];

  Mat_ident(Trasf.Inv);
  Trasf.Inv.Trasl[X] = 0.0 - Vet[X];
  Trasf.Inv.Trasl[Y] = 0.0 - Vet[Y];
  Trasf.Inv.Trasl[Z] = 0.0 - Vet[Z];

}

void Componi_scala(Trasformazione &Trasf,Vettore Vet)
{
  Mat_ident(Trasf.Dir);
  Trasf.Dir.Mat[0][0] = Vet[X];
  Trasf.Dir.Mat[1][1] = Vet[Y];
  Trasf.Dir.Mat[2][2] = Vet[Z];

  Mat_ident(Trasf.Inv);
  Trasf.Inv.Mat[0][0] = 1.0 / Vet[X];
  Trasf.Inv.Mat[1][1] = 1.0 / Vet[Y];
  Trasf.Inv.Mat[2][2] = 1.0 / Vet[Z];
}

void Componi_rotazione(Trasformazione &Trasf,Vettore Vet)
{
Matrix Mat;
Vettore Vector;
register DBL cosx, cosy, cosz, sinx, siny, sinz;

  Mulvet(Vector,PI/180.0,Vet);
  cosx = cos (Vector[X]);
  sinx = sin (Vector[X]);
  cosy = cos (Vector[Y]);
  siny = sin (Vector[Y]);
  cosz = cos (Vector[Z]);
  sinz = sin (Vector[Z]);
  Mat_ident(Trasf.Dir);
  Mat_ident(Trasf.Inv);

  Mat_ident(Mat);
  Mat.Mat[1][1] = cosx;
  Mat.Mat[2][2] = cosx;
  Mat.Mat[1][2] = sinx;
  Mat.Mat[2][1] = 0.0 - sinx;
  Mat_prd(Trasf.Dir,Trasf.Dir,Mat);
  Mat_tra(Mat.Mat,Mat.Mat);
  Mat_prd(Trasf.Inv,Mat,Trasf.Inv);

  Mat_ident(Mat);
  Mat.Mat[0][0] = cosy;
  Mat.Mat[2][2] = cosy;
  Mat.Mat[0][2] = 0.0 - siny;
  Mat.Mat[2][0] = siny;
  Mat_prd(Trasf.Dir,Trasf.Dir,Mat);
  Mat_tra(Mat.Mat,Mat.Mat);
  Mat_prd(Trasf.Inv,Mat,Trasf.Inv);

  Mat_ident(Mat);
  Mat.Mat[0][0] = cosz;
  Mat.Mat[1][1] = cosz;
  Mat.Mat[0][1] = sinz;
  Mat.Mat[1][0] = 0.0 - sinz;
  Mat_prd(Trasf.Dir,Trasf.Dir,Mat);
  Mat_tra(Mat.Mat,Mat.Mat);
  Mat_prd(Trasf.Inv,Mat,Trasf.Inv);
}

void Componi_rotazione_su_asse(Trasformazione &Trasf,Vettore Vet,DBL ang)
{
 DBL l, cosx, sinx;
 Matrix Mat;

  l=Lungvet(Vet);
  Mulvet(Vet,1.0/l,Vet);

  Mat_ident(Trasf.Dir);
  Mat_ident(Trasf.Inv);
  Mat_ident(Mat);

  cosx = cos(ang*PI/180.0);
  sinx = sin(ang*PI/180.0);

  Mat.Mat[0][0] = Vet[X] * Vet[X] + cosx * (1.0 - Vet[X] * Vet[X]);
  Mat.Mat[0][1] = Vet[X] * Vet[Y] * (1.0 - cosx) + Vet[Z] * sinx;
  Mat.Mat[0][2] = Vet[X] * Vet[Z] * (1.0 - cosx) - Vet[Y] * sinx;

  Mat.Mat[1][0] = Vet[X] * Vet[Y] * (1.0 - cosx) - Vet[Z] * sinx;
  Mat.Mat[1][1] = Vet[Y] * Vet[Y] + cosx * (1.0 - Vet[Y] * Vet[Y]);
  Mat.Mat[1][2] = Vet[Y] * Vet[Z] * (1.0 - cosx) + Vet[X] * sinx;

  Mat.Mat[2][0] = Vet[X] * Vet[Z] * (1.0 - cosx) + Vet[Y] * sinx;
  Mat.Mat[2][1] = Vet[Y] * Vet[Z] * (1.0 - cosx) - Vet[X] * sinx;
  Mat.Mat[2][2] = Vet[Z] * Vet[Z] + cosx * (1.0 - Vet[Z] * Vet[Z]);

  Mat_prd(Trasf.Dir,Trasf.Dir,Mat);
  Mat_tra(Mat.Mat,Mat.Mat);
  Mat_prd(Trasf.Inv,Mat,Trasf.Inv);
}


void Componi_matrix(Trasformazione &Trasf)
{
  Mat_inv(Trasf.Inv,Trasf.Dir);
}
