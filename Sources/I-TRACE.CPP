#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "tga.h"

#define DEBUF setvbuf(stdout,NULL,_IONBF,0);\
              setvbuf(stderr,NULL,_IONBF,0);

#define INBUF setvbuf(stdout,NULL,_IOFBF,1000);\
              setvbuf(stderr,NULL,_IOFBF,1000);


long int Intsfere,Inttubi,Intconi,Intpiani,Intdischi,Intboxes,
         Intcsg,Intquad,Inttori,Inttri,Intpol,Inthf,Intblob,
         Numsfere,Numtubi,Numconi,Numpiani,Numdischi,Numboxes,
         Numcsg,Numquad,Numtori,Numtri,Numpol,Numnurbs,Numsrev,
         Numlinext,Numgentri,Numhf,Numblob,
         Intsfereok,Inttubiok,Intconiok,Intpianiok,Intdischiok,
         Intboxesok,Intcsgok,Intquadok,Inttoriok,Inttriok,Intpolok,
         Inthfok,Intblobok,
         Numlucis,Numlucio,Numlucie,Numlucia,Numray,Numrrifr,
         Numrrifl,Numtrasm,Numshad,Numbshad,Num_shadow_cache,
         Numambray,Numamb,Numinterp,Numconv,Profmed=0,Numero_linea=1;

long int GIntsfere=0,GInttubi=0,GIntconi=0,GIntpiani=0,
         GIntdischi=0,GIntboxes=0,GIntcsg=0,GIntquad=0,
         GInttori=0,GInttri=0,GIntpol=0,GInthf=0,GIntblob=0,
         GIntsfereok=0,GInttubiok=0,GIntconiok=0,GIntpianiok=0,
         GIntdischiok=0,GIntboxesok=0,GIntcsgok=0,GIntquadok=0,
         GInttoriok=0,GInttriok=0,GIntpolok=0,GInthfok,GIntblobok=0,
         GNumray=0,GNumrrifr=0,GNumrrifl=0,GNumtrasm=0,GNumshad=0,
         GNumbshad=0,GNum_shadow_cache=0,GNumambray=0,GNumamb=0,
         GNuminterp=0,GNumconv;

long VoxDataAllocati=0;

time_t FRt,SRt,FPart,SPart;
DBL Rt,Part;
long int Rh,Rm,Rs,Parh,Parm,Pars;
unsigned long int tmalloc=0,lmalloc=0,smalloc=0xffffffffUL;

byte Verbose=1;
boolean Stop=TRUE,Continua=FALSE;

word Dim_buffer=0;

int Max_token;
Tipoassociazioni *Tabella;
int Max_ini_token;
Tipoassociazioni *Tab_ini;

int nmp=1;


Osservatore *Oss;
Mondo *World;

byte Recur,Colr,Colg,Colb;
Tipocolore Colore;
int Num_prim_pres,Prevy,Linee,Inizio_rend,Ys,Xs,j,i,Index;
int Gd,Gm;
Vettore Inizx,Iniz,Vis,Yspost,Xspost;
Raggio Ray;
char Ch;
FILE *Nome;
int Handlefile;
TGAHeader Header;
char *Buff;
long int Timerid,Tempo;
DBL Tempv;
int State;

word Num_colori;

DBL *Sintab;
DBL *Rtable;
short *Hashtable;
DBL Frequenze[MAX_NUMBER_OF_WAVES];
Vettore Sorgenti[MAX_NUMBER_OF_WAVES];

char File_ini[1024];
char File_parse[1024];
FILE *Fileparse;

int Spin_ind=0;
char *Key_stringa;
Vettore2d *Jitt;
Punttree mytree;
Punt_strata Strat_samp;

Punttile Default_text;
unsigned int Oldnum=0;
Punt_int Hits;
int Numhits=0;
int max_ric=1;

DBL Time=0.0,Start_time=0.0,deltaT=0.0,Shutter_speed=0.5,Frame_length=1.0;
boolean Motion_blur=FALSE,Animation=FALSE;
long int Num_frame = 0;
int Start_frame=0,End_frame=0;
int Sub_frame=0;
unsigned long int *rand_gen;
int num_rand;

Tipodefine Tavola_define[MAX_DEFINE];
int ind_def;

Tipopath Tavola_path[MAX_PATH];
int ind_path;

Tipodirective Tavola_directive[MAX_DIRECTIVE];
int ind_dir;

/*  AMBIENT ALLA RADIANCE */

Tipocolore  ambval;           /* global ambient component */
DBL  ambacc;          /* ambient accuracy */
int  ambres;             /* ambient resolution */
int  ambdiv;             /* number of divisions for calculation */
int  ambssamp;           /* number of super-samples */
int  ambounce;           /* number of ambient bounces */
DBL  maxarad;         /* maximum ambient radius */
DBL  minarad;         /* minimum ambient radius */

/*  FINE AMBIENT ALLA RADIANCE */

//  PER GNU

long filelength(FILE *f)
{
  long act,lun;
  act=ftell(f);
  fseek(f,0L,SEEK_END);
  lun=ftell(f);
  fseek(f,act,SEEK_SET);
  return lun;
}

#ifdef _linux_
  void sound(int f) { }
  void nosound() { }
  void delay(int f) { }
  int kbhit(void) { return 0; }
  char* strupr(char* appo)
  {
    int len=strlen(appo);
    for (int n=0; n<len; n++) appo[n]=toupper(appo[n]);
    return appo;
  }
#endif

#ifdef _MSC_VER
  void sound(int f) { }
  void nosound() { }
  void delay(int f) { }
  int kbhit(void) { return _kbhit();}
  char* strupr(char* appo) { return _strupr(appo); }
  int access(char *path,int mode) {return _access(path,mode); }
#endif

void reset_var()
{
  Intsfere=Inttubi=Intconi=Intpiani=Intdischi=Intboxes=Intcsg=
  Intquad=Inttori=Inttri=Intpol=Inthf=Intblob=0;

  Numsfere=Numtubi=Numconi=Numpiani=Numdischi=Numboxes=Numcsg=
  Numquad=Numtori=Numtri=Numpol=Numnurbs=Numsrev=Numlinext=Numhf=
  Numblob=Numgentri=0;

  Intsfereok=Inttubiok=Intconiok=Intpianiok=Intdischiok=Intboxesok=
  Intcsgok=Intquadok=Inttoriok=Inttriok=Intpolok=Inthfok=Intblobok=0;

  Numlucis=Numlucio=Numlucie=Numlucia=0;

  Numray=Numrrifr=Numrrifl=Numtrasm=Numshad=Numbshad=Num_shadow_cache=
  Numambray=Numamb=Numinterp=Numconv=0;

  VoxDataAllocati=0;
}

void accumulate_var()
{
  GIntsfere+=Intsfere;
  GInttubi+=Inttubi;
  GIntconi+=Intconi;
  GIntpiani+=Intpiani;
  GIntdischi+=Intdischi;
  GIntboxes=+Intboxes;
  GIntcsg+=Intcsg;
  GIntquad+=Intquad;
  GInttori+=Inttori;
  GInttri+=Inttri;
  GIntpol+=Intpol;
  GInthf+=Inthf;
  GIntblob+=Intblob;

  GIntsfereok+=Intsfereok;
  GInttubiok+=Inttubiok;
  GIntconiok+=Intconiok;
  GIntpianiok+=Intpianiok;
  GIntdischiok+=Intdischiok;
  GIntboxesok+=Intboxesok;
  GIntcsgok+=Intcsgok;
  GIntquadok+=Intquadok;
  GInttoriok+=Inttoriok;
  GInttriok+=Inttriok;
  GIntpolok+=Intpolok;
  GInthfok+=Inthfok;
  GIntblobok+=Intblobok;

  GNumray+=Numray;
  GNumrrifr+=Numrrifr;
  GNumrrifl+=Numrrifl;
  GNumtrasm+=Numtrasm;
  GNumshad+=Numshad;
  GNumbshad+=Numbshad;
  GNum_shadow_cache+=Num_shadow_cache;
  GNumamb+=Numamb;
  GNumambray+=Numambray;
  GNuminterp+=Numinterp;
  GNumconv+=Numconv;
}

main(int argc,char **argv)
{
char *ptr;

  Key_stringa=(char *) malloc(1024*sizeof(char));
  State=OTHER;
  strcpy(File_parse,"");
  DEBUF
  if (argc==1) Usage();

  Titolo();
  Init_tabella();
  Init_world();
  Init_camera(Oss);
  Initialize_noise();

  if ((ptr=getenv("ITR_INI"))==NULL)
    strcpy(File_ini,"i-trace.ini");
  else
    strcpy(File_ini,ptr);

  Parse_file_ini();

  Command_line(argc,argv);

  if (Animation==TRUE)
    Mainloop_animato(argc,argv);
  else
    Mainloop(argc,argv);
  free(Key_stringa);
}
