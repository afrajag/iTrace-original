#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "bmp.h"

void Load_BMP(Image &Immagine)
{
BITMAPFILEHEADER  Header;
BITMAPINFOHEADER  Info;
FILE *FileBMP;
unsigned char ch,ch1,ch2;
long int Dimensione,i,j,nb,r,c,a;

  if ((FileBMP = fopen(Immagine.Nome, "rb")) == NULL)
    Messaggio(ERR,"Non posso aprire il file %s .\n",Immagine.Nome);
  
#ifdef __WATCOMC__
  // Legge file header
  fread(&Header,1,sizeof(Header), FileBMP);
  // Legge info header
  fread(&Info,1,sizeof(Info), FileBMP);
#endif

#ifdef _MSC_VER
  // Legge file header
  fread(&(Header.type),1,2, FileBMP);
  fread(&(Header.size),1,4, FileBMP);
  fread(&(Header.reserved1),1,2, FileBMP);
  fread(&(Header.reserved2),1,2, FileBMP);
  fread(&(Header.offbits),1,4, FileBMP);

  // Legge info header
  fread(&(Info.size),1,4, FileBMP);
  fread(&(Info.width),1,4, FileBMP);
  fread(&(Info.height),1,4, FileBMP);
  fread(&(Info.planes),1,2, FileBMP);
  fread(&(Info.bitcount),1,2, FileBMP);
  fread(&(Info.compression),1,4, FileBMP);
  fread(&(Info.sizeimage),1,4, FileBMP);
  fread(&(Info.xpelspermeter),1,4, FileBMP);
  fread(&(Info.ypelspermeter),1,4, FileBMP);
  fread(&(Info.clrused),1,4, FileBMP);
  fread(&(Info.clrimportant),1,4, FileBMP);

#endif

  // Controlla che si tratti di un file bitmap
  if (Header.type != BM_FILETYPE)
    Messaggio(ERR,"Il file %s non e' un file BMP.\n",Immagine.Nome);
   
  if (Info.compression!=0)
    Messaggio(ERR,"Compressione nei file BMP non supportata : %d\n",Info.compression);
    
  Immagine.Larg=Info.width;
  Immagine.Alt=Info.height;


  //alloca la palette
  switch (Info.bitcount)
  {
    case 16:
    case 24:
      Dimensione=Immagine.Larg*Immagine.Alt*3;
      Immagine.Pal_tipo=TRUE_COLOR;
      //alloca i dati
      Immagine.Data = (byte *) imalloc(sizeof(byte)*Dimensione,"\nMemoria insufficiente per allocare l'immagine\n");
    break;
    case 8:
    case 4:
    case 1:
      Dimensione=Immagine.Larg*Immagine.Alt;
      Immagine.Pal_tipo=PALETTED;
      Immagine.Num_col=Info.clrused;
      if ((Info.bitcount==8) && (Immagine.Num_col==0))
        Immagine.Num_col=256;
      //alloca la palette
      Immagine.Palette=(Pal_col *)imalloc(Immagine.Num_col*sizeof(Pal_col),"\nMemoria insufficiente per allocare la palette\n");
      //legge la palette
      for (i=0; i<Immagine.Num_col;i++)
      {
        fread(&ch,1,1, FileBMP);
        Immagine.Palette[i][R]=ch;
        fread(&ch,1,1, FileBMP);
        Immagine.Palette[i][G]=ch;
        fread(&ch,1,1, FileBMP);
        Immagine.Palette[i][B]=ch;
        Immagine.Palette[i][F]=Immagine.Palette[i][T]=0.0;
      }
      //alloca i dati
      Immagine.Data = (byte *) imalloc(sizeof(byte)*Dimensione,"\nMemoria insufficiente per allocare l'immagine %s\n");
      printf("\rLoading %s %d bit/pixel ",Immagine.Nome,Info.bitcount);
      printf("%d colors\n",Info.clrused);

    break;
    default:
      Messaggio(ERR,"Numero di bit/pixel non supportato : %d\n",Info.bitcount);
    break;
  }

  //legge i dati
  fseek(FileBMP, Header.offbits, SEEK_SET);

  if ((Info.bitcount==16) || (Info.bitcount==24))
  {
    if (Info.bitcount==16)
      nb=Info.sizeimage/(2*Immagine.Alt);
    else
      nb=Info.sizeimage/(3*Immagine.Alt);

    i=0;

    for (r=0; r<Immagine.Alt; r++)
    {
      j=0;
      for (c=0; c<nb; c++)
      {
        if (j<Immagine.Larg)
        {
          switch(Info.bitcount)
          {
            case 16:
              fread(&ch, sizeof(unsigned char), 1, FileBMP);
              fread(&ch1, sizeof(unsigned char), 1, FileBMP);
              Immagine.Data[i]=(byte)((ch & 31) << 3);  //BLUE
              i++;
              Immagine.Data[i]=(byte)( ((ch1 & 3)  << 6) + ((ch & 224 ) >> 2) );
              i++;
              Immagine.Data[i]=(byte)((ch1 & 124) << 1);
              i++; j++;
            break;
            case 24:
              fread(&ch, sizeof(unsigned char), 1, FileBMP);
              fread(&ch1, sizeof(unsigned char), 1, FileBMP);
              fread(&ch2, sizeof(unsigned char), 1, FileBMP);
              Immagine.Data[i]=(byte)ch;
              i++;
              Immagine.Data[i]=(byte)ch1;
              i++;
              Immagine.Data[i]=(byte)ch2;
              i++; j++;
            break;
          }
        }
        else
        {
          switch(Info.bitcount)
          {
            case 16:
              fread(&ch, sizeof(unsigned char), 1, FileBMP);
              fread(&ch1, sizeof(unsigned char), 1, FileBMP);
            break;
            case 24:
              fread(&ch, sizeof(unsigned char), 1, FileBMP);
              fread(&ch1, sizeof(unsigned char), 1, FileBMP);
              fread(&ch2, sizeof(unsigned char), 1, FileBMP);
            break;
          }
        }
      }
    }
  }
  else
  {
    nb=(Info.sizeimage/Immagine.Alt);
    i=0;
    for (r=0; r<Immagine.Alt; r++)
    {
      j=0;
      for (c=0; c<nb; c++)
      {
        fread(&ch, sizeof(unsigned char), 1, FileBMP);
        switch(Info.bitcount)
        {
          case 1:
            for (a=0; a<8 ; a++)
            {
              if (j<Immagine.Larg)
              {
                Immagine.Data[i]=(byte)((ch & (128 >> (a) )) >> (7-a) );
                i++; j++;
              }
            }
          break;
          case 4:
            for (a=0; a<2 ; a++)
            {
              if (j<Immagine.Larg)
              {
                Immagine.Data[i]=(byte)((ch & (0xf0 >> (4*a))) >> (-4*(a-1)) );
                i++; j++;
              }
            }
          break;
          case 8:
            if (j<Immagine.Larg)
            {
              Immagine.Data[i]=(byte)ch;
              i++; j++;
            }
          break;
        }
      }
    }
  }
  fclose(FileBMP);
}


