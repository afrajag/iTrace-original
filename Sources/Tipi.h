#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <stdarg.h>

#ifdef __WATCOMC__
  #include <sys\stat.h>
  #include <i86.h>
  #include <conio.h>
  #include <io.h>
  #include <dos.h>
#endif

#ifdef _MSC_VER
  #include <sys\stat.h>
  #include <conio.h>
  #include <io.h>
  #include <dos.h>
  #define F_OK 0
  #define FSEEK1      //fseek -1
#endif


#define DBL double

#include "solve.h"

/* contiene tutte le definizioni di tipi  */

#define PARSE Barra(ftell(Fileparse),filedim);

#define DPMI_INT 0x31
#define MAX_PROF_GRID 10
#define MAX_NUMBER_OF_WAVES 10
#define EPSILON (float)0.000001
#define FAR_AWAY 1.0e+14

#ifndef PI
#define PI 3.1415926
#endif

#ifndef RAND_MAX
  #define RAND_MAX 32767
#endif

#define nrand()         ((DBL)rand()/(DBL)RAND_MAX)

#define rand32() ( (DBL)rand()/(DBL)RAND_MAX*0x80000000U )


#define CHECK( n ) \
    { if (!(n)) { fprintf( stderr, "Ran out of memory\n" ); exit(-1); } }

#define DIVW( rpt, pt ) \
    { (*pt)[X] = (*rpt)[X] / (*rpt)[W]; \
      (*pt)[Y] = (*rpt)[Y] / (*rpt)[W]; \
      (*pt)[Z] = (*rpt)[Z] / (*rpt)[W]; }

#define NEPSILON 0.0000001   /* Used to determine when things are too small. */
#define DIVPT( p, dn ) { ((p)[X]) /= (dn); ((p)[Y]) /= (dn); ((p)[Z]) /= (dn); }
#define maxV(surf) ((surf)->numV-1L)
#define maxU(surf) ((surf)->numU-1L)


#define random(n) ((long)((DBL)rand()/(DBL)RAND_MAX*(DBL)n))

#define MAX(a,b) ((a)>(b) ? (a) : (b))
#define MIN(a,b) ((a)<(b) ? (a) : (b))


typedef int boolean;
#define TRUE 1
#define FALSE 0


typedef unsigned char byte;
typedef unsigned int word;

typedef int TipoXYZ;
#define X 0
#define Y 1
#define Z 2
#define W 3
#define TETA 3
#define FI 4

#define PATH 1
#define RAY 0

#define VP 0
#define RIFLESSO 1
#define RIFRATTO 2
#define SHADOW 3
#define AMBIENT 4


#define PLANARE 1
#define SFERICA 2
#define CILINDRICA 3

#define PHONG_DISTRIB 0
#define COOK_DISTRIB  1
#define BLINN_DISTRIB 2
#define GAUSS_DISTRIB 3
#define REITZ_DISTRIB 4
/*
#define PHONG_SHADER 0
#define COOK_SHADER  1
*/
typedef enum { R=0 , G=1 , B=2 , F=3 , T=4 } TipoRGB;

typedef enum { BF , GRID , BSP , OCTREE } TipoOpt;

#define ERR 0
#define MSG 1

#define PARSING 0
#define PRE_PROCESS_TREE 1
#define OTHER 2

#define OMNI 0
#define SPOT 1
#define AREA 2
#define ESTESA 3

#define NO_CAST_SHADOW 1

#define NOPATT 1
#define IMAGE_MAP 2
#define BI_PATT 4
#define COLOR_MAPPED 8
#define PATT_MAPPED 16

#define NOBUMP 1
#define BUMP_MAP 2
#define NORMAL_BUMP 4
#define SLOPE_MAPPED 8
#define NORMAL_MAPPED 16

typedef enum {NOTILE,MATERIAL_MAP} Tipotiling;

typedef enum {TGA,PCX,RAW,GIF,BMP} Tipofile;

typedef enum {PALETTED,TRUE_COLOR} Tipopalette;

typedef enum {FONTELUCE,DUMMY_PRIM,SFERA,PIANO,BOX,TRIANGOLO,TUBO,
              CONO,DISCO,SURF_REV,CSG,QUADRICA,QUARTICA,TORO,
              GRIDOBJ,POLIGONO,NURBS,LIN_EXT,HF,BLOB,BEZIER_PATCH} Tipooggetto;

typedef enum {CSG_UN,CSG_IN,CSG_DI,CSG_FU} Tipooperazione;

typedef enum
{
  MONDO_TOKEN,CAMERA_TOKEN,LUCE_TOKEN,OGGETTO_TOKEN,GRAFFA_APERTA_TOKEN,GRAFFA_CHIUSA_TOKEN,
  LUCE_DIFFUSA_TOKEN,IDR_TOKEN,NEBBIA_TOKEN,DISTANZA_TOKEN,COLORE_SFONDO_TOKEN,POSIZIONE_TOKEN,PUNTA_A_TOKEN,
  APERTURA_TOKEN,ASPETTO_TOKEN,TILT_TOKEN,INTENSITA_TOKEN,COLORE_TOKEN,ATTENUAZIONE_TOKEN,
  SPOT_TOKEN,FALLOFF_TOKEN,VELOCITA_FALLOFF_TOKEN,SFERA_TOKEN,CENTRO_TOKEN,RAGGIO_TOKEN,PIANO_TOKEN,
  BOX_TOKEN,LATI_TOKEN,TRIANGOLO_TOKEN,TUBO_TOKEN,APICE_TOKEN,BASE_TOKEN,R_APICE_TOKEN,CONO_TOKEN,R_BASE_TOKEN,
  RAGGI_TOKEN,DISCO_TOKEN,TRASFORMAZIONE_TOKEN,ROTAZIONE_TOKEN,SCALA_TOKEN,TRASLAZIONE_TOKEN,MATERIALE_TOKEN,
  IMAGE_MAP_TOKEN,TGA_TOKEN,PCX_TOKEN,RAW_TOKEN,GIF_TOKEN,BMP_TOKEN,PROIEZIONE_TOKEN,ONCE_TOKEN,
  INTERPOLAZIONE_TOKEN,TURBOLENZA_TOKEN,OTTAVE_TOKEN,FREQUENZA_TOKEN,FASE_TOKEN,OMEGA_TOKEN,LAMBDA_TOKEN,
  COLORMAP_TOKEN,CHECKER_TOKEN,CERCHI_TOKEN,LEGNO_TOKEN,MARMO_TOKEN,LEOPARDO_TOKEN,
  GRANITO_TOKEN,BOZO_TOKEN,AGATA_TOKEN,MATTONI_TOKEN,GRADIENTE_TOKEN,SPOTTED_TOKEN,RADIALE_TOKEN,
  SFERICO_TOKEN,PITTURA_TOKEN,LIN_EXT_TOKEN,ALTEZZA_TOKEN,NORMALE_TOKEN,CANCELLETTO_TOKEN,
  SCACCHI_TOKEN,HEXAGON_TOKEN,CIRCLES_TOKEN,BRICKS_TOKEN,QUADRA_APERTA_TOKEN,QUADRA_CHIUSA_TOKEN,
  RIPPLES_TOKEN,BUMPS_TOKEN,DENTS_TOKEN,WRINKLES_TOKEN,AMBIENTE_TOKEN,DIFFUSO_TOKEN,NO_OPT_TOKEN,
  PHONG_TOKEN,SPECULAR_TOKEN,RUGOSITA_TOKEN,RIFLESSO_TOKEN,PIENO_TOKEN,CHIUSO_TOKEN,INFINITO_TOKEN,
  UNIONE_TOKEN,INTERSEZIONE_TOKEN,DIFFERENZA_TOKEN,SORGENTI_TOKEN,NO_SHADOW_TOKEN,NO_BLOCKING_TOKEN,
  QUICK_COLOR_TOKEN,FUSIONE_TOKEN,QUADRICA_TOKEN,CLIPPED_BY_TOKEN,INVERTITA_TOKEN,TORO_TOKEN,
  MANDELBROT_TOKEN,INCLUDE_TOKEN,DEFINE_TOKEN,ANGOLO_DI_VISTA_TOKEN,DISTANZA_FOCALE_TOKEN,STURM_TOKEN,
  MAT_SFONDO_TOKEN,VERTICI_TOKEN,TRIANGOLO_PHONG_TOKEN,BLINN_TOKEN,GAUSS_TOKEN,COOK_TOKEN,REITZ_TOKEN,
  BSP_TOKEN,BF_TOKEN,OCTREE_TOKEN,ARCOBALENO_TOKEN,TOLLERANZA_TOKEN,GLOSS_TOKEN,TRASLUCENZA_TOKEN,UP_TOKEN,
  AREA_TOKEN,ESTESA_TOKEN,UVSTEP_TOKEN,FOSCHIA_TOKEN,PARAMETRI_TOKEN,ANGOLI_TOKEN,
  DIREZIONE_SOLE_TOKEN,TRASPARENZA_TOKEN,EMITTENZA_TOKEN,METALLICO_TOKEN,POLIGONO_TOKEN,NURBS_TOKEN,
  SURF_REV_TOKEN,PATTERN_TOKEN,SCATTER_TOKEN,DENSITA_TOKEN,MATRIX_TOKEN,FINISH_TOKEN,MATTONI2_TOKEN,
  FILTER_TOKEN,ALL_TOKEN,BOUNDED_BY_TOKEN,CAUSTIC_TOKEN,MATERIAL_MAP_TOKEN,SMOOTH_TOKEN,FADE_POWER_TOKEN,
  FADE_DIST_TOKEN,HF_TOKEN,UNDEF_TOKEN,BLOB_TOKEN,COOK_TORRANCE_TOKEN,BEZIER_PATCH_TOKEN,IF_TOKEN,ELSE_TOKEN,
  END_TOKEN,WHILE_TOKEN,IFDEF_TOKEN,IFNDEF_TOKEN,SWITCH_TOKEN,CASE_TOKEN,RANGE_TOKEN,BREAK_TOKEN,
  WARPS_TOKEN,REPEAT_TOKEN,OFFSET_TOKEN,FLIP_TOKEN,RAMP_WAVE_TOKEN,TRIANGLE_WAVE_TOKEN,SINE_WAVE_TOKEN,
  SCALLOP_WAVE_TOKEN,SLOPE_MAP_TOKEN,PATTERN_MAP_TOKEN,WAVES_TOKEN,ORTHOGRAFIC_TOKEN,PANORAMIC_TOKEN,
  FISHEYE_TOKEN,PRINT_TOKEN,NORMAL_MAP_TOKEN,TRASMIT_TOKEN,

  CHECK_DEFINE_TOKEN,FINE_FILE_TOKEN,

  X_RIS_TOKEN,Y_RIS_TOKEN,QUALITA_TOKEN,CLIP_TOKEN,OTTIMIZZAZIONE_TOKEN,AMB_SAMPLING_TOKEN,SHUTTER_TOKEN,
  FRAMES_TOKEN,FRAME_LENGTH_TOKEN,START_TIME_TOKEN,CUTOFF_TOKEN,MAXRECUR_TOKEN,SOGLIA_TOKEN,ADAPTIVE_TOKEN,
  SAMPLE_TOKEN,GRID_TOKEN,LIBRARY_TOKEN,JITTER_TOKEN
  } Tipotoken;

typedef struct
{
  unsigned LargestBlockAvail;
  unsigned MaxUnlockedPage;
  unsigned LargestLockablePage;
  unsigned LinAddrSpace;
  unsigned NumFreePagesAvail;
  unsigned NumPhysicalPagesFree;
  unsigned TotalPhysicalPages;
  unsigned FreeLinAddrSpace;
  unsigned SizeOfPageFile;
  unsigned Reserved[3];
} meminfo;


typedef struct {
    DBL x, y;
} Point2;


typedef struct
        {
          Tipotoken Token;
          char *Keyword;
        } Tipoassociazioni;


typedef DBL Vettore2d[2];
typedef DBL Vettore[3];
typedef DBL Vettore4d[4];
typedef DBL Tipocolore[5];

typedef int Grid_index[3];
typedef short int Tipostep[MAX_PROF_GRID];


typedef DBL Mat3x3[3][3];

typedef struct
{
  Mat3x3 Mat;
  Vettore Trasl;
} Matrix;

typedef struct
{
  Matrix Dir,Inv;
} Trasformazione;

typedef Trasformazione *Punttrasf;


#define CLASSIC_TRASF 0
#define TURBULENCE 1
#define REPEAT 2
#define SPIRAL 3
#define BLACK_HOLE 4

typedef struct Warp *Puntwarp;
typedef struct Warp
{
  int tipo;
  Punttrasf Ctrasf;

  Vettore Turb;
  DBL Omega,Lambda;
  short int Octaves;

  int Asse,Larg;
  Vettore Offset,Flip;

  Puntwarp Next_warp;
} Warp;


typedef unsigned char Pal_col[5];
typedef struct Image *Puntimage;
typedef struct Image
        {
          char Nome[1024];
          Tipofile Tipo;   /* TGA,PCX,RAW,GIF,BMP */
          int Proiezione;
          boolean Once;
          int Smooth;
          Tipopalette Pal_tipo;  /* PALETTED,TRUECOLOR */
          int Num_col;
          Pal_col *Palette;
          byte *Data;
          DBL Global_filter,Global_trasmit;
          DBL Amount;
          long int Larg;
          long int Alt;
        } Image;

typedef struct Tipopattern *Puntpattern;
typedef struct Tipobump *Puntbump;
typedef struct Tipofinish *Puntfinish;

/*
  mappa generale, serve per :
  color_map
  slope_map
  pattern_map
  normal_map
  finish_map   //in futuro
*/

#define COLOR_MAP 0
#define SLOPE_MAP 1
#define PATTERN_MAP 2
#define NORMAL_MAP 3

typedef union
{
  Tipocolore col;    //color_map
  Vettore2d slope;   //slope_map
  Puntpattern patt;  //pattern_map
  Puntbump bump;     //normal_map
} mapval;

typedef struct Tipomap *Puntmap;
typedef struct Tipomap
        {
          DBL ind;
          mapval vals;
        } Tipomap;


typedef struct
{
  Vettore Normale,Vdir,Ldir;
  Tipocolore Col_sup,Col_luc,Filtro;
  DBL Cos_a;
  Puntfinish Fin;
} Shader_struct;

typedef struct Tipofinish
        {
          DBL Rugosita,Emittenza,IOR;
          DBL Gloss,Traslucenza,Caustpow,Caustint,Fadedist,Fadepow;
          Tipocolore Specular,Diffuso,Riflesso,Ambiente;
          DBL Specbright,Diffbright;
          int Distribuzione,Pieno,Metallico;
          void (*Shader)(Tipocolore,Shader_struct *);
        } Tipofinish;


#define RAMP 0
#define TRIANGLE 1
#define SINE 2
#define SCALLOP 3

typedef struct Pattstruct *Puntpattstruct;
typedef struct Pattstruct
{
  int Patt3d;
  DBL Turb,Freq,Phase,Omega,Lambda;
  short int Octaves;
  int Wave_type;
  union
  {
    DBL Mortar;
    Vettore Gradient_vet;
    int Iterazioni;
    int Numero_onde;
  } vals;
} Pattstruct;


typedef struct Tipobump
        {
          DBL (*Bump_fun)(Vettore Pos,Tipobump Bump,Vettore Normal);
          int Bump3d;
          Image *Bumpmap;
          Puntwarp Warps;
          Puntmap Slopemap;
          int numsmap;
          DBL Bump_amount;

          DBL (*Patt_fun)(Vettore Pos,Puntpattstruct);
          Pattstruct patt;

          Tipobump *Next_bump;
        } Tipobump;


typedef struct Tipopattern
{
  DBL (*Patt_fun)(Vettore Pos,Puntpattstruct);
  Tipocolore Color,Colore1,Colore2,Colore3,Mu;
  Image *Imagemap;
  Puntwarp Warps;
  Puntmap Colormap;    //color_map e pigment_map
  int numcmap;

  Pattstruct patt;

  Tipopattern *Next_pattern;
} Tipopattern;


typedef struct Tile *Punttile;
typedef struct Tile
        {
          Tipotiling Tipo;    //NOTILE -  MATERIAL_MAP
          int Num_tile;
          Puntpattern Tilepattern; //qui ci sono tutti i dati per decidere quale tile

          Punttile *Tiles;         //servono per MATERIAL_MAP
          //Punttmap Tilemap;    //serve per MATERIAL_MAP e AVERAGE

          // questi servono per NOTILE
          Puntpattern Pattern;
          Puntfinish Finish;
          Puntbump Bump;
        } Tile;

#define PERSPECTIVE 0
#define ORTHOGRAFIC 1
#define PANORAMIC 2
#define FISHEYE 3


typedef struct Osservatore *Puntoss;
typedef struct Osservatore
        {
          Vettore Posizione,             //posizione camera
                  Target,                //Punto di vista
                  Vista_dir,             //Direzione di vista
                  Up,                    //Up vector
                  X_vers,                //Asse orizzontale dello schermo
                  Y_vers,                //Asse Verticale dello schermo
                  Primo_raggio;          //Raggio Oss -> Punto(x=0 y=0)
          DBL  Lung_foc,              //Lunghezza focale
                  fov,                   //angolo di vista
                  Apertura,              //apertura obiettivo
                  Lung_vers,             //Lunghezza Asse orizzontale dello schermo
                  Tilt_ang,              //angolo di tilting
                  Target_dist,           //distanza oss->target
                  aspetto;               //aspect ratio
          int Xiniz,Yiniz,Xfin,Yfin,     //finestra da renderizzare
              Larg_schermo,Alt_schermo;  //larghezza altezza immagine
          int Renderer;
          Punttrasf Camera_trasf;
          int Blur,tipo;
        } Osservatore;


typedef struct
        {
          Vettore Centro;
          DBL Raggio,Raggio_2,Cache_val;
        } Sfera_prim;

typedef struct
        {
          Vettore Centro,Normale;
          DBL Cache_val;
        } Piano_prim;

typedef struct
        {
          Vettore Centro;
          DBL Raggio,Raggio_2,Altezza,Altezzadiv2;
          boolean Chiuso,Infinito;
        } Tubo_prim;

typedef struct
        {
          Vettore Centro;
          DBL Raggio1,Raggio2,Altezza,Altezzadiv2,Normaley,a,b;
          boolean Chiuso,Infinito;
        } Cono_prim;

typedef struct
        {
          Vettore Lati,Centro;
        } Box_prim;


typedef struct
        {
          Vettore Centro,v,w,Normale;
          DBL Raggio_est,Raggio_int,Raggio_est_2,Raggio_int_2;
        } Disco_prim;

typedef struct
        {
          Vettore Term_2,Term_mix,Term;
          DBL Costante;
        } Quadrica_prim;

typedef struct
        {
          DBL R_mag,R_min,R_mag_2,R_min_2;
          boolean Sturm;
          Vettore Centro;
        } Toro_prim;

typedef struct
        {
          Vettore p[3],e[3],vnorm[3];
          Vettore Normale,b;
          TipoXYZ Index;
          boolean Phong;
          DBL d;
        } Triangolo_prim;

typedef struct
        {
          Vettore *p,Normale;
          TipoXYZ Dominante;
          DBL d;
          Vettore2d *p2d;
          int Num_verts;
        } Poligono_prim;


typedef struct
        {
          Vettore Min,Max;
        } Bound;


typedef struct Primitiva *Tipoprimitiva;


/*
 * Sampled point on a surface.  This contains the point, normal and
 * surface coordinates (u,v).  This structure is passed to the rendering
 * code for shading, etc.
 */
typedef struct
        {
          Vettore point, normal;   /* Point on surface, normal at that point */
          DBL normLen;          /* Used for normalizing normals */
          DBL u, v;             /* Parameters, e.g., used for texture mapping. */
     /* Note the parameter's range is determined by the surface's knot vector,
     * i.e., u goes from kvU[orderU-1] to kvU[numU], and likewise for v */
        } SurfSample;

#define MAXORDER 20         /* Maximum order allowed (for local array sizes) */

typedef struct
        {
          /* Number of Points in the U and V directions, respectivly */
          long numU, numV;
          /* Order of the surface in U and V (must be >= 2, < MAXORDER) */
          long orderU, orderV;
          /* Knot vectors, indexed as [0..numU+orderU-1] and [0..numV+orderV-1] */
          DBL * kvU, * kvV;
          /* Control points, indexed as points[0..numV-1][0..numU-1] */
          /* Note the w values are *premultiplied* with the x, y and z values */
          Vettore4d ** points;

          /* These fields are added to support subdivision */
          boolean strV0, strVn,   /* Edge straightness flags for subdivision */
                  strU0, strUn;
          boolean flatV, flatU;   /* Surface flatness flags for subdivision */
          SurfSample c00, c0n,
                     cn0, cnn;    /* Corner data structures for subdivision */
          Tipoprimitiva triangoli;
          DBL SubdivTolerance;
        } NurbSurface_prim;

typedef Vettore coppianorm[2];
typedef struct
        {
          int Nx,Nz,Smooth;
          Vettore **Normvert,Pixsize,Max,Min;
          coppianorm **Normtri;
          Image *Ima;
        } Hf_prim;


typedef struct
        {
          Vettore ci;
          DBL ri,si,ri2,c4,c2,c0,c[5];
        } bcomp;

typedef struct Clist
        {
          bcomp Data;
          Clist *Next;
        } Clist;

typedef struct
        {
          DBL Soglia;
          int components,Sturm;
          bcomp *Carray;
        } Blob_prim;



typedef struct
        {
          Tipooperazione Operazione;
          Tipoprimitiva Primitive,Oggbase;
        } CSG_prim;



typedef struct VoxData {
                         Tipoprimitiva Data;
                         VoxData *Next;
                       } VoxData;

typedef struct
        {
          VoxData ****Voxel;
          int Nx,Ny,Nz;
          Vettore Voxsize;
          Vettore Max,Min;
          int Xsize,Ysize,Zsize;
          Tipoprimitiva Primitive;
        } Grid;

typedef Grid *Puntgrid;

typedef struct
        {
          Grid *Objgrid;
        } Grid_prim;


typedef union
        {
          Sfera_prim *Def_sfera;
          Piano_prim *Def_piano;
          Triangolo_prim *Def_triangolo;
          Tubo_prim *Def_tubo;
          Cono_prim *Def_cono;
          Box_prim *Def_box;
          Disco_prim *Def_disco;
          CSG_prim *Def_CSG;
          Quadrica_prim *Def_quadrica;
          Toro_prim *Def_toro;
          Grid_prim *Def_grid;
          Poligono_prim *Def_poligono;
          NurbSurface_prim *Def_nurbs;
          Hf_prim *Def_hf;
          Blob_prim *Def_blob;
          // Quartica_prim *Def_Quartica;
        } Definizioni;

typedef struct Cache_tree
        {
          Tipoprimitiva Obj;
          Cache_tree *Riflesso,*Rifratto,*Ambient;
        } Cache_tree;
typedef Cache_tree *Punt_cache_tree;

typedef struct
        {
          Vettore Start,Direzione;
          DBL Intensita;
          int Tipo;
        } Raggio;

typedef struct Intersezione
        {
          DBL Parametro;
          Vettore Posizione,Normale;
          boolean Interno;
          Punttile Texture;
          Tipoprimitiva Int_prim;
        } Intersezione;

typedef Intersezione *Punt_int;

#define NO_SHADOW 1
#define NO_BLOCKING 2
#define NO_OPT 4
#define INVERTITA 8
#define INFINITA 16
#define OPACA 32


typedef struct Primitiva
        {
          Tipoprimitiva Clip,Prossima_prim,Parent;
          Bound Bounding;
          Tipocolore Quick_color;
          int flags;
          int ustep,vstep;
          unsigned long counter;
          Punttrasf Prim_trasf;

          byte (*Clip_int)(Raggio,Tipoprimitiva,Punt_int,DBL,DBL,boolean);
          byte (*Intersezioni)(Raggio,Tipoprimitiva,Punt_int,DBL,DBL,boolean);
          void (*Normale)(Vettore,Tipoprimitiva,Vettore);

          int Default_text;
          Punttile Texture;
          Tipooggetto Tipo;
          Definizioni Def;
        } Primitiva;

typedef struct path
        {
          Vettore Pos,Inc_dir,Normale;
          DBL Cos_a;
          Tipocolore Inc_col,Filter_for_refr,Col_sup;
          Puntfinish Fin;
          Tipoprimitiva *Cache_object;
        } path;
typedef path *Puntpath;

typedef struct Luce
        {
          struct Luce *Next_luce;
          boolean Scatter;
          DBL t1,t2;
          int Iactive;
          Vettore Posizione;
          int Tipo,flags,Actmaxric;
          DBL Intensita,Raggio,Attenuazione,ser,prob,pprob;
          Tipocolore Colore;
          Vettore Spot_centro,Spot_dir,assex,assey;
          DBL Apertura,Falloff,Vel_falloff;
          Punttrasf L_trasf;
          path *Light_path;
          Tipoprimitiva *Cache_object;
        } Luce;
typedef Luce *Tipofonte;

typedef struct Sint
        {
          DBL tmin,tmax;
          int intervallo;
        } Sint;           //Scatter intersection

typedef struct
        {
          DBL Distanza,Apertura,Falloff,Ang_max,Ang_min;
          int numcmap;
          Puntmap Colormap;
          Vettore Sun_dir;
          DBL Trasparenza;
        } Arcobaleno_struct;

typedef Arcobaleno_struct *Punt_arcobaleno;

typedef struct
        {
          Tipoprimitiva Prim;
          DBL IOR;
          boolean Entrante;
        } IOR_data;

#define COMPRESSED 1
#define TGA_OUT 2
#define PNG_OUT 3

typedef struct
        {
          DBL Soglia,Turbulence,Distance,Jitter;
          Punttrasf Trasf;
          int nstep,Max_level;
        } Scatter_struct;
typedef Scatter_struct *Punt_scatter;


#define BOX_FILTER
#define GAUSS_FILTER

typedef struct
        {
          Tipocolore Contrasto;
          boolean Adaptive;
          int Act_samp;
          int Nsamp;
          int Smooth;
          int Filter_type;
          Punt_arcobaleno Arcobaleno;
          int Ambient_sampling;
          int Actrecur;
          DBL Cutoff;
          int Maxrecur;
          char Nome_file[1024];
          int Out_type;
          Tipocolore Diffuse_color;
          DBL Diffuse_intensity;
          int Qualita;
          Tipocolore Fog,Mist;
          DBL Fog_dist,Mist_dist,Mist_start,Mist_turbulence;
          int Mist_step;
          Punttrasf Mist_trasf;
          boolean Fog_present,Mist_present;

          Punt_scatter Scatter;
          DBL Atmosf_IOR;
          IOR_data Pila_ior[256];
          int Actual_ior_depth,Prima_ricor_rifr;
          boolean Rifl_poss;
          Tipocolore Colore_sfondo;
          Punttile Back_text;
          Tipoprimitiva Cache_obj,Primitive,Unbounded;
          TipoOpt Opt;
          Grid *Wgrid;

          void (*Check_shadow)(Tipocolore,Tipoprimitiva &,Raggio,DBL);
          void (*Ricerca_intersezione)(Raggio);
          void (*Shade)(Intersezione,Raggio,Tipocolore);

          int Numluci,usetree;
          DBL tsef;
          Tipofonte Luci,*Light_list;
        } Mondo;


#define DFLOAT 0
#define DVECTOR 1
#define DCOLOR 2
#define DOGG 3
#define DCSG 4
#define DMATERIAL 5
#define DTILE 6
#define DPATTERN 7
#define DFINISH 8
#define DBUMP 9
#define DCOLOR_MAP 10
#define DCAMERA 11
#define DLIGHT 12
#define DSTRING 13
#define DPATTERN_MAP 14
#define DSLOPE_MAP 15
#define DNORMAL_MAP 16
#define DTRANSFORM 17


#define MAX_DEFINE 1000
typedef struct
        {
          char *Keyword;
          void *Data;
          int Tipo,user;
        } Tipodefine;

#define MAX_PATH 10
typedef struct
        {
          char *path;
        } Tipopath;

#define IF 0     // vale per IF IFDEF e IFNDEF
#define WHILE 1
#define SWITCH 2
#define CASE 3

#define MAX_DIRECTIVE 128
typedef struct
        {
          int tipo,skip,pos,sat;
          DBL val;
          char cond[1024];
        } Tipodirective;


typedef struct Mem *Puntmem;
typedef struct Mem
        {
          void *Data;
          Puntmem Next;
        } Mem;

#define UNSAMPLED 0
#define SAMPLED 1
#define SUPERSAMPLED 2

typedef struct
{
  Tipocolore *Colore;
  int *Stato;
} Line;

typedef struct Radtree *Punttree;
typedef struct Radtree
        {
          Tipocolore Incrad,prevrad,min,max,med;
          int numvalue,isleaf;
          Punttree Figli[32];
        } Radtree;

#define DIFF_TETA 0
#define DIFF_FI 1
#define SPEC_TETA 2
#define SPEC_FI 3
#define LIGHT_TETA 4
#define LIGHT_FI 5
#define LIGHT_SELECT 6
#define MAX_STRAT_DIM 7

typedef unsigned int Strata[MAX_STRAT_DIM];
typedef Strata *Punt_strata;

//EOF
