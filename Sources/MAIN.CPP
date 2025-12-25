#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "tga.h"

extern long int Numray;
extern byte Verbose;
extern boolean Stop;
extern boolean Continua;
extern word Dim_buffer;
extern char *Buff;
extern Mondo *World;
extern Osservatore *Oss;
extern int Linee;
extern long int Num_frame;
extern FILE *Nome;
extern TGAHeader Header;
extern time_t FRt,SRt,FPart,SPart;
extern DBL Rt;
extern long int Rh;
extern long int Rm;
extern long int Rs;
extern int Sub_frame;
extern int Start_frame,End_frame;
extern DBL Time,deltaT,Start_time,Frame_length,Shutter_speed;
extern boolean Motion_blur;
extern boolean Animation;
extern char File_parse[1024];
extern char File_ini[1024];
extern Tipopath Tavola_path[MAX_PATH];
extern int ind_path;
extern Punttree mytree;


void WriteHeader()
{
  Header.idlen=0;
  Header.cmap=0;

  if (World->Out_type&COMPRESSED)
    Header.tipo=10;
  else
    Header.tipo=2;

  Header.cmapstart_lo=0;
  Header.cmapstart_hi=0;
  Header.cmaplen_lo=0;
  Header.cmaplen_hi=0;
  Header.cmapdepth=0;
  Header.xorg_lo=0;
  Header.xorg_hi=0;
  Header.yorg_lo=0;
  Header.yorg_hi=0;
  Header.larg_lo=(Oss->Larg_schermo & 0xFF);
  Header.larg_hi=((Oss->Larg_schermo >> 8) & 0xFF);
  Header.alt_lo=(Oss->Alt_schermo & 0xFF);
  Header.alt_hi=((Oss->Alt_schermo >> 8) & 0xFF);;
  Header.bpp=24;
  Header.desc=0x20;

  fwrite(&Header,18,1,Nome);
}


void ReadRST()
{
unsigned char a,b,c;
FILE *RST;

  if ((RST=fopen("itr.rst","rb")) == NULL)
  {
    printf("Non posso aprire il file itr.rst\n");
    exit(EXIT_FAILURE);
  }

  a=fgetc(RST);
  b=fgetc(RST);
  c=fgetc(RST);
  if (a==1) //animazione ??
    Start_frame=b*256+c; //quale sub_frame ?

  a=fgetc(RST);
  b=fgetc(RST);
  c=fgetc(RST);
  if (a==1) // Motion blur ??
    Sub_frame=b*256+c;  //quale sub_frame ?

  a=fgetc(RST);  //quale linea ?
  b=fgetc(RST);
  Linee=a*256+b;

  fclose(RST);
}

void WriteRST(int Frame,int Sub,int Linea)
{
FILE *RST;

  if ((RST=fopen("itr.rst","wb")) == NULL)
  {
    printf("Non posso aprire il file itr.rst\n");
    exit(EXIT_FAILURE);
  }

  if (Animation==TRUE)
    fputc(1,RST);
  else
    fputc(0,RST);
  fputc((Frame >> 8),RST);
  fputc((Frame & 255),RST);

  if (Motion_blur==TRUE)
    fputc(1,RST);
  else
    fputc(0,RST);
  fputc((Sub >> 8),RST);
  fputc((Sub & 255),RST);

  fputc((Linea >> 8),RST);
  fputc((Linea & 255),RST);

  fclose(RST);
}


void Command_line(int argc,char *argv[])
{
char Op1,Op2;
char Op3[1024];
static char path[_MAX_PATH],drive[_MAX_DRIVE],dir[_MAX_DIR],fname[_MAX_FNAME],ext[_MAX_EXT];
int i,j;

   for (j=1; j<argc; j++)
   {
     Op1=argv[j][0];
     Op2=argv[j][1];

     for (i=2; i<=strlen(argv[j]); i++)
       Op3[i-2]=argv[j][i];

     switch(Op1)
     {
       case '-' :
         switch(Op2)
         {
           case 'i' :
           case 'I' :
             strcpy(File_parse,Op3);
           break;

           case 'l' :
           case 'L' :
             if (ind_path<MAX_PATH)
             {
               Tavola_path[ind_path].path=(char *)imalloc(strlen(Op3),"Memoria non sufficiente per allocare la tavola degli include\n");
               strcpy(Tavola_path[ind_path].path,Op3);
               ind_path++;
             }
           break;

           case 'u' :
           case 'U' :
             switch(Op3[0])
             {
               case 't' :
               case 'T' :
                 World->Out_type=TGA_OUT;
                 if ( strlen(&(Op3[1])) > 12 )
                   strcpy(World->Nome_file,"out.tga");
                 else
                   strcpy(World->Nome_file,&(Op3[1]));
               break;
               case 'c' :
               case 'C' :
                 World->Out_type=(TGA_OUT|COMPRESSED);
                 if ( strlen(&(Op3[1])) > 12 )
                   strcpy(World->Nome_file,"out.tga");
                 else
                   strcpy(World->Nome_file,&(Op3[1]));
               break;
               default :
                 Messaggio(ERR,"Opzione non valida : %s",argv[j]);
               break;
             }
           break;

           case 'o' :
           case 'O' :
             World->Opt=BF;
           break;

           case 'q' :
           case 'Q' :
             World->Qualita=atoi(Op3);
           break;

           case 'x' :
           case 'X' :
             Oss->Larg_schermo=atoi(Op3);
             if (Oss->Xfin<Oss->Larg_schermo)
               Oss->Xfin=Oss->Larg_schermo+2;
           break;

           case 't' :
           case 'T' :
             Oss->Renderer=atoi(Op3);
           break;

           case 'f' :
           case 'F' :
             switch(Op3[0])
             {
               case 'S' :
               case 's' :
                 Start_frame=atoi(&(Op3[1]));
               break;

               case 'E' :
               case 'e' :
                 End_frame=atoi(&(Op3[1]));
               break;

               default  :
                 Messaggio(ERR,"Opzione non valida : %s",argv[j]);
             };
           break;

           case 's' :
           case 'S' :
             Verbose=atoi(Op3);
           break;

           case 'b' :
           case 'B' :
             Dim_buffer=atoi(Op3);
           break;

           case 'y' :
           case 'Y' :
             Oss->Alt_schermo=atoi(Op3);
             if (Oss->Yfin<Oss->Alt_schermo)
               Oss->Yfin=Oss->Alt_schermo+2;
           break;

           case 'c' :
           case 'C' :
             Continua=TRUE;
           break;

           case 'k' :
           case 'K' :
             switch(Op3[0])
             {
               case 'b' :
               case 'b' :
                 World->Filter_type=BOX_FILTER;
               break;

               case 'g' :
               case 'g' :
                 World->Filter_type=GAUSS_FILTER;
               break;

               default  :
                 Messaggio(ERR,"Opzione non valida : %s",argv[j]);
             };
           break;


          default  :
            Messaggio(ERR,"Opzione non valida : %s",argv[j]);
         };
       break;

       case '+' :
         switch(Op2)
         {
           case 'i' :
           case 'I' :
             strcpy(File_parse,Op3);
           break;

           case 'l' :
           case 'L' :
             if (ind_path<MAX_PATH)
             {
               Tavola_path[ind_path].path=(char *)imalloc(strlen(Op3),"Memoria non sufficiente per allocare la tavola degli include\n");
               strcpy(Tavola_path[ind_path].path,Op3);
               ind_path++;
             }
           break;

           case 'o' :
           case 'O' :
             switch(Op3[0])
             {
               case '1' : World->Opt=GRID; break;
               case '2' : World->Opt=BSP; break;
               case '3' : World->Opt=OCTREE; break;
               default  : Messaggio(ERR,"Opzione non valida : %s",argv[j]);
             };
           break;

           case 'f' :
           case 'F' :
             switch(Op3[0])
             {
               case 'S' :
               case 's' :
                 Start_frame=atoi(&(Op3[1]));
               break;

               case 'E' :
               case 'e' :
                 End_frame=atoi(&(Op3[1]));
               break;

               default  : Messaggio(ERR,"Opzione non valida : %s",argv[j]);
             };
           break;

           case 'u' :
           case 'U' :
             switch(Op3[0])
             {
               case 't' :
               case 'T' :
                 World->Out_type=TGA_OUT;
                 if ( strlen(&(Op3[1])) > 12 )
                   strcpy(World->Nome_file,"out.tga");
                 else
                   strcpy(World->Nome_file,&(Op3[1]));
               break;
               case 'c' :
               case 'C' :
                 World->Out_type=(TGA_OUT|COMPRESSED);
                 if ( strlen(&(Op3[1])) > 12 )
                   strcpy(World->Nome_file,"out.tga");
                 else
                   strcpy(World->Nome_file,&(Op3[1]));
               break;
               default :
                 Messaggio(ERR,"Opzione non valida : %s",argv[j]);
               break;
             }
           break;

           case 'q' :
           case 'Q' :
             World->Qualita=atoi(Op3);
           break;

           case 'x' :
           case 'X' :
             Oss->Larg_schermo=atoi(Op3);
             if (Oss->Xfin<Oss->Larg_schermo)
               Oss->Xfin=Oss->Larg_schermo+2;
           break;

           case 't' :
           case 'T' :
             Oss->Renderer=atoi(Op3);
           break;

           case 's' :
           case 'S' :
             Verbose=atoi(Op3);
           break;

           case 'b' :
           case 'B' :
             Dim_buffer=atoi(Op3);
           break;

           case 'y' :
           case 'Y' :
             Oss->Alt_schermo=atoi(Op3);
             if (Oss->Yfin<Oss->Alt_schermo)
               Oss->Yfin=Oss->Alt_schermo+2;
           break;

           case 'c' :
           case 'C' :
             Continua=TRUE;
           break;

           case 'k' :
           case 'K' :
             switch(Op3[0])
             {
               case 'b' :
               case 'b' :
                 World->Filter_type=BOX_FILTER;
               break;

               case 'g' :
               case 'g' :
                 World->Filter_type=GAUSS_FILTER;
               break;

               default  :
                 Messaggio(ERR,"Opzione non valida : %s",argv[j]);
             };
            break;


           default  :
             Messaggio(ERR,"Opzione non valida : %s",argv[j]);
           break;
         };
       break;

       default  :
         strcpy(path,&argv[j][0]);
         _splitpath(path,drive,dir,fname,ext);
         if ((ext!="ini") && (ext[0]!=0))
           Messaggio(ERR,"Non puoi specificare un file con estensione diversa da .ini : %s",argv[j]);
         _makepath(File_ini,drive,dir,fname,"ini");
         _makepath(File_parse,drive,dir,fname,"itr");
         _makepath(World->Nome_file,drive,dir,fname,"tga");
         Parse_file_ini();
       break;
     }
   }

   if (Start_frame<End_frame)
     Animation=TRUE;
}



char *Nome_frame_animato(char *name,int num)
{
static char tmp[1024];
static char path[_MAX_PATH],drive[_MAX_DRIVE],dir[_MAX_DIR],fname[_MAX_FNAME],ext[_MAX_EXT];

  strcpy(path,name);
  _splitpath(path,drive,dir,fname,ext);

  if (strlen(fname)>4)
    fname[4]='\0';
  sprintf(tmp,"%s%04d",fname,num);
  tmp[8]='\0';
  strcpy(fname,tmp);
  _makepath(path,drive,dir,fname,ext);
  strcpy(tmp,path);
  return tmp;
}


void Mainloop_animato(int argc,char *argv[])
{
int i,ret,ox,oy;
char *ptr;

  ret=1;
  if (Continua)
  {
    ReadRST();    //aggiorna Start_frame,Linee ecc...

    strcpy(World->Nome_file,Nome_frame_animato(World->Nome_file,Start_frame));
    if ((Nome=fopen(World->Nome_file,"rb+")) == NULL)
    {
      printf("\nNon trovo il file  :  %s ",World->Nome_file);
      exit(EXIT_FAILURE);
    }

    fread(&Header,18,1, Nome );

    ox=(Header.larg_lo+Header.larg_hi*256);
    oy=(Header.alt_lo+Header.alt_hi*256);

    if ( (ox!=Oss->Larg_schermo) || (oy!=Oss->Alt_schermo))
    {
      printf("\nLa risoluzione del file %s non corrisponde a quella settata",World->Nome_file);
      Oss->Larg_schermo=ox;
      Oss->Alt_schermo=oy;
    }

    if ( (Header.tipo==10) && (!(World->Out_type&COMPRESSED)) )
    {
      printf("\nIl tipo del file %s non corrisponde a quello settato",World->Nome_file);
      World->Out_type|=COMPRESSED;
    }

    if ( (Header.tipo==2) && (World->Out_type&COMPRESSED) )
    {
      printf("\nIl tipo del file %s non corrisponde a quello settato",World->Nome_file);
      World->Out_type-=COMPRESSED;
    }


    fseek(Nome,filelength(Nome),SEEK_SET);
    sound(2000);
    delay(100);
    nosound();
    delay(100);
    sound(2000);
    delay(100);
    nosound();
  }

  Num_frame=Start_frame;

  if (World->Nsamp>1)
  {
    deltaT=Shutter_speed/(World->Nsamp-1);
    Time=Start_time+(Num_frame*Frame_length)+(Sub_frame*deltaT);
  }
  else
  {
    Time=Start_time+(Num_frame*Frame_length);
  }

  SPart=time(NULL);
  Parse_file();
  FPart=time(NULL);

  if (!Continua)
  {
    Linee=0;

    strcpy(World->Nome_file,Nome_frame_animato(World->Nome_file,Start_frame));
    if ((Nome = fopen(World->Nome_file,"wb+")) == NULL)
    {
      printf("\nNon posso aprire il file  :  %s ",World->Nome_file);
      exit(EXIT_FAILURE);
    }

    WriteHeader();
  }

  reset_var();
  Initconst();

  if (Dim_buffer>0)
  {
    if ((Buff = (char *) malloc(Dim_buffer) ) == NULL)
    {
      printf("\nMemoria insufficiente per allocare il buffer");
      exit(EXIT_FAILURE);
    }
  }

  // cicla sui frame
  for (i=Start_frame; i<=End_frame; i++)
  {
    if (i!=Start_frame)
    {
      //setta il nome del frame
      strcpy(World->Nome_file,Nome_frame_animato(World->Nome_file,i));

      if ((Nome = fopen(World->Nome_file,"wb+")) == NULL)
      {
        printf("\nNon posso aprire il file  :  %s ",World->Nome_file);
        exit(EXIT_FAILURE);
      }
      WriteHeader();
    }

    if (Dim_buffer>0)
    {
      if (setvbuf(Nome, Buff, _IOFBF, Dim_buffer) != 0)
      {
        printf("\nNon posso settare il buffer");
        exit(EXIT_FAILURE);
      }
    }

    SRt=time(NULL);

    if (World->Nsamp<=1)
      ret=Trace();
    else
    {
      if (Motion_blur==TRUE)
        ret=Trace_motion_blur(argc,argv);
      else
      {
        if (World->Adaptive)
        {
          if (Oss->Renderer==PATH)
          {
            Init_tree(mytree);
            ret=Trace_path();
          }
          else
          {
            Init_tree(mytree);
            ret=Trace_anti_alias_adaptive();
          }
        }
        else
        {
          //if (Oss->Renderer==PATH)
            Init_tree(mytree);
          ret=Trace_distribuito();
        }
      }
    }

    FRt=time(NULL);

    sound(1000);
    delay(300);
    nosound();

    if (Dim_buffer>0) fflush(Nome);
    fclose(Nome);
    Statistiche();

    if (!ret)
    {
      Statistiche_globali();
      exit(EXIT_SUCCESS);
    }
    else
    {
      remove("itr.rst");
      remove("itr.buf");
    }

    if (i<End_frame)
    {
      Num_frame=i+1;
      Time=Start_time+(Num_frame*Frame_length);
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

      accumulate_var();
      reset_var();

      Initconst();

    }
    accumulate_var();
    Continua=FALSE;
    Linee=0;
    Sub_frame=0;
  }
  free(Buff);
  Statistiche_globali();

}


void Mainloop(int argc,char *argv[])
{
int ox,oy,ret;

  if (Continua)
  {
    ReadRST();    //aggiorna Start_frame,Linee ecc...


    if ((Nome=fopen(World->Nome_file,"rb+")) == NULL)
    {
      printf("\nNon trovo il file  :  %s ",World->Nome_file);
      exit(EXIT_FAILURE);
    }

    fread(&Header,18,1, Nome );

    ox=(Header.larg_lo+Header.larg_hi*256);
    oy=(Header.alt_lo+Header.alt_hi*256);

    if ( (ox!=Oss->Larg_schermo) || (oy!=Oss->Alt_schermo))
    {
      printf("\nLa risoluzione del file %s non corrisponde a quella settata",World->Nome_file);
      Oss->Larg_schermo=ox;
      Oss->Alt_schermo=oy;
    }

    if ( (Header.tipo==10) && (!(World->Out_type&COMPRESSED)) )
    {
      printf("\nIl tipo del file %s non corrisponde a quello settato",World->Nome_file);
      World->Out_type|=COMPRESSED;
    }

    if ( (Header.tipo==2) && (World->Out_type&COMPRESSED) )
    {
      printf("\nIl tipo del file %s non corrisponde a quello settato",World->Nome_file);
      World->Out_type-=COMPRESSED;
    }


    fseek(Nome,filelength(Nome),SEEK_SET);
    sound(2000);
    delay(100);
    nosound();
    delay(100);
    sound(2000);
    delay(100);
    nosound();
  }

  Num_frame=Start_frame;

  if (World->Nsamp>1)
  {
    deltaT=Shutter_speed/(World->Nsamp-1);
    Time=Start_time+(Num_frame*Frame_length)+(Sub_frame*deltaT);
  }
  else
  {
    Time=Start_time+(Num_frame*Frame_length);
  }

  SPart=time(NULL);
  Parse_file();
  FPart=time(NULL);

  if (!Continua)
  {
    Linee=0;

    if ((Nome = fopen(World->Nome_file,"wb+")) == NULL)
    {
      printf("\nNon posso aprire il file  :  %s ",World->Nome_file);
      exit(EXIT_FAILURE);
    }

    WriteHeader();
  }

  reset_var();
  Initconst();

  if (Dim_buffer>0)
  {
    if ((Buff = (char *) malloc(Dim_buffer) ) == NULL)
    {
      printf("\nMemoria insufficiente per allocare il buffer");
      exit(EXIT_FAILURE);
    }
    if (setvbuf(Nome, Buff, _IOFBF, Dim_buffer) != 0)
    {
      printf("\nNon posso settare il buffer");
      exit(EXIT_FAILURE);
    }
  }


  SRt=time(NULL);

  if (World->Nsamp<=1)
    ret=Trace();
  else
  {
    if (Motion_blur==TRUE)
      ret=Trace_motion_blur(argc,argv);
    else
    {
      if (World->Adaptive)
      {
        if (Oss->Renderer==PATH)
        {
          Init_tree(mytree);
          ret=Trace_path();
        }
        else
        {
          Init_tree(mytree);
          ret=Trace_anti_alias_adaptive();
        }
      }
      else
      {
        //if (Oss->Renderer==PATH)
          Init_tree(mytree);

        ret=Trace_distribuito();
      }
    }
  }

  FRt=time(NULL);

  sound(1000);
  delay(300);
  nosound();

  if (ret)
  {
    remove("itr.rst");
    remove("itr.buf");
  }
  if (Dim_buffer>0) fflush(Nome);
  fclose(Nome);
  Statistiche();

}
