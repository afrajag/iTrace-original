#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int GIntsfere,GInttubi,GIntconi,GIntpiani,GIntdischi,
         GIntboxes,GIntcsg,GIntquad,GInttori,GInttri,GIntpol,GInthf,
         GIntsfereok,GInttubiok,GIntconiok,GIntpianiok,GIntdischiok,
         GIntboxesok,GIntcsgok,GIntquadok,GInttoriok,GInttriok,
         GIntpolok,GInthfok,
         GNumray,GNumrrifr,GNumrrifl,GNumtrasm,GNumshad,GNumbshad,
         GNum_shadow_cache,GNumambray,GNumamb,GNuminterp,GNumconv;

extern long int Intsfere;
extern long int Inttubi;
extern long int Intconi;
extern long int Intpiani;
extern long int Intdischi;
extern long int Intboxes;
extern long int Intcsg;
extern long int Intquad;
extern long int Inttori;
extern long int Inttri;
extern long int Intpol;
extern long int Inthf;

extern long int Numsfere;
extern long int Numtubi;
extern long int Numconi;
extern long int Numpiani;
extern long int Numdischi;
extern long int Numboxes;
extern long int Numcsg;
extern long int Numquad;
extern long int Numtori;
extern long int Numtri;
extern long int Numpol;
extern long int Numnurbs;
extern long int Numsrev;
extern long int Numlinext;
extern long int Numgentri;
extern long int Numhf;


extern long int Intsfereok;
extern long int Inttubiok;
extern long int Intconiok;
extern long int Intpianiok;
extern long int Intdischiok;
extern long int Intboxesok;
extern long int Intcsgok;
extern long int Intquadok;
extern long int Inttoriok;
extern long int Inttriok;
extern long int Intpolok;
extern long int Inthfok;

extern long int Numlucis;
extern long int Numlucio;
extern long int Numlucie;
extern long int Numlucia;


extern long int Numray;
extern long int Numrrifr;
extern long int Numrrifl;
extern long int Numtrasm;
extern long int Numshad;
extern long int Numbshad;
extern long int Num_shadow_cache;
extern long int Numambray;
extern long int Numamb;
extern long int Numinterp;
extern long int Numconv;
extern long int Profmed;
extern long int Numero_linea;
extern long VoxDataAllocati;

extern byte Verbose;
extern byte Num_imm;
extern boolean Stop;
extern boolean Continua;
extern int Max_token;
extern word Dim_buffer;

extern Mondo *World;
extern byte Recur;
extern byte Colr;
extern byte Colg;
extern byte Colb;

extern Tipocolore Colore;
extern int Num_prim_pres;
extern int Prevy;
extern int Linee;

extern long int Num_frame;

extern int Inizio_rend;
extern int Ys;
extern int Xs;
extern int j;
extern int i;
extern int Index;
extern int Gd;
extern int Gm;
extern Vettore Inizx;
extern Vettore Iniz;
extern Vettore Vis;
extern Vettore Yspost;
extern Vettore Xspost;
extern Raggio Ray;

extern char Ch;
extern FILE *Nome;
extern int Handlefile;
extern byte *Buff;
extern long int Timerid;
extern long int Tempo;
extern Osservatore *Oss;
extern time_t FRt,SRt,FPart,SPart;
extern DBL Rt,Part;
extern long int Rh,Rm,Rs,Parh,Parm,Pars;
extern unsigned long int lmalloc,smalloc,tmalloc;

extern char *Key_stringa;
extern FILE *Fileparse;
extern char File_parse[1024];
extern int State;

void Quale_linea(long int Pos,long int &Linea)
{
char Ch;
long int Lin,Actpos;

  Lin=0;
  Actpos=0;
  while(Actpos<Pos)
  {
    Ch = fgetc(Fileparse);
    if (Ch=='\n')
    {
        Lin++;
        Actpos++;
    }
    Actpos++;
  }
  Linea=Lin;
}


void Messaggio(int tipo,char *format, ...)
{
va_list arg;
long int Pos,Riga;

  printf("\n");

  switch(tipo)
  {
    case ERR :
      switch(State)
      {
        case PARSING :
          va_start( arg , format );
          Pos=ftell(Fileparse);
          fseek(Fileparse,0,SEEK_SET);
          Quale_linea(Pos,Riga);
          fprintf(stderr,"Errore nel file : %s\n",File_parse);
          fprintf(stderr,"Linea %d : ",Riga);
          vfprintf(stderr, format , arg );
          va_end(arg);
          fclose(Fileparse);
          #ifndef _GUI_
            exit(EXIT_FAILURE);
          #endif
        break;

        case OTHER :
          va_start( arg , format );
          vfprintf(stderr, format , arg );
          va_end(arg);
          #ifndef _GUI_
            exit(EXIT_FAILURE);
          #endif
        break;
      }
    break;

    case MSG :
      va_start( arg , format );
      vfprintf(stdout,format , arg );
      va_end(arg);
    break;
  }
}

void Titolo()
{
  printf("-----------------------------------------------------------------------------\n");
  printf("            I-TRACE! 0.9 theta  by EYE Soft");

#ifdef __WATCOMC__
  printf(" - Build WATCOM C/C++ v%d.%d",__WATCOMC__/100,__WATCOMC__%100);
#endif

#ifdef _MSC_VER
  printf(" - Build Visual C++ v%d.%d",_MSC_VER/1000,_MSC_VER%100);
#endif

  printf("\n");
  printf("-----------------------------------------------------------------------------\n");
}

void Statistiche()
{
  Num_prim_pres=0;
  if (Numsfere != 0) Num_prim_pres++;
  if (Numpiani != 0) Num_prim_pres++;
  if (Numtubi != 0) Num_prim_pres++;
  if (Numconi != 0) Num_prim_pres++;
  if (Numdischi != 0) Num_prim_pres++;
  if (Numboxes != 0) Num_prim_pres++;
  if (Numquad != 0) Num_prim_pres++;
  if (Numcsg != 0) Num_prim_pres++;
  if (Numtori != 0) Num_prim_pres++;
  if (Numtri != 0) Num_prim_pres++;
  if (Numpol != 0) Num_prim_pres++;
  if (Numnurbs != 0) Num_prim_pres++;
  if (Numsrev != 0) Num_prim_pres++;
  if (Numlinext != 0) Num_prim_pres++;
  if (Numhf != 0) Num_prim_pres++;

  Titolo();

  if (Num_prim_pres != 0)
  {
    printf("     Tipo       Numero      Numero ricerche intersezioni OK        \n");

    if (Numcsg!= 0)
      printf("   CSG        %8lu                 %11lu       %11lu       \n",Numcsg,Intcsg,Intcsgok);

    if (Numnurbs != 0)
      printf("   NURBS      %8lu\n",Numnurbs);
    if (Numsrev != 0)
      printf("   SOR        %8lu\n",Numsrev);
    if (Numlinext != 0)
      printf("   LIN.EXT.   %8lu\n",Numlinext);

    if (Numsfere != 0)
      printf("   SFERE      %8lu                 %11lu       %11lu       \n",Numsfere,Intsfere,Intsfereok);
    if (Numpiani!= 0)
      printf("   PIANI      %8lu                 %11lu       %11lu       \n",Numpiani,Intpiani,Intpianiok);
    if (Numtubi!= 0)
      printf("   CILINDRI   %8lu                 %11lu       %11lu       \n",Numtubi,Inttubi,Inttubiok);
    if (Numconi!= 0)
      printf("   CONI       %8lu                 %11lu       %11lu       \n",Numconi,Intconi,Intconiok);
    if (Numboxes!= 0)
      printf("   BOX        %8lu                 %11lu       %11lu       \n",Numboxes,Intboxes,Intboxesok);
    if (Numdischi!= 0)
      printf("   DISCHI     %8lu                 %11lu       %11lu       \n",Numdischi,Intdischi,Intdischiok);
    if (Numquad!= 0)
      printf("   QUADRICHE  %8lu                 %11lu       %11lu       \n",Numquad,Intquad,Intquadok);
    if (Numtori != 0)
      printf("   TORI       %8lu                 %11lu       %11lu       \n",Numtori,Inttori,Inttoriok);
    if (Numtri != 0)
      printf("   TRIANGOLI  %8lu                 %11lu       %11lu       \n",Numtri,Inttri,Inttriok);
    if (Numpol != 0)
      printf("   POLIGONI   %8lu                 %11lu       %11lu       \n",Numpol,Intpol,Intpolok);
    if (Numhf != 0)
      printf("   HF         %8lu                 %11lu       %11lu       \n",Numhf,Inthf,Inthfok);

    printf("-----------------------------------------------------------------------------\n");

  }
  printf("  Numero luci SPOT   : %3lu    Numero luci OMNI : %3lu \n",Numlucis,Numlucio);
  printf("  Numero luci ESTESE : %3lu    Numero luci AREA : %3lu \n",Numlucie,Numlucia);

  printf("-----------------------------------------------------------------------------\n");
  printf("  Raggi schermo  :    %15lu  trasmessi     :   %15lu \n",Numray,Numtrasm);
  printf("  Raggi rifratti :    %15lu  riflessi      :   %15lu \n",Numrrifr,Numrrifl);
  printf("  Raggi luce     :    %15lu  bloccati      :   %15lu \n",Numshad,Numbshad);
  printf("  Raggi ambiente :    %15lu\n",Numambray);
  printf("  Ambiente calc. :    %15lu  interpolati   :   %15lu \n",Numamb,Numinterp);
  printf("  Path conv.     :    %15lu  shadow cache  :   %15lu \n",Numconv,Num_shadow_cache);
  printf("  Raggi totali   :    %15lu",Numrrifr+Numrrifl+Numtrasm+Numray+Numshad+Numambray);
  printf("  Raggi/Sample  :   %15.5f \n",(DBL)(Numrrifr+Numrrifl+Numtrasm+Numray+Numshad+Numambray)/(DBL)Numray);
  printf("  Massima ricorsione raggiunta : %9lu \n",max_ric);
  printf("-----------------------------------------------------------------------------\n");
  printf("  Memoria : Tot = %d Min = %d Max = %d \n",tmalloc,smalloc,lmalloc);
  printf("  X minimo / massimo della scena : %10.4f   / %10.4f               \n",World->Wgrid->Min[X],World->Wgrid->Max[X]);
  printf("  Y minimo / massimo della scena : %10.4f   / %10.4f               \n",World->Wgrid->Min[Y],World->Wgrid->Max[Y]);
  printf("  Z minimo / massimo della scena : %10.4f   / %10.4f               \n",World->Wgrid->Min[Z],World->Wgrid->Max[Z]);

  printf("-----------------------------------------------------------------------------\n");

  Rt=difftime(FRt,SRt);
  Rh=(long int)(Rt/3600); Rt=(long int)fmod(Rt,3600);
  Rm=(long int)(Rt/60); Rs=(long int)fmod(Rt,60);

  Part=difftime(FPart,SPart);
  Parh=(long int)(Part/3600); Part=(long int)fmod(Part,3600);
  Parm=(long int)(Part/60); Pars=(long int)fmod(Part,60);

  printf("  Numero del frame : %9lu       VoxDataAllocati : %10lu          \n",Num_frame,VoxDataAllocati);
  printf("  Tempo di parsing       :  %2lu ore %2lu minuti %2lu secondi \n",Parh,Parm,Pars);
  printf("  Tempo di rendering     :  %2lu ore %2lu minuti %2lu secondi \n",Rh,Rm,Rs);
  printf("-----------------------------------------------------------------------------\n");
}


void Statistiche_globali()
{
  Num_prim_pres=0;
  if (Numsfere != 0) Num_prim_pres++;
  if (Numpiani != 0) Num_prim_pres++;
  if (Numtubi != 0) Num_prim_pres++;
  if (Numconi != 0) Num_prim_pres++;
  if (Numdischi != 0) Num_prim_pres++;
  if (Numboxes != 0) Num_prim_pres++;
  if (Numquad != 0) Num_prim_pres++;
  if (Numcsg != 0) Num_prim_pres++;
  if (Numtori != 0) Num_prim_pres++;
  if (Numtri != 0) Num_prim_pres++;
  if (Numpol != 0) Num_prim_pres++;
  if (Numnurbs != 0) Num_prim_pres++;
  if (Numsrev != 0) Num_prim_pres++;
  if (Numlinext != 0) Num_prim_pres++;
  if (Numhf != 0) Num_prim_pres++;

  printf("\n          STATISTICHE GLOBALI \n");
  Titolo();
  if (Num_prim_pres != 0)
  {
    printf("     Tipo       Numero      Numero ricerche intersezioni OK        \n");
    if (Numcsg!= 0)
      printf("   CSG        %8lu                 %11lu       %11lu       \n",Numcsg,GIntcsg,GIntcsgok);

    if (Numnurbs != 0)
      printf("   NURBS      %8lu\n",Numnurbs);
    if (Numsrev != 0)
      printf("   SOR        %8lu\n",Numsrev);
    if (Numlinext != 0)
      printf("   LIN.EXT.   %8lu\n",Numlinext);

    if (Numsfere != 0)
      printf("   SFERE      %8lu                 %11lu       %11lu       \n",Numsfere,GIntsfere,GIntsfereok);
    if (Numpiani!= 0)
      printf("   PIANI      %8lu                 %11lu       %11lu       \n",Numpiani,GIntpiani,GIntpianiok);
    if (Numtubi!= 0)
      printf("   CILINDRI   %8lu                 %11lu       %11lu       \n",Numtubi,GInttubi,GInttubiok);
    if (Numconi!= 0)
      printf("   CONI       %8lu                 %11lu       %11lu       \n",Numconi,GIntconi,GIntconiok);
    if (Numboxes!=0)
      printf("   BOX        %8lu                 %11lu       %11lu       \n",Numboxes,GIntboxes,GIntboxesok);
    if (Numdischi!= 0)
      printf("   DISCHI     %8lu                 %11lu       %11lu       \n",Numdischi,GIntdischi,GIntdischiok);
    if (Numquad!= 0)
      printf("   QUADRICHE  %8lu                 %11lu       %11lu       \n",Numquad,GIntquad,GIntquadok);
    if (Numtori != 0)
      printf("   TORI       %8lu                 %11lu       %11lu       \n",Numtori,GInttori,GInttoriok);
    if (Numtri != 0)
      printf("   TRIANGOLI  %8lu                 %11lu       %11lu       \n",Numtri,GInttri,GInttriok);
    if (Numpol != 0)
      printf("   POLIGONI   %8lu                 %11lu       %11lu       \n",Numpol,GIntpol,GIntpolok);
    if (Numhf != 0)
      printf("   HF         %8lu                 %11lu       %11lu       \n",Numhf,GInthf,GInthfok);

    printf("-----------------------------------------------------------------------------\n");
  }
  printf("  Numero luci SPOT   : %3lu    Numero luci OMNI : %3lu \n",Numlucis,Numlucio);
  printf("  Numero luci ESTESE : %3lu    Numero luci AREA : %3lu \n",Numlucie,Numlucia);
  printf("-----------------------------------------------------------------------------\n");
  printf("  Raggi schermo  :    %15lu  trasmessi     : %15lu  \n",GNumray,GNumtrasm);
  printf("  Raggi rifratti :    %15lu  riflessi      : %15lu  \n",GNumrrifr,GNumrrifl);
  printf("  Raggi luce     :    %15lu  bloccati      : %15lu  \n",GNumshad,GNumbshad);
  printf("  Raggi ambiente :    %15lu\n",GNumambray);
  printf("  Ambiente calc. :    %15lu  interpolati   : %15lu  \n",GNumamb,GNuminterp);
  printf("  Path conv.     :    %15lu  shadow cache  : %15lu  \n",GNumconv,GNum_shadow_cache);
  printf("  Raggi totali   :    %15lu\n",GNumrrifr+GNumrrifl+GNumtrasm+GNumray+GNumshad);
  printf("  Massima ricorsione raggiunta : %9lu \n",max_ric);
//  printf("  Tempo globale   :  %2lu ore %2lu minuti %2lu secondi \n",Preh,Prem,Pres);
  printf("-----------------------------------------------------------------------------\n");
}




void Verbose_stat(int Ys)
{
}

void Aggiorna_statistiche()
{
  if (Verbose==1)
    printf("\rSto calcolando la linea : %u su %u",Ys,Oss->Alt_schermo);
  else
    Verbose_stat(Ys);
}


void Usage()
{
  Titolo();
  printf("\n");
  printf("Modo d'uso : I-TRACE ");
  printf("Opzioni : \n");
  printf("\n");
  printf("\n");
  exit(EXIT_SUCCESS);
}
