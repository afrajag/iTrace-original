#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern FILE *Nome;
extern char File_parse[1024];
extern char File_ini[1024];
extern long int Numray,Numconv;
extern boolean Stop;
extern boolean Continua;
extern Mondo *World;
extern Osservatore *Oss;
extern Tipocolore Colore;
extern int Linee;
extern int Ys;
extern int Xs;
extern Raggio Ray;
extern Vettore2d *Jitt;
extern byte recur;
extern byte Verbose;
unsigned short int *Accbuff;
extern DBL Time,deltaT,Start_time,Frame_length;
extern boolean Animation;
extern long int Num_frame;
extern int Sub_frame;
Line *Linea0,*Linea1,*Linea2;

byte rlecol[3];
int rle;
int count;
byte col[129][3];
unsigned char num;

void Output_line(Line *L)
{
int i,j;
byte Filec[3];

  rle=0;
  count=0;
  for (j=0; j<Oss->Larg_schermo; j++)
  {
    if (L->Colore[j][R]<0.0)
      Filec[R]=0;
    else
    {
      if (L->Colore[j][R]>1.0)
        Filec[R]=255;
      else
        Filec[R]=(L->Colore[j][R]*255);
    }

    if (L->Colore[j][G]<0.0)
      Filec[G]=0;
    else
    {
      if (L->Colore[j][G]>1.0)
        Filec[G]=255;
      else
        Filec[G]=(L->Colore[j][G]*255);
    }

    if (L->Colore[j][B]<0.0)
      Filec[B]=0;
    else
    {
      if (L->Colore[j][B]>1.0)
        Filec[B]=255;
      else
        Filec[B]=(L->Colore[j][B]*255);
    }


    if (World->Out_type&COMPRESSED)
    {
      if (count==0)
      {
        col[0][R]=rlecol[R]=Filec[R];
        col[0][G]=rlecol[G]=Filec[G];
        col[0][B]=rlecol[B]=Filec[B];
        count=1;
      }
      else
      {
        if (rle==0)
        {
          if ( (rlecol[R]==Filec[R]) && (rlecol[G]==Filec[G]) && (rlecol[B]==Filec[B]))
          {
            count++;
            rle=1;    //compressione rle
          }
          else
          {
            col[1][R]=Filec[R];
            col[1][G]=Filec[G];
            col[1][B]=Filec[B];
            count++;
            rle=2;    // scrittura normale
          }
        }
        else

        if (rle==1)        // continua compressione rle
        {
          if ( (rlecol[R]!=Filec[R]) || (rlecol[G]!=Filec[G]) || (rlecol[B]!=Filec[B]))
          {
            num=count-1+128;
            fputc(num,Nome);    //quante ripetizioni

            fwrite(&(rlecol[B]),1,1,Nome);
            fwrite(&(rlecol[G]),1,1,Nome);
            fwrite(&(rlecol[R]),1,1,Nome);

            col[0][R]=rlecol[R]=Filec[R];
            col[0][G]=rlecol[G]=Filec[G];
            col[0][B]=rlecol[B]=Filec[B];
            count=1;
            rle=0;
          }
          else
          {
            count++;
            if (count>127)
            {
              num=255;
              fputc(num,Nome);    //quante ripetizioni

              fwrite(&(rlecol[B]),1,1,Nome);
              fwrite(&(rlecol[G]),1,1,Nome);
              fwrite(&(rlecol[R]),1,1,Nome);

              count=0;
              rle=0;
            }
          }
        }
        else

        if (rle==2)    // continua scrittura normale
        {
          if ( (col[count-1][R]==Filec[R]) && (col[count-1][G]==Filec[G]) && (col[count-1][B]==Filec[B]))
          {
            num=count-2;
            fputc(num,Nome);    //quante ripetizioni
            for (i=0; i<=num; i++)
            {
              fwrite(&(col[i][B]),1,1,Nome);
              fwrite(&(col[i][G]),1,1,Nome);
              fwrite(&(col[i][R]),1,1,Nome);
            }
            rlecol[R]=Filec[R];
            rlecol[G]=Filec[G];
            rlecol[B]=Filec[B];
            count=2;
            rle=1;
          }
          else
          {
            col[count][R]=Filec[R];
            col[count][G]=Filec[G];
            col[count][B]=Filec[B];
            count++;
            if (count>127)
            {
              num=127;
              fputc(num,Nome);    //quante ripetizioni
              for (i=0; i<128; i++)
              {
                fwrite(&(col[i][B]),1,1,Nome);
                fwrite(&(col[i][G]),1,1,Nome);
                fwrite(&(col[i][R]),1,1,Nome);
              }
              count=0;
              rle=0;
            }
          }
        }
      }
    }
    else
    {
      fwrite(&(Filec[B]),1,1,Nome);
      fwrite(&(Filec[G]),1,1,Nome);
      fwrite(&(Filec[R]),1,1,Nome);
    }
  }

  if (World->Out_type&COMPRESSED)
  {
    if (count >0)
    {
      if (rle==0)
      {
        num=0;
        fputc(num,Nome);
        fwrite(&(rlecol[B]),1,1,Nome);
        fwrite(&(rlecol[G]),1,1,Nome);
        fwrite(&(rlecol[R]),1,1,Nome);
      }

      if (rle==1)
      {
        num=count-1+128;
        fputc(num,Nome);    //quante ripetizioni

        fwrite(&(rlecol[B]),1,1,Nome);
        fwrite(&(rlecol[G]),1,1,Nome);
        fwrite(&(rlecol[R]),1,1,Nome);
      }

      if (rle==2)
      {
        num=count-1;
        fputc(num,Nome);    //quante ripetizioni
        for (i=0; i<count; i++)
        {
          fwrite(&(col[i][B]),1,1,Nome);
          fwrite(&(col[i][G]),1,1,Nome);
          fwrite(&(col[i][R]),1,1,Nome);
        }
      }
    }
  }
  fflush(Nome);

}


void Sample_pixel(Line *Data,int x,int y)
{

  Data->Colore[x-1][R]=0.0;
  Data->Colore[x-1][G]=0.0;
  Data->Colore[x-1][B]=0.0;
  Data->Stato[x-1]=SAMPLED;

  World->Act_samp=0;
  (void)Create_ray(x,y,Ray);
  (void)Raytrace(Ray,Data->Colore[x-1]);
}

void Sample_line(Line *Data,int y)
{
int x;

    for (x=1 ; x<=Oss->Larg_schermo; x++)
    {
      if ((x>=Oss->Xiniz) && (y>=Oss->Yiniz) && (x<=Oss->Xfin) && (y<=Oss->Yfin))
      {
        Sample_pixel(Data,x,y);
      }
      else
      {
        Data->Colore[x-1][R]=0.0;
        Data->Colore[x-1][G]=0.0;
        Data->Colore[x-1][B]=0.0;
        Data->Stato[x-1]=SAMPLED;
      }
    }
}


void Super_sample_pixel(Line *Data,int x,int y)
{
int j;
Tipocolore Col_loc;
DBL aw,tw;

  Data->Colore[x-1][R]=0.0;
  Data->Colore[x-1][G]=0.0;
  Data->Colore[x-1][B]=0.0;
  Data->Stato[x-1]=SUPERSAMPLED;
  tw=0.0;

  for(j=0; j<World->Nsamp; j++)
  {
      World->Act_samp=j;
      aw=Create_ray(x,y,Ray);

      (void)Raytrace(Ray,Col_loc);
      Data->Colore[x-1][R]+=(Col_loc[R]*aw);
      Data->Colore[x-1][G]+=(Col_loc[G]*aw);
      Data->Colore[x-1][B]+=(Col_loc[B]*aw);
      tw+=aw;
  }

  Data->Colore[x-1][R]/=tw;
  Data->Colore[x-1][G]/=tw;
  Data->Colore[x-1][B]/=tw;
}


void Super_sample_line(Line *Data,int y)
{
int x;

    for (x=1 ; x<=Oss->Larg_schermo; x++)
    {
      if ((x>=Oss->Xiniz) && (y>=Oss->Yiniz) && (x<=Oss->Xfin) && (y<=Oss->Yfin))
      {
        Super_sample_pixel(Data,x,y);
      }
      else
      {
        Data->Colore[x-1][R]=0.0;
        Data->Colore[x-1][G]=0.0;
        Data->Colore[x-1][B]=0.0;
        Data->Stato[x-1]=SUPERSAMPLED;
      }
    }
}

/* INIZIO TRACE PER ANTI-ALIAS ADAPTIVE */

void Init_super_sampling()
{

  Linea0=(Line *)malloc(sizeof(Line));
  Linea0->Colore=(Tipocolore *)calloc(Oss->Larg_schermo,sizeof(Colore));
  Linea0->Stato=(int *)calloc(Oss->Larg_schermo,sizeof(int));

  Linea1=(Line *)malloc(sizeof(Line));
  Linea1->Colore=(Tipocolore *)calloc(Oss->Larg_schermo,sizeof(Colore));
  Linea1->Stato=(int *)calloc(Oss->Larg_schermo,sizeof(int));

  Linea2=(Line *)malloc(sizeof(Line));
  Linea2->Colore=(Tipocolore *)calloc(Oss->Larg_schermo,sizeof(Colore));
  Linea2->Stato=(int *)calloc(Oss->Larg_schermo,sizeof(int));

}

void Deinit_super_sampling()
{
  free(Linea0->Colore);
  free(Linea0->Stato);
  free(Linea0);

  free(Linea1->Colore);
  free(Linea1->Stato);
  free(Linea1);

  free(Linea2->Colore);
  free(Linea2->Stato);
  free(Linea2);
}


boolean Check_contrasto(int x,Tipocolore *L0,Tipocolore *L1,Tipocolore *L2)
{
DBL mini, maxi, sum, diff;

  maxi = MAX(L0[x][R], L1[x-1][R]);
  if (L1[x][R] > maxi) maxi = L1[x][R];
  if (L1[x+1][R] > maxi) maxi = L1[x+1][R];
  if (L2[x][R] > maxi) maxi = L2[x][R];

  mini = MIN(L0[x][R], L1[x-1][R]);
  if (L1[x][R] < mini) mini = L1[x][R];
  if (L1[x+1][R] < mini) mini = L1[x+1][R];
  if (L2[x][R] < mini) mini = L2[x][R];

  diff = maxi - mini;
  sum = maxi + mini;
  if ( (sum > EPSILON) && (diff/sum > World->Contrasto[R]) )
    return TRUE;


  maxi = MAX(L0[x][G], L1[x-1][G]);
  if (L1[x][G] > maxi) maxi = L1[x][G];
  if (L1[x+1][G] > maxi) maxi = L1[x+1][G];
  if (L2[x][G] > maxi) maxi = L2[x][G];

  mini = MIN(L0[x][G], L1[x-1][G]);
  if (L1[x][G] < mini) mini = L1[x][G];
  if (L1[x+1][G] < mini) mini = L1[x+1][G];
  if (L2[x][G] < mini) mini = L2[x][G];

  diff = maxi - mini;
  sum = maxi + mini;

  if ( (sum > EPSILON) && (diff/sum > World->Contrasto[G]))
    return TRUE;

  maxi = MAX(L0[x][B], L1[x-1][B]);
  if (L1[x][B] > maxi) maxi = L1[x][B];
  if (L1[x+1][B] > maxi) maxi = L1[x+1][B];
  if (L2[x][B] > maxi) maxi = L2[x][B];

  mini = MIN(L0[x][G], L1[x-1][G]);
  if (L1[x][G] < mini) mini = L1[x][G];
  if (L1[x+1][G] < mini) mini = L1[x+1][G];
  if (L2[x][G] < mini) mini = L2[x][G];

  diff = maxi - mini;
  sum = maxi + mini;
  if ((sum > EPSILON) && (diff/sum > World->Contrasto[B]))
    return TRUE;

  return FALSE;
}


void Raffina_linea(int y,Line *Linea0,Line *Linea1,Line *Linea2)
{
int x, done;

  do
  {
    done=TRUE;
    for (x = 2; x < Oss->Larg_schermo; x++)
    {
      if (Check_contrasto(x-1, Linea0->Colore, Linea1->Colore, Linea2->Colore))
      {
        if (Linea0->Stato[x-1] != SUPERSAMPLED)
        {
          done = FALSE;
          Super_sample_pixel(Linea0,x, y-1);
        }
        if (Linea1->Stato[x-2] != SUPERSAMPLED)
        {
          done = FALSE;
          Super_sample_pixel(Linea1,x-1, y);
        }
        if (Linea1->Stato[x-1] != SUPERSAMPLED)
        {
          done = FALSE;
          Super_sample_pixel(Linea1,x, y);
        }
        if (Linea1->Stato[x] != SUPERSAMPLED)
        {
          done = FALSE;
          Super_sample_pixel(Linea1,x+1, y);
        }
        if (Linea2->Stato[x-1] != SUPERSAMPLED)
        {
          done = FALSE;
          Super_sample_pixel(Linea2,x, y+1);
        }
      }
    }
  }while (!done);
}


int Trace_anti_alias_adaptive()
{
Line *Tmp;
int x;

  if (Verbose==1)
  {
    printf("Memoria libera %u \n",Memoria_libera());
    printf("Risoluzione immagine : %u x %u pixels.\n",Oss->Larg_schermo,Oss->Alt_schermo);
    printf("\n");
    printf("Sto calcolando la linea : %u su %u\r",Linee,Oss->Alt_schermo);
  }

  Init_super_sampling();

  Super_sample_line(Linea0,1+Linee);
  Sample_line(Linea1,2+Linee);
  Super_sample_pixel(Linea1,1,2+Linee);
  Super_sample_pixel(Linea1,Oss->Larg_schermo,2+Linee);
  printf("Sto calcolando la linea : %u su %u\r",Linee+1,Oss->Alt_schermo);

  for ( Ys=2+Linee; Ys<=Oss->Alt_schermo ; Ys++)
  {
    Sample_line(Linea2,Ys+1);
    Super_sample_pixel(Linea2,1,Ys+1);
    Super_sample_pixel(Linea2,Oss->Larg_schermo,Ys+1);

    Raffina_linea(Ys,Linea0,Linea1,Linea2);

    Output_line(Linea0);

    Aggiorna_statistiche();

    if ((Stop) && kbhit())
    {
      WriteRST(Num_frame,0,Ys-1);
      return 0;
    }

    Tmp=Linea0;
    Linea0=Linea1;
    Linea1=Linea2;
    Linea2=Tmp;

  } // Ys

  for (x=2; x<Oss->Larg_schermo ;x++)
  {
    if (Linea0->Stato[x-1] != SUPERSAMPLED)
      Super_sample_pixel(Linea0,x,Oss->Alt_schermo);
  }
  Output_line(Linea0);
  Deinit_super_sampling();
  return 1;
}

/* FINE TRACE PER ANTI-ALIAS ADAPTIVE */

/* INIZIO TRACE PER MOTION BLUR */

void Output_buffer(int stop)
{
int x,indx;
byte Filec[3];

  for ( x=0; x<(Oss->Alt_schermo*Oss->Larg_schermo); x++)
  {
    indx=x*3;

    Filec[B]=(Accbuff[indx]/World->Nsamp);
    Filec[G]=(Accbuff[indx+1]/World->Nsamp);
    Filec[R]=(Accbuff[indx+2]/World->Nsamp);

    fwrite(&Filec[B],1,1,Nome);
    fwrite(&Filec[G],1,1,Nome);
    fwrite(&Filec[R],1,1,Nome);
  }
  if (stop)
  {
    //write filter buffer

  }
}


void Output_punto_in_buffer(int Xs,int Ys,Tipocolore Colore)
{
int indx;
byte Filec[3];

  if (Colore[R]<0.0) Colore[R]=0.0;
  if (Colore[G]<0.0) Colore[G]=0.0;
  if (Colore[B]<0.0) Colore[B]=0.0;
  if (Colore[R]>1.0) Colore[R]=1.0;
  if (Colore[G]>1.0) Colore[G]=1.0;
  if (Colore[B]>1.0) Colore[B]=1.0;

  Filec[R]=(Colore[R]*255);
  Filec[G]=(Colore[G]*255);
  Filec[B]=(Colore[B]*255);
  indx=((Ys-1)*Oss->Larg_schermo+(Xs-1))*3;

  Accbuff[indx]+=Filec[B];
  Accbuff[indx+1]+=Filec[G];
  Accbuff[indx+2]+=Filec[R];

  //write in filter

}


int Trace_motion_blur(int argc,char *argv[])
{
char *ptr;
int j;
FILE *ABF;

  if ((Accbuff = (unsigned short int *) calloc(Oss->Larg_schermo*Oss->Alt_schermo*3,sizeof(unsigned short int ))) == NULL)
  {
    printf("Memoria non sufficiente per allocare il buffer di accumulazione (motion blur)\n");
    exit(EXIT_FAILURE);
  }

  if (Continua)
  {
    fseek(Nome,18,SEEK_SET);
    if ((ABF=fopen("itr.buf","rb")) == NULL)
    {
      printf("\nNon posso aprire il file : itr.buf\n");
      exit(EXIT_FAILURE);
    }
    fread(Accbuff,sizeof(unsigned short int),Oss->Larg_schermo*Oss->Alt_schermo*3,ABF);
    fclose(ABF);
  }

  if (Verbose==1)
    printf("Risoluzione immagine : %u x %u pixels.\n",Oss->Larg_schermo,Oss->Alt_schermo);

  for(j=0; j<World->Nsamp; j++)
  {
      World->Act_samp=j;

      if ( (!Continua) || (World->Act_samp>=Sub_frame))
      {
        if (Verbose==1)
        {
          printf("Memoria libera %u \n",Memoria_libera());
          printf("Sub_frame numero %u \n",World->Act_samp);
          printf("Sto calcolando la linea : %u su %u\r",Linee,Oss->Alt_schermo);
        }

        for ( Ys=1+Linee; Ys<=Oss->Alt_schermo ; Ys++)
        {
          if ((Stop) && kbhit())
          {
            WriteRST(Num_frame,World->Act_samp,Ys-1);

            if ((ABF=fopen("itr.buf","wb")) == NULL)
            {
              printf("\nNon posso aprire il file : itr.buf\n");
              exit(EXIT_FAILURE);
            }
            fwrite(Accbuff,sizeof(unsigned short int),Oss->Larg_schermo*Oss->Alt_schermo*3,ABF);
            fclose(ABF);

            Output_buffer();  //salvo il buffer su disco (.TGA)
            return 0;
          }

          for (Xs=1; Xs<=Oss->Larg_schermo; Xs++)
          {
            if ((Xs>=Oss->Xiniz) && (Ys>=Oss->Yiniz) && (Xs<=Oss->Xfin) && (Ys<=Oss->Yfin))
            {
              Colore[R]=0.0;
              Colore[G]=0.0;
              Colore[B]=0.0;

              Create_ray(Xs,Ys,Ray);

              (void)Raytrace(Ray,Colore);
            }
            else
            {
              Colore[R]=0.0;
              Colore[G]=0.0;
              Colore[B]=0.0;
            }
            Output_punto_in_buffer(Xs,Ys,Colore);
          } //Xs
        Aggiorna_statistiche();
        } //Ys

        if (World->Act_samp<World->Nsamp-1)
        {
          Time=Start_time+(Num_frame*Frame_length)+((World->Act_samp+1)*deltaT);

          Freeall();

          // reinit

          Init_world();
          Init_camera(Oss);

          if ((ptr=getenv("ITR_INI"))==NULL)
            strcpy(File_ini,"i-trace.ini");
          else
            strcpy(File_ini,ptr);

          Parse_file_ini();
          Command_line(argc,argv);

          Parse_file();

          Initconst();
        }
        Sub_frame=0;
        Linee=0;
      }
  } // j
  Output_buffer();  //salvo il buffer su disco
  free(Accbuff);
  return 1;
}

/* FINE TRACE PER MOTION BLUR */


/* INIZIO TRACE PER DISTRIBUZIONE */

int Trace_distribuito()
{

  Linea0=(Line *)malloc(sizeof(Line));
  Linea0->Colore=(Tipocolore *)calloc(Oss->Larg_schermo,sizeof(Colore));
  Linea0->Stato=(int *)calloc(Oss->Larg_schermo,sizeof(int));

  if (Verbose==1)
  {
    printf("Memoria libera %u \n",Memoria_libera());
    printf("Risoluzione immagine : %u x %u pixels.\n",Oss->Larg_schermo,Oss->Alt_schermo);
    printf("\n");
    printf("Sto calcolando la linea : %u su %u\r",Linee,Oss->Alt_schermo);
  }


  for ( Ys=1+Linee; Ys<=Oss->Alt_schermo ; Ys++)
  {
    if ((Stop) && kbhit())
    {
      WriteRST(Num_frame,0,Ys-1);
      return 0;
    }

    Super_sample_line(Linea0,Ys);

    Output_line(Linea0);

    Aggiorna_statistiche();

  } // Ys
  free(Linea0->Colore);
  free(Linea0->Stato);
  free(Linea0);

  return 1;
}

/* FINE TRACE PER DISTRIBUZIONE */


/* INIZIO TRACE NORMALE */

void Smooth_line(Line *dest,Line *S0,Line *S1)
{
int i;
  for (i=0; i<Oss->Larg_schermo; i++)
  {
    dest->Colore[i][R]=(S0->Colore[i][R]+S0->Colore[i+1][R]+S1->Colore[i][R]+S1->Colore[i+1][R])/4.0;
    dest->Colore[i][G]=(S0->Colore[i][G]+S0->Colore[i+1][G]+S1->Colore[i][G]+S1->Colore[i+1][G])/4.0;
    dest->Colore[i][B]=(S0->Colore[i][B]+S0->Colore[i+1][B]+S1->Colore[i][B]+S1->Colore[i+1][B])/4.0;
  }
}



int Trace()
{
Line *tmp;
Line *dest;

  Linea1=(Line *)malloc(sizeof(Line));
  Linea1->Colore=(Tipocolore *)calloc(Oss->Larg_schermo+1,sizeof(Colore));
  Linea1->Stato=(int *)calloc(Oss->Larg_schermo+1,sizeof(int));

  if (Verbose==1)
  {
    printf("Memoria libera %u \n",Memoria_libera());
    printf("Risoluzione immagine : %u x %u pixels.\n",Oss->Larg_schermo,Oss->Alt_schermo);
    printf("\n");
    printf("Sto calcolando la linea : %u su %u\r",Linee,Oss->Alt_schermo);
  }

  if (World->Smooth==1)
  {
    Oss->Yiniz--;
    dest=(Line *)malloc(sizeof(Line));
    dest->Colore=(Tipocolore *)calloc(Oss->Larg_schermo,sizeof(Colore));

    Linea0=(Line *)malloc(sizeof(Line));
    Linea0->Colore=(Tipocolore *)calloc(Oss->Larg_schermo+1,sizeof(Colore));
    Linea0->Stato=(int *)calloc(Oss->Larg_schermo+1,sizeof(int));

    Sample_line(Linea0,Linee);
    Sample_pixel(Linea0,Oss->Larg_schermo+1,Linee);
  }

  for ( Ys=1+Linee; Ys<=Oss->Alt_schermo ; Ys++)
  {
    if ( (Stop) && kbhit())
    {
      WriteRST(Num_frame,0,Ys-1);
      return 0;
    }
    Sample_line(Linea1,Ys);

    if (World->Smooth==1)
    {
      Sample_pixel(Linea1,Oss->Larg_schermo+1,Ys);
      Smooth_line(dest,Linea0,Linea1);
      Output_line(dest);
      tmp=Linea0;
      Linea0=Linea1;
      Linea1=tmp;
    }
    else
      Output_line(Linea1);

    Aggiorna_statistiche();

  } // Ys

  if (World->Smooth==1)
  {
    free(dest->Colore);
    free(dest);
    dest=NULL;

    free(Linea0->Colore);
    free(Linea0->Stato);
    free(Linea0);
  }

  free(Linea1->Colore);
  free(Linea1->Stato);
  free(Linea1);
  return 1;
}

/* FINE TRACE NORMALE */


/* INIZIO TRACE PER PATH */

int Check_varianza(Tipocolore Media,Tipocolore *Col,int j,int Nsamp)
{
int i;
Tipocolore sigma;

  sigma[R]=0;
  sigma[G]=0;
  sigma[B]=0;
  for(i=0;i<=j;i++)
  {
    sigma[R]+=sqr(Media[R]-Col[i][R]);
    sigma[G]+=sqr(Media[G]-Col[i][G]);
    sigma[B]+=sqr(Media[B]-Col[i][B]);
  }
  sigma[R]=sqrt(sigma[R]/(j+1));
  sigma[G]=sqrt(sigma[G]/(j+1));
  sigma[B]=sqrt(sigma[B]/(j+1));

  i=World->Nsamp*bright(sigma)/bright(Media);

  if (i>World->Nsamp)
    return (World->Nsamp);
  else
    return (i);
}


int Trace_path()
{
Tipocolore *Col,Media;
int j,Nsamp;

  Linea0=(Line *)malloc(sizeof(Line));
  Linea0->Colore=(Tipocolore *)calloc(Oss->Larg_schermo,sizeof(Colore));
  Linea0->Stato=(int *)calloc(Oss->Larg_schermo,sizeof(int));
  Col=(Tipocolore *)calloc(World->Nsamp,sizeof(Colore));

  if (Verbose==1)
  {
    printf("Memoria libera %u \n",Memoria_libera());
    printf("Risoluzione immagine : %u x %u pixels.\n",Oss->Larg_schermo,Oss->Alt_schermo);
    printf("\n");
    printf("Sto calcolando la linea : %u su %u\r",Linee,Oss->Alt_schermo);
  }

  for ( Ys=1+Linee; Ys<=Oss->Alt_schermo ; Ys++)
  {
    if ((Stop) && kbhit())
    {
      WriteRST(Num_frame,0,Ys-1);
      return 0;
    }

    for (Xs=1 ; Xs<=Oss->Larg_schermo; Xs++)
    {
      if ((Xs>=Oss->Xiniz) && (Ys>=Oss->Yiniz) && (Xs<=Oss->Xfin) && (Ys<=Oss->Yfin))
      {
        Media[R]=0.0;
        Media[G]=0.0;
        Media[B]=0.0;
        Nsamp=World->Nsamp;
        for(j=0; j<Nsamp; j++)
        {
          World->Act_samp=j;
          Col[j][R]=0.0;
          Col[j][G]=0.0;
          Col[j][B]=0.0;

          Create_ray(Xs,Ys,Ray);

          (void)Raytrace(Ray,Col[j]);

          Media[R]=(Media[R]*j+Col[j][R])/(j+1);
          Media[G]=(Media[G]*j+Col[j][G])/(j+1);
          Media[B]=(Media[B]*j+Col[j][B])/(j+1);

          if ((j>0) && (sqrt(Nsamp)==j))
            Nsamp=Check_varianza(Media,Col,j,Nsamp);
        }
        Linea0->Colore[Xs-1][R]=Media[R];
        Linea0->Colore[Xs-1][G]=Media[G];
        Linea0->Colore[Xs-1][B]=Media[B];
      }
      else
      {
        Linea0->Colore[Xs-1][R]=0.0;
        Linea0->Colore[Xs-1][G]=0.0;
        Linea0->Colore[Xs-1][B]=0.0;
      }
    } //Xs

    Output_line(Linea0);
    Aggiorna_statistiche();

  } // Ys

  free(Linea0->Colore);
  free(Linea0->Stato);
  free(Linea0);
  free(Col);
  return 1;
}

/* FINE TRACE PER PATH */
