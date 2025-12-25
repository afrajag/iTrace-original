#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "material.h"

extern DBL *Sintab;
extern DBL *Rtable;
extern short *Hashtable;
extern DBL Frequenze[MAX_NUMBER_OF_WAVES];
extern Vettore Sorgenti[MAX_NUMBER_OF_WAVES];

unsigned short Crctab[256] =
  {
  0x0000, 0xc0c1, 0xc181, 0x0140, 0xc301, 0x03c0, 0x0280, 0xc241,
  0xc601, 0x06c0, 0x0780, 0xc741, 0x0500, 0xc5c1, 0xc481, 0x0440,
  0xcc01, 0x0cc0, 0x0d80, 0xcd41, 0x0f00, 0xcfc1, 0xce81, 0x0e40,
  0x0a00, 0xcac1, 0xcb81, 0x0b40, 0xc901, 0x09c0, 0x0880, 0xc841,
  0xd801, 0x18c0, 0x1980, 0xd941, 0x1b00, 0xdbc1, 0xda81, 0x1a40,
  0x1e00, 0xdec1, 0xdf81, 0x1f40, 0xdd01, 0x1dc0, 0x1c80, 0xdc41,
  0x1400, 0xd4c1, 0xd581, 0x1540, 0xd701, 0x17c0, 0x1680, 0xd641,
  0xd201, 0x12c0, 0x1380, 0xd341, 0x1100, 0xd1c1, 0xd081, 0x1040,
  0xf001, 0x30c0, 0x3180, 0xf141, 0x3300, 0xf3c1, 0xf281, 0x3240,
  0x3600, 0xf6c1, 0xf781, 0x3740, 0xf501, 0x35c0, 0x3480, 0xf441,
  0x3c00, 0xfcc1, 0xfd81, 0x3d40, 0xff01, 0x3fc0, 0x3e80, 0xfe41,
  0xfa01, 0x3ac0, 0x3b80, 0xfb41, 0x3900, 0xf9c1, 0xf881, 0x3840,
  0x2800, 0xe8c1, 0xe981, 0x2940, 0xeb01, 0x2bc0, 0x2a80, 0xea41,
  0xee01, 0x2ec0, 0x2f80, 0xef41, 0x2d00, 0xedc1, 0xec81, 0x2c40,
  0xe401, 0x24c0, 0x2580, 0xe541, 0x2700, 0xe7c1, 0xe681, 0x2640,
  0x2200, 0xe2c1, 0xe381, 0x2340, 0xe101, 0x21c0, 0x2080, 0xe041,
  0xa001, 0x60c0, 0x6180, 0xa141, 0x6300, 0xa3c1, 0xa281, 0x6240,
  0x6600, 0xa6c1, 0xa781, 0x6740, 0xa501, 0x65c0, 0x6480, 0xa441,
  0x6c00, 0xacc1, 0xad81, 0x6d40, 0xaf01, 0x6fc0, 0x6e80, 0xae41,
  0xaa01, 0x6ac0, 0x6b80, 0xab41, 0x6900, 0xa9c1, 0xa881, 0x6840,
  0x7800, 0xb8c1, 0xb981, 0x7940, 0xbb01, 0x7bc0, 0x7a80, 0xba41,
  0xbe01, 0x7ec0, 0x7f80, 0xbf41, 0x7d00, 0xbdc1, 0xbc81, 0x7c40,
  0xb401, 0x74c0, 0x7580, 0xb541, 0x7700, 0xb7c1, 0xb681, 0x7640,
  0x7200, 0xb2c1, 0xb381, 0x7340, 0xb101, 0x71c0, 0x7080, 0xb041,
  0x5000, 0x90c1, 0x9181, 0x5140, 0x9301, 0x53c0, 0x5280, 0x9241,
  0x9601, 0x56c0, 0x5780, 0x9741, 0x5500, 0x95c1, 0x9481, 0x5440,
  0x9c01, 0x5cc0, 0x5d80, 0x9d41, 0x5f00, 0x9fc1, 0x9e81, 0x5e40,
  0x5a00, 0x9ac1, 0x9b81, 0x5b40, 0x9901, 0x59c0, 0x5880, 0x9841,
  0x8801, 0x48c0, 0x4980, 0x8941, 0x4b00, 0x8bc1, 0x8a81, 0x4a40,
  0x4e00, 0x8ec1, 0x8f81, 0x4f40, 0x8d01, 0x4dc0, 0x4c80, 0x8c41,
  0x4400, 0x84c1, 0x8581, 0x4540, 0x8701, 0x47c0, 0x4680, 0x8641,
  0x8201, 0x42c0, 0x4380, 0x8341, 0x4100, 0x81c1, 0x8081, 0x4040
  };

void Initialize_noise ()
{
register int i = 0;

  Init_colormap();
  Init_slopemap();
  Initrtable();

  for (i=0; i<MAX_NUMBER_OF_WAVES ;i++)
  {
    Dnoise(Sorgenti[i],(DBL)i,0.0,0.0);
    Normalizza(Sorgenti[i]);
    Frequenze[i]=random(32767);
    Frequenze[i]=((int)(Frequenze[i]) & RNDMASK);
    Frequenze[i]=Frequenze[i]/RNDDIVISOR;
    Frequenze[i]+=0.01;
    //Frequenze[i]=( (int)( (random(32767)) ) && RNDMASK) / RNDDIVISOR + 0.01;
  }

  if ((Sintab = (DBL *)malloc(SINTABSIZE * sizeof(DBL))) == NULL)
  { printf("Non posso allocare la tavola dei seni\n");
    exit(EXIT_FAILURE);
  }

  for (i = 0 ; i < SINTABSIZE ; i++)
    Sintab[i] = sin(i/(DBL)SINTABSIZE * (3.14159265359 * 2.0));

}

void Inittexturetable()
{
int i, j, Temp;

  srand(0);

  if ((Hashtable = (short int *) malloc(4096*sizeof(short int))) == NULL)
  { printf("Non posso allocare la tavola Hash\n");
    exit(EXIT_FAILURE);
  }

  for (i = 0; i < 4096; i++) Hashtable[i] = i;
  for (i = 4095; i >= 0; i--)
  {
    j = rand() % 4096;
    Temp = Hashtable[i];
    Hashtable[i] = Hashtable[j];
    Hashtable[j] = Temp;
  }
}


void Initrtable()
{
int i;
Vettore Rp;

  Inittexturetable();

  if ((Rtable = (DBL *)malloc(MAXSIZE * sizeof(DBL))) == NULL)
  { printf("Non posso allocare la Texturetable\n");
    exit(EXIT_FAILURE);
  }

  for (i = 0; i < MAXSIZE; i++)
  {
    Rp[X] = Rp[Y] = Rp[Z] = (DBL)i;
    Rtable[i] = (unsigned int) Rv(Rp) * REALSCALE - 1.0;
  }
}

int Rv(Vettore v)
{
  v[X] *= .12345;
  v[Y] *= .12345;
  v[Z] *= .12345;

  return (Crc16((char *) v, sizeof(Vettore)));
}


int Crc16(register char *Buf, register int Count)
{
register unsigned short Crc = 0;

  while (Count--)
    Crc = (Crc >> 8) ^ Crctab[ (unsigned char) (Crc ^ *Buf++) ];

  return ((int) Crc);
}


DBL Noise(DBL x, DBL y,DBL z)
{
DBL *mp;
long ix, iy, iz, jx, jy, jz;
int ixiy_hash, ixjy_hash, jxiy_hash, jxjy_hash;

DBL sx, sy, sz, tx, ty, tz;
DBL sum;

DBL x_ix, x_jx, y_iy, y_jy, z_iz, z_jz, txty, sxty, txsy, sxsy;

  x -= MINX;
  y -= MINY;
  z -= MINZ;

  ix = (long)x; iy = (long)y; iz = (long)z;
  jx = ix + 1; jy = iy + 1; jz = iz + 1;

  sx = SCURVE(x - ix); sy = SCURVE(y - iy); sz = SCURVE(z - iz);

  tx = 1.0 - sx; ty = 1.0 - sy; tz = 1.0 - sz;

  x_ix = x - ix;
  x_jx = x - jx;
  y_iy = y - iy;
  y_jy = y - jy;
  z_iz = z - iz;
  z_jz = z - jz;
  txty = tx * ty;
  sxty = sx * ty;
  txsy = tx * sy;
  sxsy = sx * sy;
  ixiy_hash = Hash2d ( ix, iy );
  jxiy_hash = Hash2d ( jx, iy );
  ixjy_hash = Hash2d ( ix, jy );
  jxjy_hash = Hash2d ( jx, jy );

  mp = &Rtable[(int) Hash1d(ixiy_hash, iz ) & 0xFF];
  sum = INCRSUMP(mp,(txty*tz), x_ix, y_iy, z_iz);

  mp = &Rtable[(int) Hash1d( jxiy_hash, iz ) & 0xFF];
  sum += INCRSUMP(mp,(sxty*tz), x_jx, y_iy, z_iz);

  mp = &Rtable[(int) Hash1d( ixjy_hash, iz ) & 0xFF];
  sum += INCRSUMP(mp,(txsy*tz), x_ix, y_jy, z_iz);

  mp = &Rtable[(int) Hash1d( jxjy_hash, iz ) & 0xFF];
  sum += INCRSUMP(mp,(sxsy*tz), x_jx, y_jy, z_iz);

  mp = &Rtable[(int) Hash1d( ixiy_hash, jz ) & 0xFF];
  sum += INCRSUMP(mp,(txty*sz), x_ix, y_iy, z_jz);

  mp = &Rtable[(int) Hash1d( jxiy_hash, jz ) & 0xFF];
  sum += INCRSUMP(mp,(sxty*sz), x_jx, y_iy, z_jz);

  mp = &Rtable[(int) Hash1d( ixjy_hash, jz ) & 0xFF];
  sum += INCRSUMP(mp,(txsy*sz), x_ix, y_jy, z_jz);

  mp = &Rtable[(int) Hash1d( jxjy_hash, jz ) & 0xFF];
  sum += INCRSUMP(mp,(sxsy*sz), x_jx, y_jy, z_jz);

  sum = sum + 0.5;          /* range at this point -0.5 - 0.5... */

  if (sum < 0.0)
    sum = 0.0;
  if (sum > 1.0)
    sum = 1.0;

  return (sum);
}



void Dnoise(Vettore Result,DBL x,DBL y,DBL z)
{
DBL *mp;
long ix, iy, iz, jx, jy, jz;
int ixiy_hash, ixjy_hash, jxiy_hash, jxjy_hash;
DBL px, py, pz, s;
DBL sx, sy, sz, tx, ty, tz;
DBL txty, sxty, txsy, sxsy;

  x -= MINX;
  y -= MINY;
  z -= MINZ;

  ix = (long)x; iy = (long)y; iz = (long)z;
  jx = ix + 1; jy = iy + 1; jz = iz + 1;

  sx = SCURVE(x - ix); sy = SCURVE(y - iy); sz = SCURVE(z - iz);

  tx = 1.0 - sx; ty = 1.0 - sy; tz = 1.0 - sz;

  txty = tx * ty;
  sxty = sx * ty;
  txsy = tx * sy;
  sxsy = sx * sy;
  ixiy_hash = Hash2d ( ix, iy );
  jxiy_hash = Hash2d ( jx, iy );
  ixjy_hash = Hash2d ( ix, jy );
  jxjy_hash = Hash2d ( jx, jy );

  mp = &Rtable[(int) Hash1d( ixiy_hash, iz ) & 0xFF];
  px = x-ix;  py = y-iy;  pz = z-iz;
  s = txty*tz;
  Result[X] = INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Y] = INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Z] = INCRSUMP(mp,s,px,py,pz);

  mp = &Rtable[(int) Hash1d( jxiy_hash, iz ) & 0xFF];
  px = x-jx;
  s = sxty*tz;
  Result[X] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Y] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Z] += INCRSUMP(mp,s,px,py,pz);

  mp = &Rtable[(int) Hash1d( jxjy_hash, iz ) & 0xFF];
  py = y-jy;
  s = sxsy*tz;
  Result[X] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Y] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Z] += INCRSUMP(mp,s,px,py,pz);

  mp = &Rtable[(int) Hash1d( ixjy_hash, iz ) & 0xFF];
  px = x-ix;
  s = txsy*tz;
  Result[X] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Y] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Z] += INCRSUMP(mp,s,px,py,pz);

  mp = &Rtable[(int) Hash1d( ixjy_hash, jz ) & 0xFF];
  pz = z-jz;
  s = txsy*sz;
  Result[X] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Y] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Z] += INCRSUMP(mp,s,px,py,pz);

  mp = &Rtable[(int) Hash1d( jxjy_hash, jz ) & 0xFF];
  px = x-jx;
  s = sxsy*sz;
  Result[X] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Y] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Z] += INCRSUMP(mp,s,px,py,pz);

  mp = &Rtable[(int) Hash1d( jxiy_hash, jz ) & 0xFF];
  py = y-iy;
  s = sxty*sz;
  Result[X] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Y] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Z] += INCRSUMP(mp,s,px,py,pz);

  mp = &Rtable[(int) Hash1d( ixiy_hash, jz ) & 0xFF];
  px = x-ix;
  s = txty*sz;
  Result[X] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Y] += INCRSUMP(mp,s,px,py,pz);
  mp += 4;
  Result[Z] += INCRSUMP(mp,s,px,py,pz);
}


DBL Turbulence (DBL x,DBL y,DBL z,DBL Omega,DBL Lambda,int Octaves)
{
int i;
DBL l, o, Value, Tempx, Tempy, Tempz;

  Value = Noise(x, y, z);
  l = Lambda;
  o = Omega;
  for (i = 2; i <= Octaves; i++)
  {
    Tempx = l * x;
    Tempy = l * y;
    Tempz = l * z;
    Value += o * Noise(Tempx, Tempy, Tempz);
    if (i < Octaves)
    {
      l *= Lambda;
      o *= Omega;
    }
  }
  return (Value);
}


void Dturbulence (Vettore Result,DBL x,DBL y,DBL z,DBL Omega,DBL Lambda,int Octaves)
{
int i;
DBL l, o;
Vettore Value, Temp;

  Result[X] = 0.0;
  Result[Y] = 0.0;
  Result[Z] = 0.0;

  Value[X] = Value[Y] = Value[Z] = 0.0;

  Dnoise(Result, x,y,z);

  l = Lambda;
  o = Omega;
  for (i = 2; i <= Octaves; i++)
  {
    Temp[X] = l * x;
    Temp[Y] = l * y;
    Temp[Z] = l * z;

    Dnoise(Value, Temp[X], Temp[Y], Temp[Z]);
    Result[X] += o * Value[X];
    Result[Y] += o * Value[Y];
    Result[Z] += o * Value[Z];
    if (i < Octaves)
    {
      l *= Lambda;
      o *= Omega;
    }
  }
}

DBL Cycloidal (DBL Value)
{
register int Indx;

  if (Value >= 0.0)
  {
    Indx = (int)((Value - floor (Value)) * SINTABSIZE);
    return (Sintab [Indx]);
  }
  else
  {
    Indx = (int)((0.0 - (Value + floor (0.0 - Value))) * SINTABSIZE);
    return (0.0 - Sintab [Indx]);
  }
}

DBL Triangle_wave (DBL Value)
{
register DBL Offset,Temp1;

  if (Value >= 0.0) Offset = Value - floor(Value);
  else
  {
    Temp1 = -1.0 - floor(fabs(Value));
    Offset = Value - Temp1;
  }
  if (Offset >= 0.5) return (2.0 * (1.0 - Offset));
  else return (2.0 * Offset);
}



int Check_image_opacity(Puntimage im)
{
int i;

  if (im->Once)
    return FALSE;

  if (im->Pal_tipo==PALETTED)
  {
    for (i=0;i<im->Num_col;i++)
      if (im->Palette[i][F]>1.0e-5)
        return FALSE;
  }
  else
  {
    if (im->Global_filter>1.0e-5)
      return FALSE;
  }
  return TRUE;
}


int Check_cmap_opacity(Puntmap map,int num)
{
int i;

  for (i=0;i<num;i++)
  {
    if ((map[i].vals.col[F]>1.0e-5) || (map[i].vals.col[T]>1.0e-5))
      return FALSE;
  }
  return TRUE;
}

int Check_patt_opacity(Puntpattern Patt)
{
Puntpattern scan;
int tipo,i;

  scan=Patt;
  while (scan!=NULL)
  {
    tipo=scan->patt.Patt3d;
    if (tipo&PATT_MAPPED)
    {
      tipo-=PATT_MAPPED;
      switch(tipo)
      {
        case BI_PATT:
        case COLOR_MAPPED:
          for (i=0;i<scan->numcmap;i++)
          {
            if (Check_patt_opacity(scan->Colormap[i].vals.patt)==FALSE)
              return FALSE;
          }
          return TRUE;
        break;
      }
    }
    else
    {
      switch(scan->patt.Patt3d)
      {
        case NOPATT:
          if ((scan->Color[F]<1.0e-5) && (scan->Color[T]<1.0e-5))
            return TRUE;
        break;
        case BI_PATT:
          if (
               (scan->Colore1[F]<1.0e-5)&&(scan->Colore2[F]<1.0e-5)&&(scan->Colore3[F]<1.0e-5)&&
               (scan->Colore1[T]<1.0e-5)&&(scan->Colore2[T]<1.0e-5)&&(scan->Colore3[T]<1.0e-5)
             )
            return TRUE;
        break;

        case COLOR_MAPPED:
          if (Check_cmap_opacity(scan->Colormap,scan->numcmap)==TRUE)
            return TRUE;
        break;

        case IMAGE_MAP:
          if (Check_image_opacity(scan->Imagemap)==TRUE)
            return TRUE;
        break;
      }
    }

    scan=scan->Next_pattern;
  }
  return FALSE;
}


int Check_text_opacity(Punttile Text)
{
int i;

  switch(Text->Tipo)
  {
    case MATERIAL_MAP :
      for(i=0;i<Text->Num_tile;i++)
      {
        if (Check_text_opacity(Text->Tiles[i])==FALSE)
          return FALSE;
      }
    break;
    case NOTILE:
      if (Check_patt_opacity(Text->Pattern)==FALSE)
          return FALSE;
    break;
    default :
    break;
  }
  return TRUE;
}

int Check_obj_opacity(Tipoprimitiva Prim)
{
Tipoprimitiva scan;

  switch (Prim->Tipo)
  {
    case CSG:
      scan=Prim->Def.Def_CSG->Primitive;
      while (scan!=NULL)
      {
        if (Check_obj_opacity(scan)==FALSE)
        {
          return FALSE;
        }
        scan=scan->Prossima_prim;
      }
    break;
    default :
      return (Check_text_opacity(Prim->Texture));
    break;
  }
  return TRUE;
}
