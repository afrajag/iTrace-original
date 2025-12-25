#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "tga.h"


void Load_TGA(Image &Immagine)
{
TGAHeader Header;
int flip,ind;
int bytepp,c,i,j,x,y,cmapstart,cmaplen,Dimensione;
int rlecount=0,rle=0,rle_bpp;
FILE *FileTGA;
unsigned char rle_byte[4];

  if ((FileTGA = fopen(Immagine.Nome, "rb")) == NULL)
  {
     printf("\nNon posso aprire il file %s .\n",Immagine.Nome);
     exit(EXIT_FAILURE);
  }
  fread(&Header,18,1,FileTGA);

  cmapstart=(Header.cmapstart_hi<<8)+Header.cmapstart_lo;
  cmaplen  =(Header.cmaplen_hi<<8)  +Header.cmaplen_lo;

  for (i=0;i<Header.idlen;i++) fgetc(FileTGA);

  switch(Header.tipo)
  {
    case 1:
    case 9:
      bytepp=1;
      Immagine.Pal_tipo=PALETTED;
      Immagine.Palette=(Pal_col *)imalloc(256*sizeof(Pal_col),"\nMemoria insufficiente per allocare la palette\n");
    break;
    case 2:
    case 10:
      bytepp=3;
      Immagine.Pal_tipo=TRUE_COLOR;
    break;
    default:
     Messaggio(ERR,"\n%s : File TGA di tipo non supportato",Immagine.Nome);
   break;
  }

  if(Header.cmap)  // HA LA COLORMAP
  {
    int numbytecmap;
    unsigned char tmp[4];

    if(cmapstart+cmaplen>256)
      Messaggio(ERR,"\nFile TGA %s corrotto.",Immagine.Nome);
    if(Header.cmapdepth!=16 && Header.cmapdepth!=24 && Header.cmapdepth!=32)
      Messaggio(ERR,"\nFile TGA %s corrotto.",Immagine.Nome);

    numbytecmap=Header.cmapdepth/8;

    if(Header.tipo==2 || Header.tipo==10)       //TRUE COLOR
    {
      // SALTA LA COLORMAP
      for(i=0;i<cmaplen;i++)
        fread(tmp,numbytecmap,1,FileTGA);
    }
    else
    {
      //LEGGI LA COLORMAP
      for(i=0;i<cmaplen;i++)
      {
        fread(tmp,numbytecmap,1,FileTGA);
        switch(Header.cmapdepth)
        {
          case 16:
            c=((tmp[1]<<8)|tmp[0]);
            Immagine.Palette[i][R]=(( c     &31)*255)/31;
            Immagine.Palette[i][G]=(((c>> 5)&31)*255)/31;
            Immagine.Palette[i][B]=(((c>>10)&31)*255)/31;
            Immagine.Palette[i][F]=Immagine.Palette[i][T]=0.0;
          break;
          case 24:
            Immagine.Palette[i][R]=tmp[0];
            Immagine.Palette[i][G]=tmp[1];
            Immagine.Palette[i][B]=tmp[2];
            Immagine.Palette[i][F]=Immagine.Palette[i][T]=0.0;
          break;
          case 32:
            Immagine.Palette[i][R]=tmp[3];
            Immagine.Palette[i][G]=tmp[2];
            Immagine.Palette[i][B]=tmp[1];
            Immagine.Palette[i][F]=tmp[0];
            Immagine.Palette[i][T]=0.0;
          break;
        }
      }
    }
  }


  Immagine.Larg=(Header.larg_hi<<8) +Header.larg_lo;
  Immagine.Alt=(Header.alt_hi<<8) +Header.alt_lo;

  Dimensione=Immagine.Larg*Immagine.Alt*bytepp;
  Immagine.Data = (byte *) imalloc(sizeof(byte)*Dimensione,"\nMemoria insufficiente per allocare l'immagine\n");

  flip=(Header.desc&32)?0:1;
  printf("\rLoading %s. TGA tipo %d\n",Immagine.Nome,Header.tipo);
  switch(Header.tipo)
  {
    case 1:
    case 2:
      /* uncompressed */
      ind=0;
      for(y=0;y<Immagine.Alt;y++)
      {
        fread(&(Immagine.Data[ind]),(Header.tipo==2)?3:1,Immagine.Larg,FileTGA);
        ind+=(bytepp*Immagine.Larg);
      }
    break;

    case 9: case 10:      // COMPRESSA
      rlecount=0;
      rle_bpp=(Header.tipo==10)?3:1;         /* physical bytes per pixel */
      ind=0;
      for(y=0;y<Immagine.Alt;y++)
      {
        for(x=0;x<Immagine.Larg;x++)
        {
          c=fgetc(FileTGA);
          rle=(c&128)?TRUE:FALSE;
          rlecount=(c&127)+1;
          if(rle)
          {
            fread(rle_byte,rle_bpp,1,FileTGA);
            for(i=0;i<rlecount;i++)
            {
              for (j=0;j<rle_bpp; j++)
              {
                Immagine.Data[ind]=rle_byte[j];
                ind++;
              }
              x++;
            }
          }
          else
          {
            for(i=0;i<rlecount;i++)
            {
              fread(rle_byte,rle_bpp,1,FileTGA);
              for (j=0;j<rle_bpp; j++)
              {
                Immagine.Data[ind]=rle_byte[j];
                ind++;
              }
              x++;
            }
          }
        }
      }
    break;
  }

  fclose(FileTGA);
}

