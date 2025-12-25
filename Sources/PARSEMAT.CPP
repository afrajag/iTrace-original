#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"
#include "material.h"

#define Back(c) ungetc(c,Fileparse);

extern char Ch;

extern Punttile Default_text;

extern Mondo *World;
extern Osservatore *Oss;

extern Tipoassociazioni *Tabella;
extern int Max_token;
extern Tipoassociazioni *Tab_ini;
extern int Max_ini_token;

extern FILE *Fileparse;
extern char File_parse[1024];
extern char File_ini[1024];

extern int Spin_ind;
extern char *Key_stringa;
extern unsigned int Oldnum;

extern DBL Shutter_speed,Frame_length,Start_time;
extern int Start_frame,End_frame;
extern boolean Animation;

extern Puntmap Agatamap,Bozomap,Graymap,Mandelmap,Marblemap,Radialmap,Woodmap;
extern Puntmap Rampmap2,Rampmap3;

extern int filedim;
extern int ind;
extern int parsepos;

extern Tipodefine Tavola_define[MAX_DEFINE];
extern int ind_def;
extern Tipopath Tavola_path[MAX_PATH];
extern int ind_path;
extern Tipodirective Tavola_directive[MAX_DIRECTIVE];
extern int ind_dir;
extern int State;

// INIZIO TRASFORMAZIONI

void Add_trasf_to_Bump(Puntbump &Bump,Trasformazione Tmp)
{
Puntbump Scan_bump;
Puntwarp Actw;
int i;

  Actw = (Puntwarp) malloc(sizeof(Warp));
  if (Actw==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare il warp\n");

  Actw->Ctrasf = (Punttrasf) malloc(sizeof(Trasformazione));
  if (Actw->Ctrasf==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la trasformazione\n");

  Actw->tipo=CLASSIC_TRASF;
  Copia_trasf(*(Actw->Ctrasf),Tmp);

  Scan_bump=Bump;
  while(Scan_bump!=NULL)
  {
    if (Scan_bump->Bump3d&NORMAL_MAPPED)
    {
      for (i=0;i<Scan_bump->numsmap;i++)
        Add_trasf_to_Bump(Scan_bump->Slopemap[i].vals.bump,Tmp);
    }
    Componi_warp(Scan_bump->Warps,Actw);

    Scan_bump=Scan_bump->Next_bump;
  }
  free(Actw->Ctrasf);
  free(Actw);
}

void Add_warp_to_Bump(Puntbump &Bump,Puntwarp warp)
{
Puntbump Scan_bump;
Puntwarp Actw;
int i;

  Actw = (Puntwarp) malloc(sizeof(Warp));
  if (Actw==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare il warp\n");

  Actw->Ctrasf = (Punttrasf) malloc(sizeof(Trasformazione));
  if (Actw->Ctrasf==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la trasformazione\n");

  *Actw=*warp;

  Scan_bump=Bump;
  while(Scan_bump!=NULL)
  {
    if (Scan_bump->Bump3d&NORMAL_MAPPED)
    {
      for (i=0;i<Scan_bump->numsmap;i++)
        Add_warp_to_Bump(Scan_bump->Slopemap[i].vals.bump,warp);
    }
    Componi_warp(Scan_bump->Warps,Actw);

    Scan_bump=Scan_bump->Next_bump;
  }
  free(Actw->Ctrasf);
  free(Actw);
}


void Add_trasf_to_Pattern(Puntpattern &Patt,Trasformazione Tmp)
{
Puntpattern Scan_patt;
Puntwarp Actw;
int i;

  Actw = (Puntwarp) malloc(sizeof(Warp));
  if (Actw==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare il warp\n");

  Actw->Ctrasf = (Punttrasf) malloc(sizeof(Trasformazione));
  if (Actw->Ctrasf==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la trasformazione\n");

  Actw->tipo=CLASSIC_TRASF;
  Copia_trasf(*(Actw->Ctrasf),Tmp);

  Scan_patt=Patt;
  while(Scan_patt!=NULL)
  {
    if (Scan_patt->patt.Patt3d&PATT_MAPPED)
    {
      for (i=0;i<Scan_patt->numcmap;i++)
        Add_trasf_to_Pattern(Scan_patt->Colormap[i].vals.patt,Tmp);
    }

    Componi_warp(Scan_patt->Warps,Actw);

    Scan_patt=Scan_patt->Next_pattern;
  }
  free(Actw->Ctrasf);
  free(Actw);
}

void Add_warp_to_Pattern(Puntpattern &Patt,Puntwarp warp)
{
Puntpattern Scan_patt;
Puntwarp Actw;
int i;

  Actw = (Puntwarp) malloc(sizeof(Warp));
  if (Actw==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare il warp\n");

  Actw->Ctrasf = (Punttrasf) malloc(sizeof(Trasformazione));
  if (Actw->Ctrasf==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la trasformazione\n");

  *Actw=*warp;

  Scan_patt=Patt;
  while(Scan_patt!=NULL)
  {
    if (Scan_patt->patt.Patt3d&PATT_MAPPED)
    {
      for (i=0;i<Scan_patt->numcmap;i++)
        Add_warp_to_Pattern(Scan_patt->Colormap[i].vals.patt,warp);
    }

    Componi_warp(Scan_patt->Warps,Actw);

    Scan_patt=Scan_patt->Next_pattern;
  }
  free(Actw->Ctrasf);
  free(Actw);
}


void Add_trasf_to_Tile(Punttile &Text,Trasformazione Tmp)
{
int i;

  switch (Text->Tipo)
  {
    case NOTILE :
      if (Text->Bump!=NULL)
        Add_trasf_to_Bump(Text->Bump,Tmp);
      if (Text->Pattern!=NULL)
        Add_trasf_to_Pattern(Text->Pattern,Tmp);
    break;

    case MATERIAL_MAP :
      if (Text->Tilepattern!=NULL)
      {
        Add_trasf_to_Pattern(Text->Tilepattern,Tmp);
      }

      for (i=0; i<Text->Num_tile; i++)
        Add_trasf_to_Tile(Text->Tiles[i],Tmp);
    break;

    default : break;
  }
}


void Add_trasf_to_Prim(Tipoprimitiva &Prim,Trasformazione Tmp)
{
Tipoprimitiva Scan;

  if (Prim->Tipo==CSG)  //La trasformazione si trova All'interno di CSG { }
  {
    if (Prim->Clip!=NULL)
      Add_trasf_to_Prim(Prim->Clip,Tmp);

    Scan=Prim->Def.Def_CSG->Primitive;
    while(Scan!=NULL) //Cicla su tutte le primitive della CSG
    {
      Add_trasf_to_Prim(Scan,Tmp);//ricorsione:potrebbe essere CSG { CSG{} }
      Scan=Scan->Prossima_prim;     //passa alla prossima prim
    }
  }
  else  //La trasformazione si trova All'interno di Oggetto { }
  {
    if (Prim->Clip!=NULL)
      Add_trasf_to_Prim(Prim->Clip,Tmp);

    if (Prim->Prim_trasf==NULL)
      Trasf_init(Prim->Prim_trasf);
    Componi_trasf(*(Prim->Prim_trasf),*(Prim->Prim_trasf),Tmp);

    if (Prim->Texture!=NULL)
      Add_trasf_to_Tile(Prim->Texture,Tmp);
  }
}

// FINE TRASFORMAZIONI



//INIZIO WARPS

void Parse_warps(Puntwarp &Actw)
{
Vettore Vet;
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Trasformazione Tmp;
int asse_trov,i;

  Graffa_aperta=FALSE;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);
  else
    Graffa_aperta=TRUE;

  Blocco=Get_token();
  switch(Blocco)
  {
    case GRAFFA_APERTA_TOKEN :
      Messaggio(ERR,"Parentesi { gia' presente");
    break;

    case SCALA_TOKEN :
      Parse_vector(Vet);
      Componi_scala(Tmp,Vet);
      Actw->tipo=CLASSIC_TRASF;
      Copia_trasf(*(Actw->Ctrasf),Tmp);
    break;

    case TRASLAZIONE_TOKEN :
      Parse_vector(Vet);
      Componi_traslazione(Tmp,Vet);
      Actw->tipo=CLASSIC_TRASF;
      Copia_trasf(*(Actw->Ctrasf),Tmp);
    break;

    case ROTAZIONE_TOKEN :
      Parse_vector(Vet);
      Componi_rotazione(Tmp,Vet);
      Actw->tipo=CLASSIC_TRASF;
      Copia_trasf(*(Actw->Ctrasf),Tmp);
    break;

    case MATRIX_TOKEN :
      Parse_matrix(Tmp);
      Componi_matrix(Tmp);
      Actw->tipo=CLASSIC_TRASF;
      Copia_trasf(*(Actw->Ctrasf),Tmp);
    break;

    case TRASFORMAZIONE_TOKEN :
        Blocco=Get_token();
        if (Blocco==CHECK_DEFINE_TOKEN)
        {
          if ( (i=Check_define(Key_stringa)) == -1 )
            Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
          else
          {
            switch(Tavola_define[i].Tipo)
            {
              case DTRANSFORM :
                Actw->tipo=CLASSIC_TRASF;
                Copia_trasf(*(Actw->Ctrasf),*((Punttrasf)(Tavola_define[i].Data)));
              break;
              default :
                Messaggio(ERR,"Non posso convertire %s in una trasformazione",Key_stringa);
              break;
            }
          }
        }
        else
          Messaggio(ERR,"Attendevo un identificatore di trasformazione ho trovato invece %s",Key_stringa);
    break;

    case TURBOLENZA_TOKEN :
      Warp_init(Actw,TURBULENCE);
      Parse_vector(Actw->Turb);
    break;
    case REPEAT_TOKEN :
      Warp_init(Actw,REPEAT);
      Parse_vector(Vet);
      asse_trov=FALSE;
      for (i=X;i<=Z;i++)
      {
        if (Vet[i]==0.0)
          continue;
        if (!asse_trov)
        {
          asse_trov=TRUE;
          Actw->Asse=i;
        }
        else
          Messaggio(ERR,"Asse con piu' di una componente diversa da 0 : ",Key_stringa);
      }
      if (!asse_trov)
        Messaggio(ERR,"L'asse deve avere una componente diversa da 0 : ",Key_stringa);
      Actw->Larg=Vet[Actw->Asse];
    break;

    default :
      Messaggio(ERR,"%s non e' un tipo di warp conosciuto",Key_stringa);
    break;

  }


  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case GRAFFA_APERTA_TOKEN :
        if (Graffa_aperta)
          Messaggio(ERR,"Parentesi { gia' presente");
        else Graffa_aperta=TRUE;
      break;

      case OTTAVE_TOKEN :
        Actw->Octaves=(int)(Parse_float());
      break;
      case OMEGA_TOKEN  :
        Actw->Omega=Parse_float();
      break;
      case LAMBDA_TOKEN :
        Actw->Lambda=Parse_float();
      break;

      case OFFSET_TOKEN  :
        Parse_vector(Actw->Offset);
      break;
      case FLIP_TOKEN :
        Parse_vector(Actw->Flip);
        for (i=X;i<=Z;i++)
        {
          Actw->Flip[i]=((Actw->Flip[i]>0.0)?1.0:-1.0);
        }
      break;

      case GRAFFA_CHIUSA_TOKEN :
        Exit_flag=TRUE;
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }
}

//FINE WARPS


// INIZIO PATTERN


void Alloc_image(Image * &Map)
{
  Map = (Image *) imalloc(sizeof(Image),"Memoria non sufficiente per allocare l'imagemap\n");
}

void Parse_imagemap(Puntpattern &Patt)
{
Tipotoken Blocco;
char Appo[1024];
boolean Graffa_aperta,Exit_flag;
int num,ind;
DBL val;

  Alloc_image(Patt->Imagemap);
  Patt->Imagemap->Once=FALSE;
  Patt->Imagemap->Data=NULL;
  Patt->Imagemap->Proiezione=1;
  Patt->Imagemap->Global_filter=0.0;
  Patt->Imagemap->Global_trasmit=0.0;
  Patt->Imagemap->Smooth=0;
  Patt->patt.Patt3d=IMAGE_MAP;
  Graffa_aperta=FALSE;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);
  else
    Graffa_aperta=TRUE;

  Blocco=Get_token();
  switch(Blocco)
  {
    case GRAFFA_APERTA_TOKEN :
      Messaggio(ERR,"Parentesi { gia' presente");
    case TGA_TOKEN :
      strcpy(Appo,Parse_string());
      if (Cerca_path(Appo)==TRUE)
        strcpy(Patt->Imagemap->Nome,Appo);
      else
        Messaggio(ERR,"Non trovo il file %s.",Appo);
      Patt->Imagemap->Tipo=TGA;
      Load_image(*(Patt->Imagemap));
    break;

    case BMP_TOKEN :
      strcpy(Appo,Parse_string());
      if (Cerca_path(Appo)==TRUE)
        strcpy(Patt->Imagemap->Nome,Appo);
      else
        Messaggio(ERR,"Non trovo il file %s.",Appo);
      Patt->Imagemap->Tipo=BMP;
      Load_image(*(Patt->Imagemap));
    break;
  }

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case GRAFFA_APERTA_TOKEN :
        if (Graffa_aperta)
          Messaggio(ERR,"Parentesi { gia' presente");
        else Graffa_aperta=TRUE;
      break;

      case FILTER_TOKEN :
        ind=ftell(Fileparse);
        Blocco=Get_token();
        if (Blocco==ALL_TOKEN)
        {
          val=Parse_float();
          if (Patt->Imagemap->Pal_tipo==PALETTED)
          {
            for (num=0; num<Patt->Imagemap->Num_col; num++)
              Patt->Imagemap->Palette[num][3]=(byte)(val*255);
          }
          else
            Patt->Imagemap->Global_filter=val;
        }
        else
        {
          fseek(Fileparse, ind , SEEK_SET);
          num=(int)Parse_float();
          val=Parse_float();
          if (Patt->Imagemap->Pal_tipo==PALETTED)
            Patt->Imagemap->Palette[num][3]=(byte)(val*255);
        }
      break;

      case TRASMIT_TOKEN :
        ind=ftell(Fileparse);
        Blocco=Get_token();
        if (Blocco==ALL_TOKEN)
        {
          val=Parse_float();
          if (Patt->Imagemap->Pal_tipo==PALETTED)
          {
            for (num=0; num<Patt->Imagemap->Num_col; num++)
              Patt->Imagemap->Palette[num][4]=(byte)(val*255);
          }
          else
            Patt->Imagemap->Global_trasmit=val;
        }
        else
        {
          fseek(Fileparse, ind , SEEK_SET);
          num=(int)Parse_float();
          val=Parse_float();
          if (Patt->Imagemap->Pal_tipo==PALETTED)
            Patt->Imagemap->Palette[num][4]=(byte)(val*255);
        }
      break;

      case ONCE_TOKEN : Patt->Imagemap->Once=TRUE; break;
      case PROIEZIONE_TOKEN :
        Patt->Imagemap->Proiezione=(int)Parse_float();
      break;
      case INTERPOLAZIONE_TOKEN : Patt->Imagemap->Smooth=1; break;
      case GRAFFA_CHIUSA_TOKEN : Exit_flag=TRUE; break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }
}



void Alloc_pattern(Puntpattern &Patt)
{
  Patt = (Puntpattern) imalloc(sizeof(Tipopattern),"Memoria non sufficiente per allocare il Pattern\n");
}


void Init_pattern(Puntpattern &Patt)
{
  Patt->Color[R]=1;
  Patt->Color[G]=0;
  Patt->Color[B]=0;
  Patt->Color[F]=0;
  Patt->Color[T]=0;

  Patt->Warps=NULL;
  Patt->Colore1[R]=1;  Patt->Colore2[R]=0;  Patt->Colore3[R]=0;
  Patt->Colore1[G]=0;  Patt->Colore2[G]=1;  Patt->Colore3[G]=0;
  Patt->Colore1[B]=0;  Patt->Colore2[B]=0;  Patt->Colore3[B]=1;
  Patt->Colore1[F]=0;  Patt->Colore2[F]=0;  Patt->Colore3[F]=0;
  Patt->Colore1[T]=0;  Patt->Colore2[T]=0;  Patt->Colore3[T]=0;
  Patt->Imagemap=NULL;

  Patt->patt.Patt3d=NOPATT;
  Patt->patt.Turb=0.0;
  Patt->patt.Octaves=6;
  Patt->patt.Omega=0.5;
  Patt->patt.Lambda=2.0;
  Patt->patt.Freq=1;
  Patt->patt.Phase=0;
  Patt->patt.Wave_type=RAMP;


  Patt->Colormap=NULL;
  Patt->Next_pattern=NULL;
}


void Copy_pattern(Puntpattern &dest,Puntpattern src);

void Copy_pattern_map(Puntpattern &dest,Puntpattern src,int n)
{
int i;

  dest->Colormap = (Puntmap) malloc(n*sizeof(Tipomap));
  if (dest->Colormap==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la patternmap");

  for (i=0;i<n;i++)
  {
    dest->Colormap[i].ind=src->Colormap[i].ind;
    Copy_pattern(dest->Colormap[i].vals.patt,src->Colormap[i].vals.patt);
  }
}

void Copy_pattern(Puntpattern &dest,Puntpattern src)
{

  Alloc_pattern(dest);
  Init_pattern(dest);
  *dest=*src;

  dest->Warps=NULL;
  if (src->Warps!=NULL)
    Copy_all_warp(dest->Warps,src->Warps);

  if (src->patt.Patt3d&PATT_MAPPED)
  {
    dest->Colormap=NULL;
    Copy_pattern_map(dest,src,src->numcmap);
  }

  dest->Next_pattern=NULL;
  if (src->Next_pattern!=NULL)
    Copy_pattern(dest->Next_pattern,src->Next_pattern);
}


int Parse_colormap(Puntmap &Cmap)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag,Quadra_aperta;
DBL ind;
mapval val;
Puntmap Map;
int i,indx;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Blocco=Get_token();
  if (Blocco==CHECK_DEFINE_TOKEN)
  {
    if ( (i=Check_define(Key_stringa)) == -1 )
      Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
    else
    {
      switch(Tavola_define[i].Tipo)
      {
        case DCOLOR_MAP :
          Map=(Puntmap)(Tavola_define[i].Data);
          indx=Tavola_define[i].user;
          Cmap = (Puntmap) imalloc(indx*sizeof(Tipomap),"Memoria non sufficiente per allocare la colormap\n");
          for (i=0; i<indx ; i++)
            Insert_map(Cmap[i],Map[i].ind,Map[i].vals,COLOR_MAP);
          Blocco=Get_token();
          switch(Blocco)
          {
            case GRAFFA_CHIUSA_TOKEN :
              return (indx);
            break;

            case FINE_FILE_TOKEN :
              Messaggio(ERR,"Fine file prematura");
            break;

            default :
              Messaggio(ERR,"Aspettavo una } ho trovato invece %s",Key_stringa);
            break;
          }
        break;

        default :
          Messaggio(ERR,"Non posso convertire %s in una colormap",Key_stringa);
        break;
      }
    }
  }
  else
    Unget_token();


  indx=0;
  Map = (Puntmap) malloc(256*sizeof(Tipomap));
  if (Map==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la colormap");

  Quadra_aperta=FALSE;
  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case QUADRA_APERTA_TOKEN :
        if (Quadra_aperta)
          Messaggio(ERR,"Parentesi [ gia' presente");
        else
        {
          if (indx>255)
            Messaggio(ERR,"Troppi valori nella colormap");
          ind=Parse_float();
          Parse_colore(val.col);
          Insert_map(Map[indx],ind,val,COLOR_MAP);
          indx++;
          Quadra_aperta=TRUE;
        }
      break;

      case QUADRA_CHIUSA_TOKEN :
        if (Quadra_aperta)
          Quadra_aperta=FALSE;
        else
          Messaggio(ERR,"Ho trovato una parentesi ] ma non avevo trovato un [");
      break;

      case GRAFFA_CHIUSA_TOKEN :
        if (Quadra_aperta)
          Messaggio(ERR,"Aspettavo una ] ho trovato invece una }");
        Exit_flag=TRUE;
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }
  Cmap = (Puntmap) imalloc(indx*sizeof(Tipomap),"Memoria non sufficiente per allocare la colormap\n");

  for (i=0; i<indx ; i++)
    Insert_map(Cmap[i],Map[i].ind,Map[i].vals,COLOR_MAP);

  free(Map);
  return indx;
}


int Parse_pattern_map(Puntmap &Cmap)
{
Tipotoken Blocco,Blocco2;
boolean Exit_flag,Exit_flag2;
DBL ind;
mapval val;
Puntmap Map;
int i,indx;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Blocco=Get_token();
  if (Blocco==CHECK_DEFINE_TOKEN)
  {
    if ( (i=Check_define(Key_stringa)) == -1 )
      Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
    else
    {
      switch(Tavola_define[i].Tipo)
      {
        case DPATTERN_MAP :
          Map=(Puntmap)(Tavola_define[i].Data);
          indx=Tavola_define[i].user;
          Cmap = (Puntmap) imalloc(indx*sizeof(Tipomap),"Memoria non sufficiente per allocare la colormap\n");

          for (i=0; i<indx ; i++)
            Insert_map(Cmap[i],Map[i].ind,Map[i].vals,PATTERN_MAP);

          Blocco=Get_token();
          switch(Blocco)
          {
            case GRAFFA_CHIUSA_TOKEN :
              return (indx);
            break;

            case FINE_FILE_TOKEN :
              Messaggio(ERR,"Fine file prematura");
            break;

            default :
              Messaggio(ERR,"Aspettavo una } ho trovato invece %s",Key_stringa);
            break;
          }
        break;

        default :
          Messaggio(ERR,"Non posso convertire %s in una pattern_map",Key_stringa);
        break;
      }
    }
  }
  else
    Unget_token();


  indx=0;
  Map = (Puntmap) malloc(256*sizeof(Tipomap));
  if (Map==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la Pattern_map");

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case QUADRA_APERTA_TOKEN :
        if (indx>255)
          Messaggio(ERR,"Troppi valori nella pattern_map");
        ind=Parse_float();
        val.patt=NULL;

        Exit_flag2=FALSE;
        while (!Exit_flag2)
        {
          Blocco2=Get_token();
          switch(Blocco2)
          {
            case PATTERN_TOKEN :
              Parse_pattern(val.patt);
            break;

            case QUADRA_CHIUSA_TOKEN :
              Exit_flag2=TRUE;
            break;

            case GRAFFA_CHIUSA_TOKEN :
              Unget_token();
              Exit_flag2=TRUE;
            break;

            case FINE_FILE_TOKEN :
              Messaggio(ERR,"Fine file prematura");
            break;

            default :
              Messaggio(ERR,"Attendevo una ] ho trovato invece %s",Key_stringa);
            break;
          }
        }
        Insert_map(Map[indx],ind,val,PATTERN_MAP);
        indx++;
      break;

      case GRAFFA_CHIUSA_TOKEN :
          Exit_flag=TRUE;
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Messaggio(ERR,"Attencevo una } ho trovato invece %s",Key_stringa);
      break;
    }
  }

  Cmap = (Puntmap) imalloc(indx*sizeof(Tipomap),"Memoria non sufficiente per allocare la pattern_map\n");

  for (i=0; i<indx ; i++)
    Insert_map(Cmap[i],Map[i].ind,Map[i].vals,PATTERN_MAP);

  free(Map);
  return indx;
}


void Parse_pattern(Puntpattern &OPatt)
{
Tipotoken Blocco,tipo;
boolean Exit_flag,Cm_trov,Pm_trov;
Trasformazione Tmp;
Vettore Vet;
Puntpattern Patt;
int i;
Puntwarp Actw;

  PARSE

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Actw = (Puntwarp) malloc(sizeof(Warp));
  if (Actw==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare il warp\n");

  Actw->Ctrasf = (Punttrasf) malloc(sizeof(Trasformazione));
  if (Actw->Ctrasf==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la trasformazione\n");

  Patt=NULL;

  Blocco=Get_token();
  if (Blocco==CHECK_DEFINE_TOKEN)
  {
    if ( (i=Check_define(Key_stringa)) == -1 )
      Messaggio(ERR,"Attendevo un pattern_identifier e invece ho trovato %s",Key_stringa);
    else
    {
      switch(Tavola_define[i].Tipo)
      {
        case DPATTERN :
          Copy_pattern(Patt,(Puntpattern)(Tavola_define[i].Data));
        break;

        default :
          Messaggio(ERR,"Non posso convertire %s in un pattern",Key_stringa);
        break;
      }
    }
  }
  else
  {
    Unget_token();
    if (Default_text->Pattern!=NULL)
      Copy_pattern(Patt,Default_text->Pattern);
    else
    {
      Alloc_pattern(Patt);
      Init_pattern(Patt);
    }
    Blocco=Get_token();
    tipo=Blocco;
    switch(Blocco)
    {
      case COLORE_TOKEN :
        Parse_colore(Patt->Color);
      break;

      case IMAGE_MAP_TOKEN :
        Parse_imagemap(Patt) ;
      break;

      case CHECKER_TOKEN :
        Patt->patt.Patt3d=BI_PATT;
        Patt->Patt_fun=Checker_patt;
      break;
      case CERCHI_TOKEN :
        Patt->patt.Patt3d=BI_PATT;
        Patt->Patt_fun=Circles_patt;
      break;
      case MATTONI_TOKEN :
        Patt->patt.vals.Mortar=0.1;
        Patt->patt.Patt3d=BI_PATT;
        Patt->Patt_fun=Brick_patt;
        Patt->patt.vals.Mortar=Parse_float();
      break;
      case MATTONI2_TOKEN :
        Patt->patt.vals.Mortar=0.1;
        Patt->patt.Patt3d=BI_PATT;
        Patt->Patt_fun=Brick2_patt;
        Patt->patt.vals.Mortar=Parse_float();
      break;
      case HEXAGON_TOKEN :
        Patt->patt.Patt3d=BI_PATT;
        Patt->Patt_fun=Hexagon_patt;
      break;


      case LEGNO_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->patt.Wave_type=TRIANGLE;
        Patt->Patt_fun=Wood_patt;
      break;
      case MARMO_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->patt.Wave_type=TRIANGLE;
        Patt->Patt_fun=Marble_patt;
      break;
      case LEOPARDO_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Leopard_patt;
      break;
      case GRANITO_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Granito_patt;
      break;

      case BUMPS_TOKEN:
      case BOZO_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Bozo_patt;
      break;
      case AGATA_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Agate_patt;
      break;
      case GRADIENTE_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Gradient_patt;
        Parse_vector(Patt->patt.vals.Gradient_vet);
      break;
      case SPOTTED_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Spotted_patt;
      break;
      case RADIALE_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Radial_patt;
      break;
      case SFERICO_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Onion_patt;
      break;
      case PITTURA_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Painted_patt;
      break;
      case MANDELBROT_TOKEN :
        Patt->patt.vals.Iterazioni=50;
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Mandel_patt;
        Patt->patt.vals.Iterazioni=(int)(Parse_float());
      break;

      case RIPPLES_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Ripples_patt;
        Patt->patt.vals.Numero_onde=1;
      break;
      case WAVES_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Waves_patt;
        Patt->patt.vals.Numero_onde=1;
      break;
      case DENTS_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Dents_patt;
      break;
      case WRINKLES_TOKEN :
        Patt->patt.Patt3d=COLOR_MAPPED;
        Patt->Patt_fun=Wrinkles_patt;
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      case GRAFFA_CHIUSA_TOKEN :
        Unget_token();
      break;

      default:
        Messaggio(ERR,"Devi definire un pattern, ho trovato invece %s",Key_stringa);
      break;
    }
  }

  Cm_trov=FALSE;
  Pm_trov=FALSE;
  Blocco=Get_token();
  if (Blocco==PATTERN_MAP_TOKEN)
  {
    Pm_trov=TRUE;
    if ( (tipo==COLORE_TOKEN) || (tipo==IMAGE_MAP_TOKEN) )
      Messaggio(ERR,"Non e' possibile definire una pattern_map con questo tipo di pattern");

    Patt->patt.Patt3d+=PATT_MAPPED;
    Patt->numcmap=Parse_pattern_map(Patt->Colormap);
  }
  else
  {
    Unget_token();
    switch(tipo)
    {
      case CHECKER_TOKEN :
      case CERCHI_TOKEN :
      case MATTONI_TOKEN :
      case MATTONI2_TOKEN :
        Parse_colore(Patt->Colore1);
        Parse_colore(Patt->Colore2);
      break;

      case HEXAGON_TOKEN :
        Parse_colore(Patt->Colore1);
        Parse_colore(Patt->Colore2);
        Parse_colore(Patt->Colore3);
      break;

      case LEGNO_TOKEN :
        Patt->numcmap=2;
        Patt->Colormap=Woodmap;
      break;

      case MARMO_TOKEN :
        Patt->numcmap=3;
        Patt->Colormap=Marblemap;
      break;

      case LEOPARDO_TOKEN :
      case GRANITO_TOKEN :
      case GRADIENTE_TOKEN :
      case SPOTTED_TOKEN :
      case SFERICO_TOKEN :
      case RIPPLES_TOKEN :
      case WAVES_TOKEN :
      case DENTS_TOKEN :
      case WRINKLES_TOKEN :
        Patt->numcmap=2;
        Patt->Colormap=Graymap;
      break;

      case BUMPS_TOKEN:
      case BOZO_TOKEN :
        Patt->numcmap=6;
        Patt->Colormap=Bozomap;
      break;

      case AGATA_TOKEN :
        Patt->numcmap=6;
        Patt->Colormap=Agatamap;
      break;

      case RADIALE_TOKEN :
      case PITTURA_TOKEN :
        Patt->numcmap=4;
        Patt->Colormap=Radialmap;
      break;

      case MANDELBROT_TOKEN :
        Patt->numcmap=5;
        Patt->Colormap=Mandelmap;
      break;
    }
  }


  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case COLORMAP_TOKEN  :
        if (Pm_trov)
          Messaggio(ERR,"Non e' possibile definire una colormap, avevo gia trovato una patternmap");
        if (Cm_trov)
          Messaggio(ERR,"Avevo gia trovato una colormap");
        Cm_trov=TRUE;
        Patt->numcmap=Parse_colormap(Patt->Colormap);
      break;

      case RAMP_WAVE_TOKEN :
        Patt->patt.Wave_type=RAMP;
      break;
      case TRIANGLE_WAVE_TOKEN :
        Patt->patt.Wave_type=TRIANGLE;
      break;
      case SINE_WAVE_TOKEN :
        Patt->patt.Wave_type=SINE;
      break;
      case SCALLOP_WAVE_TOKEN :
        Patt->patt.Wave_type=SCALLOP;
      break;
      case TURBOLENZA_TOKEN :
        Patt->patt.Turb=Parse_float();
      break;
      case OTTAVE_TOKEN :
        Patt->patt.Octaves=(int)(Parse_float());
      break;
      case FREQUENZA_TOKEN :
        Patt->patt.Freq=Parse_float();
      break;
      case FASE_TOKEN :
        Patt->patt.Phase=Parse_float();
      break;
      case OMEGA_TOKEN  :
        Patt->patt.Omega=Parse_float();
      break;
      case LAMBDA_TOKEN :
        Patt->patt.Lambda=Parse_float();
      break;
      case SORGENTI_TOKEN :
        Patt->patt.vals.Numero_onde=(int)(Parse_float());
        if (Patt->patt.vals.Numero_onde>MAX_NUMBER_OF_WAVES)
          Patt->patt.vals.Numero_onde=MAX_NUMBER_OF_WAVES;
      break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        Actw->tipo=CLASSIC_TRASF;
        Copia_trasf(*(Actw->Ctrasf),Tmp);
        Componi_warp(Patt->Warps,Actw);
        if (Patt->patt.Patt3d&PATT_MAPPED)
          for (i=0;i<Patt->numcmap;i++)
            Add_trasf_to_Pattern(Patt->Colormap[i].vals.patt,Tmp);
      break;
      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        Actw->tipo=CLASSIC_TRASF;
        Copia_trasf(*(Actw->Ctrasf),Tmp);
        Componi_warp(Patt->Warps,Actw);
        if (Patt->patt.Patt3d&PATT_MAPPED)
          for (i=0;i<Patt->numcmap;i++)
            Add_trasf_to_Pattern(Patt->Colormap[i].vals.patt,Tmp);
      break;
      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        Actw->tipo=CLASSIC_TRASF;
        Copia_trasf(*(Actw->Ctrasf),Tmp);
        Componi_warp(Patt->Warps,Actw);
        if (Patt->patt.Patt3d&PATT_MAPPED)
          for (i=0;i<Patt->numcmap;i++)
            Add_trasf_to_Pattern(Patt->Colormap[i].vals.patt,Tmp);
      break;
      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        Actw->tipo=CLASSIC_TRASF;
        Copia_trasf(*(Actw->Ctrasf),Tmp);
        Componi_warp(Patt->Warps,Actw);
        if (Patt->patt.Patt3d&PATT_MAPPED)
          for (i=0;i<Patt->numcmap;i++)
            Add_trasf_to_Pattern(Patt->Colormap[i].vals.patt,Tmp);
      break;

      case TRASFORMAZIONE_TOKEN :
        Blocco=Get_token();
        if (Blocco==CHECK_DEFINE_TOKEN)
        {
          if ( (i=Check_define(Key_stringa)) == -1 )
            Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
          else
          {
            switch(Tavola_define[i].Tipo)
            {
              case DTRANSFORM :
                Actw->tipo=CLASSIC_TRASF;
                Copia_trasf(*(Actw->Ctrasf),*((Punttrasf)(Tavola_define[i].Data)));
                Componi_warp(Patt->Warps,Actw);
                if (Patt->patt.Patt3d&PATT_MAPPED)
                for (i=0;i<Patt->numcmap;i++)
                  Add_trasf_to_Pattern(Patt->Colormap[i].vals.patt,*((Punttrasf)(Tavola_define[i].Data)));
              break;
              default :
                Messaggio(ERR,"Non posso convertire %s in una trasformazione",Key_stringa);
              break;
            }
          }
        }
        else
          Messaggio(ERR,"Attendevo un identificatore di trasformazione ho trovato invece %s",Key_stringa);
      break;

      case WARPS_TOKEN :
        Parse_warps(Actw);
        Componi_warp(Patt->Warps,Actw);
        if (Patt->patt.Patt3d&PATT_MAPPED)
          for (i=0;i<Patt->numcmap;i++)
            Add_warp_to_Pattern(Patt->Colormap[i].vals.patt,Actw);
      break;

      case GRAFFA_CHIUSA_TOKEN : Exit_flag=TRUE; break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Messaggio(ERR,"Attendevo una } ho trovato invece una %s",Key_stringa);
      break;
    }
  }

  //linka il pattern
  Patt->Next_pattern=OPatt;
  OPatt=Patt;
  free(Actw->Ctrasf);
  free(Actw);

  PARSE
}


// FINE PATTERN



// INIZIO BUMP


void Parse_bumpmap(Puntbump &Bump,DBL am)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
char Appo[1024];

  Alloc_image(Bump->Bumpmap);
  Bump->Bump3d=BUMP_MAP;
  Bump->Bumpmap->Once=FALSE;
  Bump->Bumpmap->Data=NULL;
  Bump->Bumpmap->Proiezione=PLANARE;
  Bump->Bumpmap->Smooth=0;
  Bump->Bumpmap->Amount=am;
  Graffa_aperta=FALSE;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);
  else
    Graffa_aperta=TRUE;

  Blocco=Get_token();
  switch(Blocco)
  {
    case GRAFFA_APERTA_TOKEN :
      Messaggio(ERR,"Parentesi { gia' presente");

    case TGA_TOKEN :
      strcpy(Appo,Parse_string());
      if (Cerca_path(Appo)==TRUE)
        strcpy(Bump->Bumpmap->Nome,Appo);
      else
        Messaggio(ERR,"Non trovo il file %s.",Appo);
      Bump->Bumpmap->Tipo=TGA;
      Load_image(*(Bump->Bumpmap));
    break;

    case BMP_TOKEN :
      strcpy(Appo,Parse_string());
      if (Cerca_path(Appo)==TRUE)
        strcpy(Bump->Bumpmap->Nome,Appo);
      else
        Messaggio(ERR,"Non trovo il file %s.",Appo);
      Bump->Bumpmap->Tipo=BMP;
      Load_image(*(Bump->Bumpmap));
    break;
  }

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case GRAFFA_APERTA_TOKEN :
        if (Graffa_aperta)
          Messaggio(ERR,"Parentesi { gia' presente");
        else Graffa_aperta=TRUE;
      break;

      case ONCE_TOKEN : Bump->Bumpmap->Once=TRUE; break;
      case PROIEZIONE_TOKEN :
        Bump->Bumpmap->Proiezione=(int)Parse_float();
      break;
      case INTERPOLAZIONE_TOKEN : Bump->Bumpmap->Smooth=1; break;

      case GRAFFA_CHIUSA_TOKEN : Exit_flag=TRUE; break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;
      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }
}


void Alloc_normal(Puntbump &Bump)
{
  Bump = (Tipobump *) imalloc(sizeof(Tipobump),"Memoria non sufficiente per allocare la normale\n");
}


void Init_normal(Puntbump &Bump)
{
  Bump->Bump3d=NOBUMP;
  Bump->Warps=NULL;
  Bump->Bump_amount=1.0;
  Bump->Bumpmap=NULL;

  Bump->patt.Patt3d=NOPATT;
  Bump->patt.Turb=0.0;
  Bump->patt.Octaves=6;
  Bump->patt.Omega=0.5;
  Bump->patt.Lambda=2.0;
  Bump->patt.Freq=1;
  Bump->patt.Phase=0;
  Bump->patt.Wave_type=RAMP;

  Bump->Slopemap=NULL;
  Bump->Next_bump=NULL;
}


void Copy_normal(Puntbump &dest,Puntbump src);

void Copy_normal_map(Puntbump &dest,Puntbump src,int n)
{
int i;

  dest->Slopemap = (Puntmap) malloc(n*sizeof(Tipomap));
  if (dest->Slopemap==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la normalmap");

  for (i=0;i<n;i++)
  {
    dest->Slopemap[i].ind=src->Slopemap[i].ind;
    Copy_normal(dest->Slopemap[i].vals.bump,src->Slopemap[i].vals.bump);
  }
}

void Copy_normal(Puntbump &dest,Puntbump src)
{
  Alloc_normal(dest);
  Init_normal(dest);
  *dest=*src;

  dest->Warps=NULL;

  if (src->Warps!=NULL)
    Copy_all_warp(dest->Warps,src->Warps);

  if (src->Bump3d&NORMAL_MAPPED)
  {
    dest->Slopemap=NULL;
    Copy_normal_map(dest,src,src->numsmap);
  }

  dest->Next_bump=NULL;
  if (src->Next_bump!=NULL)
    Copy_normal(dest->Next_bump,src->Next_bump);
}


int Parse_slopemap(Puntmap &Cmap)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag,Quadra_aperta;
DBL ind;
mapval val;
Puntmap Map;
int i,indx;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Blocco=Get_token();
  if (Blocco==CHECK_DEFINE_TOKEN)
  {
    if ( (i=Check_define(Key_stringa)) == -1 )
      Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
    else
    {
      switch(Tavola_define[i].Tipo)
      {
        case DSLOPE_MAP :
          Map=(Puntmap)(Tavola_define[i].Data);
          indx=Tavola_define[i].user;
          Cmap = (Puntmap) imalloc(indx*sizeof(Tipomap),"Memoria non sufficiente per allocare la slope_map\n");
          for (i=0; i<indx ; i++)
            Insert_map(Cmap[i],Map[i].ind,Map[i].vals,SLOPE_MAP);
          Blocco=Get_token();
          switch(Blocco)
          {
            case GRAFFA_CHIUSA_TOKEN :
              return (indx);
            break;

            case FINE_FILE_TOKEN :
              Messaggio(ERR,"Fine file prematura");
            break;

            default :
              Messaggio(ERR,"Aspettavo una } ho trovato invece %s",Key_stringa);
            break;
          }
        break;

        default :
          Messaggio(ERR,"Non posso convertire %s in una colormap",Key_stringa);
        break;
      }
    }
  }
  else
    Unget_token();

  indx=0;
  Map = (Puntmap) malloc(256*sizeof(Tipomap));
  if (Map==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la slopemap");

  Quadra_aperta=FALSE;
  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case QUADRA_APERTA_TOKEN :
        if (Quadra_aperta)
          Messaggio(ERR,"Parentesi [ gia' presente");
        else
        {
          if (indx>255)
            Messaggio(ERR,"Troppi valori nella slope_map");
          ind=Parse_float();
          Parse_vector2d(val.slope);
          Insert_map(Map[indx],ind,val,SLOPE_MAP);
          indx++;
          Quadra_aperta=TRUE;
        }
      break;

      case QUADRA_CHIUSA_TOKEN :
        if (Quadra_aperta)
          Quadra_aperta=FALSE;
        else
          Messaggio(ERR,"Ho trovato una parentesi ] ma non avevo trovato un [");
      break;

      case GRAFFA_CHIUSA_TOKEN :
        if (Quadra_aperta)
          Messaggio(ERR,"Aspettavo una ] ho trovato invece una }");
        Exit_flag=TRUE;
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }

  Cmap = (Puntmap) imalloc(indx*sizeof(Tipomap),"Memoria non sufficiente per allocare la slopemap\n");

  for (i=0; i<indx ; i++)
    Insert_map(Cmap[i],Map[i].ind,Map[i].vals,SLOPE_MAP);

  free(Map);
  return indx;
}



int Parse_normal_map(Puntmap &Cmap)
{
Tipotoken Blocco,Blocco2;
boolean Exit_flag,Exit_flag2;
DBL ind;
mapval val;
Puntmap Map;
int i,indx;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Blocco=Get_token();
  if (Blocco==CHECK_DEFINE_TOKEN)
  {
    if ( (i=Check_define(Key_stringa)) == -1 )
      Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
    else
    {
      switch(Tavola_define[i].Tipo)
      {
        case DNORMAL_MAP :
          Map=(Puntmap)(Tavola_define[i].Data);
          indx=Tavola_define[i].user;
          Cmap = (Puntmap) imalloc(indx*sizeof(Tipomap),"Memoria non sufficiente per allocare la normal_map\n");

          for (i=0; i<indx ; i++)
            Insert_map(Cmap[i],Map[i].ind,Map[i].vals,NORMAL_MAP);

          Blocco=Get_token();
          switch(Blocco)
          {
            case GRAFFA_CHIUSA_TOKEN :
              return (indx);
            break;

            case FINE_FILE_TOKEN :
              Messaggio(ERR,"Fine file prematura");
            break;

            default :
              Messaggio(ERR,"Aspettavo una } ho trovato invece %s",Key_stringa);
            break;
          }
        break;

        default :
          Messaggio(ERR,"Non posso convertire %s in una normal_map",Key_stringa);
        break;
      }
    }
  }
  else
    Unget_token();


  indx=0;
  Map = (Puntmap) malloc(256*sizeof(Tipomap));
  if (Map==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la normal_map");

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case QUADRA_APERTA_TOKEN :
        if (indx>255)
          Messaggio(ERR,"Troppi valori nella normal_map");
        ind=Parse_float();
        val.patt=NULL;

        Exit_flag2=FALSE;
        while (!Exit_flag2)
        {
          Blocco2=Get_token();
          switch(Blocco2)
          {
            case NORMALE_TOKEN :
              Parse_normal(val.bump);
            break;

            case QUADRA_CHIUSA_TOKEN :
              Exit_flag2=TRUE;
            break;

            case GRAFFA_CHIUSA_TOKEN :
              Unget_token();
              Exit_flag2=TRUE;
            break;

            case FINE_FILE_TOKEN :
              Messaggio(ERR,"Fine file prematura");
            break;

            default :
              Messaggio(ERR,"Attendevo una ] ho trovato invece %s",Key_stringa);
            break;
          }
        }
        Insert_map(Map[indx],ind,val,NORMAL_MAP);
        indx++;
      break;

      case GRAFFA_CHIUSA_TOKEN :
          Exit_flag=TRUE;
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Messaggio(ERR,"Attencevo una } ho trovato invece %s",Key_stringa);
      break;
    }
  }

  Cmap = (Puntmap) imalloc(indx*sizeof(Tipomap),"Memoria non sufficiente per allocare la normal_map\n");

  for (i=0; i<indx ; i++)
    Insert_map(Cmap[i],Map[i].ind,Map[i].vals,PATTERN_MAP);

  free(Map);
  return indx;
}



void Parse_normal(Puntbump &OBump)
{
Tipotoken Blocco,tipo;
boolean Exit_flag,Sm_trov,Nm_trov;
Trasformazione Tmp;
Vettore Vet;
int i;
Puntbump Bump;
Puntwarp Actw;

  PARSE

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Actw = (Puntwarp) malloc(sizeof(Warp));
  if (Actw==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare il warp\n");

  Actw->Ctrasf = (Punttrasf) malloc(sizeof(Trasformazione));
  if (Actw->Ctrasf==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare la trasformazione\n");


  Bump=NULL;

  Blocco=Get_token();
  if (Blocco==CHECK_DEFINE_TOKEN)
  {
    if ( (i=Check_define(Key_stringa)) == -1 )
      Messaggio(ERR,"Attendevo un pattern_identifier e invece ho trovato %s",Key_stringa);
    else
    {
      switch(Tavola_define[i].Tipo)
      {
        case DBUMP :
          Copy_normal(Bump,(Puntbump)(Tavola_define[i].Data));
        break;

        default :
          Messaggio(ERR,"Non posso convertire %s in una normale",Key_stringa);
        break;
      }
    }
  }
  else
  {
    Unget_token();
    if (Default_text->Bump!=NULL)
      Copy_normal(Bump,Default_text->Bump);
    else
    {
      Alloc_normal(Bump);
      Init_normal(Bump);
    }
  }

  Blocco=Get_token();
  tipo=Blocco;
  switch(Blocco)
  {
      case IMAGE_MAP_TOKEN :
        Parse_bumpmap(Bump,Parse_float());
      break;

      case CHECKER_TOKEN :
        Bump->patt.Patt3d=BI_PATT;
        Bump->Patt_fun=Checker_patt;
      break;
      case CERCHI_TOKEN :
        Bump->patt.Patt3d=BI_PATT;
        Bump->Patt_fun=Circles_patt;
      break;
      case MATTONI_TOKEN :
        Bump->patt.Patt3d=BI_PATT;
        Bump->Patt_fun=Brick_patt;
        Bump->patt.vals.Mortar=Parse_float();
      break;
      case MATTONI2_TOKEN :
        Bump->patt.Patt3d=BI_PATT;
        Bump->Patt_fun=Brick2_patt;
        Bump->patt.vals.Mortar=Parse_float();
      break;
      case HEXAGON_TOKEN :
        Bump->patt.Patt3d=BI_PATT;
        Bump->Patt_fun=Hexagon_patt;
      break;

      case LEGNO_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->patt.Wave_type=TRIANGLE;
        Bump->Patt_fun=Wood_patt;
      break;
      case MARMO_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->patt.Wave_type=TRIANGLE;
        Bump->Patt_fun=Marble_patt;
      break;
      case LEOPARDO_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Leopard_patt;
      break;
      case GRANITO_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Granito_patt;
      break;
      case BUMPS_TOKEN :
      case BOZO_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Bozo_patt;
      break;
      case AGATA_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Agate_patt;
      break;
      case GRADIENTE_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->patt.Wave_type=TRIANGLE;
        Bump->Patt_fun=Gradient_patt;
        Parse_vector(Bump->patt.vals.Gradient_vet);
      break;
      case SPOTTED_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Spotted_patt;
      break;
      case RADIALE_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Radial_patt;
      break;
      case SFERICO_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Onion_patt;
      break;
      case PITTURA_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Painted_patt;
      break;
      case MANDELBROT_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Mandel_patt;
        Bump->patt.vals.Iterazioni=(int)(Parse_float());
      break;

      case RIPPLES_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Ripples_patt;
        Bump->patt.vals.Numero_onde=1;
      break;
      case WAVES_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Waves_patt;
        Bump->patt.vals.Numero_onde=1;
      break;
      case DENTS_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Dents_patt;
      break;
      case WRINKLES_TOKEN :
        Bump->patt.Patt3d=COLOR_MAPPED;
        Bump->Patt_fun=Wrinkles_patt;
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      case GRAFFA_CHIUSA_TOKEN :
        Unget_token();
      break;

      default:
        Messaggio(ERR,"Devi definire un tipo di pattern, ho trovato invece %s",Key_stringa);
      break;
  }

  Sm_trov=FALSE;
  Nm_trov=FALSE;
  Blocco=Get_token();
  if (Blocco==NORMAL_MAP_TOKEN)
  {
    Nm_trov=TRUE;
    if ( (tipo==IMAGE_MAP_TOKEN) )
      Messaggio(ERR,"Non e' possibile definire una normal_map con questo tipo di pattern");

    Bump->Bump3d=NORMAL_MAPPED;
    Bump->numsmap=Parse_normal_map(Bump->Slopemap);
  }
  else
  {
    Unget_token();
    switch(tipo)
    {
      case RIPPLES_TOKEN :
        Bump->Bump3d=NORMAL_BUMP;
        Bump->Bump_fun=Ripples_bump;
        Bump->Bump_amount=Parse_float();
        Bump->patt.vals.Numero_onde=1;
      break;
      case WAVES_TOKEN :
        Bump->Bump3d=NORMAL_BUMP;
        Bump->Bump_fun=Waves_bump;
        Bump->Bump_amount=Parse_float();
        Bump->patt.vals.Numero_onde=1;
      break;
      case BUMPS_TOKEN :
        Bump->Bump3d=NORMAL_BUMP;
        Bump->Bump_fun=Bumps_bump;
        Bump->Bump_amount=Parse_float();
      break;
      case DENTS_TOKEN :
        Bump->Bump3d=NORMAL_BUMP;
        Bump->Bump_fun=Dents_bump;
        Bump->Bump_amount=Parse_float();
      break;
      case WRINKLES_TOKEN :
        Bump->Bump3d=NORMAL_BUMP;
        Bump->Bump_fun=Wrinkles_bump;
        Bump->Bump_amount=Parse_float();
      break;

      case CHECKER_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case CERCHI_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case MATTONI_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case MATTONI2_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case HEXAGON_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=3;
        Bump->Slopemap=Rampmap3;
      break;


      case LEGNO_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case MARMO_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case LEOPARDO_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case GRANITO_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case BOZO_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case AGATA_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case GRADIENTE_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case SPOTTED_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case RADIALE_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;

      break;
      case SFERICO_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case PITTURA_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
      case MANDELBROT_TOKEN :
        Bump->Bump3d=SLOPE_MAPPED;
        Bump->Bump_fun=Pattern_bump;
        Bump->Bump_amount=Parse_float();
        Bump->numsmap=2;
        Bump->Slopemap=Rampmap2;
      break;
    }
  }

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case SLOPE_MAP_TOKEN  :
        if (Nm_trov)
          Messaggio(ERR,"Non e' possibile definire una slope_map, avevo gia trovato una normal_map");
        if (Sm_trov)
          Messaggio(ERR,"Avevo gia trovato una slope_map");
        Sm_trov=TRUE;
        Bump->numsmap=Parse_slopemap(Bump->Slopemap);
      break;

      case RAMP_WAVE_TOKEN :
        Bump->patt.Wave_type=RAMP;
      break;
      case TRIANGLE_WAVE_TOKEN :
        Bump->patt.Wave_type=TRIANGLE;
      break;
      case SINE_WAVE_TOKEN :
        Bump->patt.Wave_type=SINE;
      break;
      case SCALLOP_WAVE_TOKEN :
        Bump->patt.Wave_type=SCALLOP;
      break;
      case TURBOLENZA_TOKEN :
        Bump->patt.Turb=Parse_float();
      break;
      case OTTAVE_TOKEN :
        Bump->patt.Octaves=(int)(Parse_float());
      break;
      case FREQUENZA_TOKEN :
        Bump->patt.Freq=Parse_float();
      break;
      case FASE_TOKEN :
        Bump->patt.Phase=Parse_float();
      break;
      case OMEGA_TOKEN  :
        Bump->patt.Omega=Parse_float();
      break;
      case LAMBDA_TOKEN :
        Bump->patt.Lambda=Parse_float();
      break;
      case SORGENTI_TOKEN :
        Bump->patt.vals.Numero_onde=(int)(Parse_float());
        if (Bump->patt.vals.Numero_onde>MAX_NUMBER_OF_WAVES)
          Bump->patt.vals.Numero_onde=MAX_NUMBER_OF_WAVES;
      break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        Actw->tipo=CLASSIC_TRASF;
        Copia_trasf(*(Actw->Ctrasf),Tmp);
        Componi_warp(Bump->Warps,Actw);
        if (Bump->Bump3d&NORMAL_MAPPED)
          for (i=0;i<Bump->numsmap;i++)
            Add_trasf_to_Bump(Bump->Slopemap[i].vals.bump,Tmp);
      break;
      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        Actw->tipo=CLASSIC_TRASF;
        Copia_trasf(*(Actw->Ctrasf),Tmp);
        Componi_warp(Bump->Warps,Actw);
        if (Bump->Bump3d&NORMAL_MAPPED)
          for (i=0;i<Bump->numsmap;i++)
            Add_trasf_to_Bump(Bump->Slopemap[i].vals.bump,Tmp);
      break;
      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        Actw->tipo=CLASSIC_TRASF;
        Copia_trasf(*(Actw->Ctrasf),Tmp);
        Componi_warp(Bump->Warps,Actw);
        if (Bump->Bump3d&NORMAL_MAPPED)
          for (i=0;i<Bump->numsmap;i++)
            Add_trasf_to_Bump(Bump->Slopemap[i].vals.bump,Tmp);
      break;
      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        Actw->tipo=CLASSIC_TRASF;
        Copia_trasf(*(Actw->Ctrasf),Tmp);
        Componi_warp(Bump->Warps,Actw);
        if (Bump->Bump3d&NORMAL_MAPPED)
          for (i=0;i<Bump->numsmap;i++)
            Add_trasf_to_Bump(Bump->Slopemap[i].vals.bump,Tmp);
      break;
      case TRASFORMAZIONE_TOKEN :
        Blocco=Get_token();
        if (Blocco==CHECK_DEFINE_TOKEN)
        {
          if ( (i=Check_define(Key_stringa)) == -1 )
            Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
          else
          {
            switch(Tavola_define[i].Tipo)
            {
              case DTRANSFORM :
                Actw->tipo=CLASSIC_TRASF;
                Copia_trasf(*(Actw->Ctrasf),*((Punttrasf)(Tavola_define[i].Data)));
                Componi_warp(Bump->Warps,Actw);
                if (Bump->Bump3d&NORMAL_MAPPED)
                for (i=0;i<Bump->numsmap;i++)
                  Add_trasf_to_Bump(Bump->Slopemap[i].vals.bump,*((Punttrasf)(Tavola_define[i].Data)));
              break;
              default :
                Messaggio(ERR,"Non posso convertire %s in una trasformazione",Key_stringa);
              break;
            }
          }
        }
        else
          Messaggio(ERR,"Attendevo un identificatore di trasformazione ho trovato invece %s",Key_stringa);
      break;
      case WARPS_TOKEN :
        Parse_warps(Actw);
        Componi_warp(Bump->Warps,Actw);
        if (Bump->Bump3d&NORMAL_MAPPED)
          for (i=0;i<Bump->numsmap;i++)
            Add_warp_to_Bump(Bump->Slopemap[i].vals.bump,Actw);
      break;

      case GRAFFA_CHIUSA_TOKEN : Exit_flag=TRUE; break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Messaggio(ERR,"Attendevo una } ho trovato invece una %s",Key_stringa);
      break;
    }
  }

  //linka il bump
  Bump->Next_bump=OBump;
  OBump=Bump;
  free(Actw->Ctrasf);
  free(Actw);

  PARSE
}

// FINE BUMP



// INIZIO FINISH

void Alloc_finish(Puntfinish &Fin)
{
  Fin = (Tipofinish *) imalloc(sizeof(Tipofinish),"Memoria non sufficiente per allocare l'aspetto\n");
}

void Init_finish(Puntfinish &Fin)
{
  Fin->Ambiente[R]=0.0;
  Fin->Ambiente[G]=0.0;
  Fin->Ambiente[B]=0.0;
  Fin->Diffuso[R]=0.6;
  Fin->Diffuso[G]=0.6;
  Fin->Diffuso[B]=0.6;
  Fin->Diffbright=0.6;
  Fin->Specular[R]=0.0;
  Fin->Specular[G]=0.0;
  Fin->Specular[B]=0.0;
  Fin->Specbright=0.0;
  Fin->Rugosita=0.025;
  Fin->Emittenza=0.0;
  Fin->Riflesso[R]=0;
  Fin->Riflesso[G]=0;
  Fin->Riflesso[B]=0;
  Fin->IOR=1.0;
  Fin->Gloss=0.0;
  Fin->Traslucenza=0.0;
  Fin->Caustint=0.0;
  Fin->Caustpow=1.0;
  Fin->Fadedist=1.0;
  Fin->Fadepow=0.0;
  Fin->Pieno=FALSE;
  Fin->Distribuzione=PHONG_DISTRIB;
  Fin->Metallico=FALSE;
  Fin->Shader=Phong_shader;
}


Copy_finish(Puntfinish &dest,Puntfinish src)
{
  Alloc_finish(dest);
  Init_finish(dest);
  *dest=*src;
}

void Parse_finish(Puntfinish &Fin)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
int i;

  PARSE

  if (Default_text->Finish!=NULL)
    Copy_finish(Fin,Default_text->Finish);
  else
  {
    Alloc_finish(Fin);
    Init_finish(Fin);
  }

  Graffa_aperta=FALSE;
  Exit_flag=FALSE;

  Blocco=Get_token();
  switch(Blocco)
  {
    case GRAFFA_APERTA_TOKEN :
      Graffa_aperta=TRUE;
      Fin->Shader=Phong_shader;
    break;
    case PHONG_TOKEN :
      Fin->Shader=Phong_shader;
    break;
    case COOK_TORRANCE_TOKEN :
      Fin->Shader=Cook_shader;
    break;
    default :
      Messaggio(ERR,"Aspettavo una {, ho torvato %s",Key_stringa);
    break;
  }

  while (!Exit_flag)
  {
    Blocco=Get_token();
    if ((!Graffa_aperta) && (Blocco!=GRAFFA_APERTA_TOKEN))
      Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);
    switch(Blocco)
    {
      case GRAFFA_APERTA_TOKEN :
        if (Graffa_aperta)
          Messaggio(ERR,"Parentesi { gia' presente");
        else Graffa_aperta=TRUE;
      break;
      case AMBIENTE_TOKEN : Parse_colore(Fin->Ambiente); break;
      case DIFFUSO_TOKEN :
        Parse_colore(Fin->Diffuso);
        Fin->Diffbright=bright(Fin->Diffuso);
      break;
      case SPECULAR_TOKEN :
        Parse_colore(Fin->Specular);
        Fin->Specbright=bright(Fin->Specular);
      break;
      case EMITTENZA_TOKEN : Fin->Emittenza=Parse_float(); break;
      case RUGOSITA_TOKEN : Fin->Rugosita=Parse_float(); break;
      case RIFLESSO_TOKEN : Parse_colore(Fin->Riflesso); break;
      case GLOSS_TOKEN : Fin->Gloss=Parse_float(); break;
      case TRASLUCENZA_TOKEN : Fin->Traslucenza=Parse_float(); break;
      case CAUSTIC_TOKEN : Fin->Caustpow=Parse_float(); Fin->Caustint=Parse_float();break;
      case FADE_DIST_TOKEN : Fin->Fadedist=Parse_float(); break;
      case FADE_POWER_TOKEN : Fin->Fadepow=Parse_float(); break;
      case PIENO_TOKEN : Fin->Pieno=TRUE; break;
      case IDR_TOKEN : Fin->IOR=Parse_float(); break;
      case METALLICO_TOKEN : Fin->Metallico=TRUE; break;
      case PHONG_TOKEN : Fin->Distribuzione=PHONG_DISTRIB; break;
      case BLINN_TOKEN : Fin->Distribuzione=BLINN_DISTRIB; break;
      case GAUSS_TOKEN : Fin->Distribuzione=GAUSS_DISTRIB; break;
      case COOK_TOKEN : Fin->Distribuzione=COOK_DISTRIB; break;
      case REITZ_TOKEN : Fin->Distribuzione=REITZ_DISTRIB; break;

      case GRAFFA_CHIUSA_TOKEN : Exit_flag=TRUE; break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      case CHECK_DEFINE_TOKEN :
        if ( (i=Check_define(Key_stringa)) == -1 )
          Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
        else
        {
          switch(Tavola_define[i].Tipo)
          {
            case DFINISH :
              Copy_finish(Fin,(Puntfinish)(Tavola_define[i].Data));
            break;

            default :
              Messaggio(ERR,"Non posso convertire %s in un aspetto",Key_stringa);
            break;
          }
        }
      break;
      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }
  PARSE
}

// FINE FINISH



// INIZIO MATERIAL

void Alloc_material(Punttile &Text)
{
  Text = (Tile *) imalloc(sizeof(Tile),"Memoria non sufficiente per allocare il materiale\n");
}

void Init_material(Punttile &Text)
{
  Text->Tipo=NOTILE;
  Text->Tilepattern=NULL;
  Text->Tiles=NULL;
  //Text->Tilemap=NULL;

  Text->Pattern=NULL;
  Text->Finish=NULL;
  Text->Bump=NULL;
}

void Copy_material(Punttile dest,Punttile src)
{
  *dest=*src;

  dest->Pattern=NULL;
  dest->Finish=NULL;
  dest->Bump=NULL;

  if (src->Pattern!=NULL)
    Copy_pattern(dest->Pattern,src->Pattern);

  if (src->Finish!=NULL)
    Copy_finish(dest->Finish,src->Finish);

  if (src->Bump!=NULL)
    Copy_normal(dest->Bump,src->Bump);
}


void Link_mat_to_Prim(Tipoprimitiva &Prim,Punttile Text,boolean Def)
{
Tipoprimitiva Scan;

  if (Prim->Tipo==CSG)
  {
    Scan=Prim->Def.Def_CSG->Primitive;
    while(Scan!=NULL)
    {
      if (Scan->Texture==NULL)
        Link_mat_to_Prim(Scan,Text,Def);
      else
        Link_mat_to_Prim(Scan,Scan->Texture,Def);
      Scan=Scan->Prossima_prim;
    }
  } //FINE CSG
  else
  {
    if (Prim->Texture==NULL)
    {
      Prim->Texture=Text;
      Prim->Default_text=Def;
    }
  }
}


void Check_material(Punttile &Text)
{
int i;

  switch (Text->Tipo)
  {
    case NOTILE :
      if (Text->Pattern==NULL)
        if (Default_text->Pattern!=NULL)
          Copy_pattern(Text->Pattern,Default_text->Pattern);

      if (Text->Finish==NULL)
        if (Default_text->Finish!=NULL)
          Copy_finish(Text->Finish,Default_text->Finish);

      if (Text->Bump==NULL)
        if (Default_text->Bump!=NULL)
          Copy_normal(Text->Bump,Default_text->Bump);
    break;

    case MATERIAL_MAP :
      for (i=0; i<Text->Num_tile; i++)
        Check_material(Text->Tiles[i]);
    break;

    default : break;
  }
}


void Parse_material(Punttile &Text)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
int i;

  PARSE
  Alloc_material(Text);
  Init_material(Text);

  Graffa_aperta=FALSE;
  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    if ((!Graffa_aperta) && (Blocco!=GRAFFA_APERTA_TOKEN))
      Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);
    switch(Blocco)
    {
      case GRAFFA_APERTA_TOKEN :
        if (Graffa_aperta)
          Messaggio(ERR,"Parentesi { gia' presente");
        else Graffa_aperta=TRUE;
      break;

      case PATTERN_TOKEN :
        Parse_pattern(Text->Pattern);
      break;

      case FINISH_TOKEN :
        Parse_finish(Text->Finish);
      break;

      case NORMALE_TOKEN :
        Parse_normal(Text->Bump);
      break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);

        if (Text->Bump!=NULL)
          Add_trasf_to_Bump(Text->Bump,Tmp);

        if (Text->Pattern!=NULL)
          Add_trasf_to_Pattern(Text->Pattern,Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);

        if (Text->Bump!=NULL)
          Add_trasf_to_Bump(Text->Bump,Tmp);

        if (Text->Pattern!=NULL)
          Add_trasf_to_Pattern(Text->Pattern,Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);

        if (Text->Bump!=NULL)
          Add_trasf_to_Bump(Text->Bump,Tmp);

        if (Text->Pattern!=NULL)
          Add_trasf_to_Pattern(Text->Pattern,Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);

        if (Text->Bump!=NULL)
          Add_trasf_to_Bump(Text->Bump,Tmp);

        if (Text->Pattern!=NULL)
          Add_trasf_to_Pattern(Text->Pattern,Tmp);
      break;

      case TRASFORMAZIONE_TOKEN :
        Blocco=Get_token();
        if (Blocco==CHECK_DEFINE_TOKEN)
        {
          if ( (i=Check_define(Key_stringa)) == -1 )
            Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
          else
          {
            switch(Tavola_define[i].Tipo)
            {
              case DTRANSFORM :
                if (Text->Bump!=NULL)
                  Add_trasf_to_Bump(Text->Bump,*((Punttrasf)(Tavola_define[i].Data)));

                if (Text->Pattern!=NULL)
                  Add_trasf_to_Pattern(Text->Pattern,*((Punttrasf)(Tavola_define[i].Data)));
              break;
              default :
                Messaggio(ERR,"Non posso convertire %s in una trasformazione",Key_stringa);
              break;
            }
          }
        }
        else
          Messaggio(ERR,"Attendevo un identificatore di trasformazione ho trovato invece %s",Key_stringa);
      break;

      case GRAFFA_CHIUSA_TOKEN : Exit_flag=TRUE; break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      case CHECK_DEFINE_TOKEN :
        if ( (i=Check_define(Key_stringa)) == -1 )
          Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
        else
        {
          switch(Tavola_define[i].Tipo)
          {
            case DMATERIAL :
              Copy_material(Text,(Punttile)(Tavola_define[i].Data));
            break;

            default :
              Messaggio(ERR,"Non posso convertire %s in un materiale",Key_stringa);
            break;
          }
        }
      break;
      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }

  Check_material(Text);

  PARSE
}


// FINE MATERIAL



// INIZIO MATERIAL_MAPPING

void Alloc_tile(Punttile * &Text,int n)
{
  Text = (Punttile *) imalloc(n*sizeof(Punttile),"Memoria non sufficiente per allocare il materiale\n");
}

void Init_tile(Punttile &Text)
{
  Text->Tipo=MATERIAL_MAP;
  Text->Num_tile=0;
  Text->Tilepattern=NULL;
  Text->Tiles=NULL;
  //Text->Tilemap=NULL;

  Text->Pattern=NULL;
  Text->Finish=NULL;
  Text->Bump=NULL;
}

void Copy_tile(Punttile dest,Punttile src)
{
int i;

  switch (src->Tipo)
  {
    case NOTILE :
      Init_material(dest);
      Copy_material(dest,src);
    break;

    case MATERIAL_MAP :
      *dest=*src;
      Alloc_tile(dest->Tiles,src->Num_tile);
      for (i=0; i<src->Num_tile; i++)
        Copy_tile(dest->Tiles[i],src->Tiles[i]);
    break;

    default : break;
  }
}


void Parse_tile(Punttile &Text)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
int i,n;
char Appo[1024];


  PARSE
  Alloc_material(Text);
  Init_tile(Text);
  Alloc_pattern(Text->Tilepattern);
  Init_pattern(Text->Tilepattern);
  n=0;
  Exit_flag=FALSE;

  Graffa_aperta=FALSE;
  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);
  Graffa_aperta=TRUE;

  Blocco=Get_token();
  switch(Blocco)
  {
    case IMAGE_MAP_TOKEN :
      Alloc_image(Text->Tilepattern->Imagemap);
      Text->Tilepattern->Imagemap->Once=FALSE;
      Text->Tilepattern->Imagemap->Data=NULL;
      Text->Tilepattern->Imagemap->Proiezione=1;
      Text->Tilepattern->Imagemap->Smooth=0;
      Text->Tilepattern->Imagemap->Global_filter=0.0;
      Text->Tilepattern->Imagemap->Global_trasmit=0.0;
      Text->Tilepattern->patt.Patt3d=IMAGE_MAP;

      Blocco=Get_token();
      switch(Blocco)
      {
        case GRAFFA_APERTA_TOKEN :
          Messaggio(ERR,"Parentesi { gia' presente");
        case BMP_TOKEN :
          strcpy(Appo,Parse_string());
          if (Cerca_path(Appo)==TRUE)
            strcpy(Text->Tilepattern->Imagemap->Nome,Appo);
          else
            Messaggio(ERR,"Non trovo il file %s.",Appo);
          Text->Tilepattern->Imagemap->Tipo=BMP;
          Load_image(*(Text->Tilepattern->Imagemap));
          if (Text->Tilepattern->Imagemap->Pal_tipo!=PALETTED)
            Messaggio(ERR,"L'immagine %s per il material mapping deve essere paletted",Text->Tilepattern->Imagemap->Nome);
          Text->Num_tile=Text->Tilepattern->Imagemap->Num_col;
        break;
      }
    break;

    case CHECKER_TOKEN :
      Text->Num_tile=2;
      Text->Tilepattern->patt.Patt3d=BI_PATT;
      Text->Tilepattern->Patt_fun=Checker_patt;
    break;

    case CERCHI_TOKEN :
      Text->Num_tile=2;
      Text->Tilepattern->patt.Patt3d=BI_PATT;
      Text->Tilepattern->Patt_fun=Circles_patt;
    break;
    case MATTONI_TOKEN :
      Text->Num_tile=2;
      Text->Tilepattern->patt.Patt3d=BI_PATT;
      Text->Tilepattern->Patt_fun=Brick_patt;
      Text->Tilepattern->patt.vals.Mortar=Parse_float();
    break;
    case MATTONI2_TOKEN :
      Text->Num_tile=2;
      Text->Tilepattern->patt.Patt3d=BI_PATT;
      Text->Tilepattern->Patt_fun=Brick2_patt;
      Text->Tilepattern->patt.vals.Mortar=Parse_float();
    break;
      case HEXAGON_TOKEN :
      Text->Num_tile=3;
      Text->Tilepattern->patt.Patt3d=BI_PATT;
      Text->Tilepattern->Patt_fun=Hexagon_patt;
    break;
    default :
      Messaggio(ERR,"Devi specificare un tiling",Key_stringa);
    break;
  }

  Alloc_tile(Text->Tiles,Text->Num_tile);
  for (i=0; i<Text->Num_tile;i++)
    Text->Tiles[i]=NULL;


  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case GRAFFA_APERTA_TOKEN :
        if (Graffa_aperta)
          Messaggio(ERR,"Parentesi { gia' presente");
        else Graffa_aperta=TRUE;
      break;

      case PROIEZIONE_TOKEN :
        if (Text->Tilepattern->Imagemap!=NULL)
          Text->Tilepattern->Imagemap->Proiezione=(int)Parse_float();
        else
          Parse_float();
      break;

      case TURBOLENZA_TOKEN :
        Text->Tilepattern->patt.Turb=Parse_float();
      break;
      case OTTAVE_TOKEN :
        Text->Tilepattern->patt.Octaves=(int)(Parse_float());
      break;
      case FREQUENZA_TOKEN :
        Text->Tilepattern->patt.Freq=Parse_float();
      break;
      case FASE_TOKEN :
        Text->Tilepattern->patt.Phase=Parse_float();
      break;
      case OMEGA_TOKEN  :
        Text->Tilepattern->patt.Omega=Parse_float();
      break;
      case LAMBDA_TOKEN :
        Text->Tilepattern->patt.Lambda=Parse_float();
      break;

      case MATERIALE_TOKEN :
        if(n<Text->Num_tile)
        {
          Parse_material(Text->Tiles[n]);
          n++;
        }
        else
          Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;

      case MATERIAL_MAP_TOKEN :
        if(n<Text->Num_tile)
        {
          Text->Tiles[n]=NULL;
          Parse_tile(Text->Tiles[n]);
          n++;
        }
        else
          Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;


      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        Add_trasf_to_Tile(Text,Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        Add_trasf_to_Tile(Text,Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        Add_trasf_to_Tile(Text,Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        Add_trasf_to_Tile(Text,Tmp);
      break;

      case TRASFORMAZIONE_TOKEN :
        Blocco=Get_token();
        if (Blocco==CHECK_DEFINE_TOKEN)
        {
          if ( (i=Check_define(Key_stringa)) == -1 )
            Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
          else
          {
            switch(Tavola_define[i].Tipo)
            {
              case DTRANSFORM :
                Add_trasf_to_Tile(Text,*((Punttrasf)(Tavola_define[i].Data)));
              break;
              default :
                Messaggio(ERR,"Non posso convertire %s in una trasformazione",Key_stringa);
              break;
            }
          }
        }
        else
          Messaggio(ERR,"Attendevo un identificatore di trasformazione ho trovato invece %s",Key_stringa);
      break;

      case GRAFFA_CHIUSA_TOKEN : Exit_flag=TRUE; break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;
      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }
  Check_material(Text);
  PARSE
}

// FINE MATERIAL_MAPPING

