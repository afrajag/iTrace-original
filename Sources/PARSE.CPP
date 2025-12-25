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
extern unsigned long int *rand_gen;
extern int num_rand;

extern Puntmap Agatamap,Bozomap,Graymap,Mandelmap,Marblemap,Radialmap,Woodmap;
extern Puntmap Rampmap2,Rampmap3;

int filedim;
int ind;
int parsepos;

extern Tipodefine Tavola_define[MAX_DEFINE];
extern int ind_def;
extern Tipopath Tavola_path[MAX_PATH];
extern int ind_path;
extern Tipodirective Tavola_directive[MAX_DIRECTIVE];
extern int ind_dir;
extern int State;



void Barra(long int Act,long int Tot)
{
unsigned int Num;
char *segno = "|/-\\|/-\\";

  Num=(unsigned int)((DBL)Act/(DBL)Tot*100.0);
  if (Num>Oldnum)
  {
    Spin_ind=Spin_ind % 8;
    printf("\r%s : Parsing...  : %u %%  %c                        ",File_parse,Num,segno[Spin_ind]);
    Spin_ind++;
    Oldnum=Num;
  }
}

void Parse_line()
{
boolean Exit_flag;
char Ch;

  Exit_flag=FALSE;
  while (!(Exit_flag))
  {
    Ch = fgetc(Fileparse);
    if ((Ch==EOF) || (Ch=='\n')) Exit_flag=TRUE;
  }
  Back(Ch);
}


void Parse_c_comment()
{
boolean Exit_flag;
char Ch;

  Exit_flag=FALSE;
  while (!(Exit_flag))
  {
    Ch = fgetc(Fileparse);
    if (Ch==EOF) Exit_flag=TRUE;

    switch (Ch)
    {
      case '/' : Ch=fgetc(Fileparse);
                  if (Ch==EOF) Exit_flag=TRUE;
                  else if (Ch=='*') Parse_c_comment();
                  break;
      case '*'  : Ch=fgetc(Fileparse);
                  if (Ch==EOF) Exit_flag=TRUE;
                  else if (Ch=='/') return;
                  break;
      default  : break;
    }
  }
  Back(Ch);
}


static boolean Skip()
{
boolean Exit_flag;
char Ch;

  Exit_flag=FALSE;
  while (!(Exit_flag))
  {
    Ch = fgetc(Fileparse);
    if (Ch==EOF)
      return FALSE;

    switch (Ch)
    {
      case ' '  :
      case '\n' :
      case '\t' : break;

      case '/' :  Ch = fgetc(Fileparse);
                  if (Ch==EOF)
                  {
                    Exit_flag=TRUE;
                    Back(Ch);
                  }
                  else if (Ch=='/') Parse_line();
                       else if (Ch=='*') Parse_c_comment();
                            else
                            {
                              Back(Ch);
                              Exit_flag=TRUE;
                            }
                  break;
      default  : Exit_flag=TRUE; break;
    }
  }
  Back(Ch);
  return(TRUE);
}

char *Parse_keyword()
{
char Ch;
int i;
boolean Esci;

  Key_stringa[0]='\0';
  Ch='a';
  Esci=FALSE;
  i=0;
  if (!Skip()) Esci=TRUE;
  while ( (Ch!=' ') &&
          (Ch!='\n') &&
          (Ch!='\t') &&
          (Ch!='}') &&
          (Ch!='{') &&
          (Ch!='"') &&
          (Ch!='[') &&
          (Ch!=']') &&
          (Ch!='<') &&
          (Ch!='>') &&
          (Ch!='#') &&
          (Ch!='=') &&
          (Ch!='(') &&
          (Ch!=')') &&
          (! Esci)
        )
  {
   Ch = fgetc(Fileparse);
   Key_stringa[i]=Ch;
   i++;
  }
  Back(Ch);

  if ((i==1) && (Esci==FALSE))
  {
    Key_stringa[1]='\0';
    Ch = fgetc(Fileparse);
  }
  else
  {
    Key_stringa[i-1]='\0';
  }
  if (Esci)
  {
    strcpy(Key_stringa,"FINE_FILE\0");
  }
  return Key_stringa;
}


char *Parse_include()
{
char Stringa[1024];
char Ch;

  if (!Skip()) Messaggio(ERR,"Fine file prematura");
  Ch = fgetc(Fileparse);

  if (Ch!='"') Messaggio(ERR,"Trovato %s invece di \"",&Ch);

  strcpy(Stringa,Parse_keyword());

  if (!Skip()) Messaggio(ERR,"Fine file prematura");
  Ch = fgetc(Fileparse);
  if (Ch!='"') Messaggio(ERR,"Trovato %s invece di \"",&Ch);
  strcpy(Key_stringa,Stringa);
  return Key_stringa;
}


int bscomp(const void *key,const void *Elem)
{
 const char *p1 = (const char *)key;
 const char *p2 = ((Tipoassociazioni *)Elem)->Keyword;
 return ( strcmp (p1 , p2 ));

}


Tipotoken Skip_directive()
{
char Ch;
Tipotoken Blocco;
int Esci;

  Esci=FALSE;
  while (!Esci)
  {
    Ch='a';
    while (Ch!='#')
    {
      Ch = fgetc(Fileparse);
      if (Ch==EOF)
        Messaggio(ERR,"Fine file prematura");
      if (Ch=='\\')
      {
        Back(Ch);
        if (!Skip())
          Messaggio(ERR,"Fine file prematura");
        Ch=fgetc(Fileparse);
        if (Ch==EOF)
          Messaggio(ERR,"Fine file prematura");
      }
    }

    Blocco=Get_token();
    switch(Blocco)
    {
      case IF_TOKEN :
      case ELSE_TOKEN :
      case END_TOKEN :
      case WHILE_TOKEN :
      case IFDEF_TOKEN :
      case IFNDEF_TOKEN :
      case SWITCH_TOKEN :
      case CASE_TOKEN :
      case RANGE_TOKEN :
      case BREAK_TOKEN :
        Esci=TRUE;
      break;

      case INCLUDE_TOKEN :
      case DEFINE_TOKEN :
      case PRINT_TOKEN :
      break;

      default :
        Messaggio(ERR,"Direttiva non conosciuta : %s",Key_stringa);
      break;
    }
  }
  return (Blocco);
}

char *Parse_expr(int &i);
int Exist_define(char *Nome,int &num);

void Directive(Tipotoken Blocco)
{
DBL cond,cond2;
char Appo[1024],s[1024];
Vettore4d vec;
int i,j;

  while (TRUE)
  {
    switch(Blocco)
    {
      case IF_TOKEN :
        ind_dir++;
        if (ind_dir>1023)
          Messaggio(ERR,"Troppe direttive annidate");

        if (ind_dir>0)
        {
          if (!Tavola_directive[ind_dir-1].skip)
            cond=Parse_float();
          else
            cond=1.0;
        }
        else
          cond=Parse_float();

        Tavola_directive[ind_dir].tipo=IF;
        if (ind_dir>0)
          Tavola_directive[ind_dir].skip=((cond!=1.0) || (Tavola_directive[ind_dir-1].skip));
        else
          Tavola_directive[ind_dir].skip=(cond!=1.0);

        if (Tavola_directive[ind_dir].skip)
          Blocco=Skip_directive();
        else
          return;
      break;

      case IFDEF_TOKEN :
        if (!Skip())
          Messaggio(ERR,"Fine file prematura");
        Ch = fgetc(Fileparse);
        if (Ch!='(') Messaggio(ERR,"Manca (");
        strcpy(Appo,Parse_keyword());
        Ch = fgetc(Fileparse);
        if (Ch!=')') Messaggio(ERR,"Manca )");
        ind_dir++;
        if (ind_dir>1023)
          Messaggio(ERR,"Troppe direttive annidate");

        cond=Exist_define(Appo,i);
        Tavola_directive[ind_dir].tipo=IF;
        if (ind_dir>0)
          Tavola_directive[ind_dir].skip=((cond!=1.0) || (Tavola_directive[ind_dir-1].skip));
        else
          Tavola_directive[ind_dir].skip=(cond!=1.0);
        if (Tavola_directive[ind_dir].skip)
          Blocco=Skip_directive();
        else
          return;
      break;

      case IFNDEF_TOKEN :
        if (!Skip())
          Messaggio(ERR,"Fine file prematura");
        Ch = fgetc(Fileparse);
        if (Ch!='(') Messaggio(ERR,"Manca (");
        strcpy(Appo,Parse_keyword());
        Ch = fgetc(Fileparse);
        if (Ch!=')') Messaggio(ERR,"Manca )");
        ind_dir++;
        if (ind_dir>1023)
          Messaggio(ERR,"Troppe direttive annidate");

        cond=!Exist_define(Appo,i);
        Tavola_directive[ind_dir].tipo=IF;
        if (ind_dir>0)
          Tavola_directive[ind_dir].skip=((cond!=1.0) || (Tavola_directive[ind_dir-1].skip));
        else
          Tavola_directive[ind_dir].skip=(cond!=1.0);
        if (Tavola_directive[ind_dir].skip)
          Blocco=Skip_directive();
        else
          return;
      break;

      case ELSE_TOKEN :
        if (ind_dir==-1)
        {
          Messaggio(ERR,"#else non corrispondente ad altra direttiva");
        }
        switch(Tavola_directive[ind_dir].tipo)
        {
          case IF :
            if (ind_dir>0)
              Tavola_directive[ind_dir].skip=((!Tavola_directive[ind_dir].skip) || (Tavola_directive[ind_dir-1].skip));
            else
              Tavola_directive[ind_dir].skip=(!Tavola_directive[ind_dir].skip);
            if (Tavola_directive[ind_dir].skip)
              Blocco=Skip_directive();
            else
              return;
          break;

          case SWITCH :
            if (Tavola_directive[ind_dir].sat)
            {
              Tavola_directive[ind_dir].skip=TRUE;
              Blocco=Skip_directive();
            }
            else
            {
              if (ind_dir>0)
                Tavola_directive[ind_dir].skip=((!Tavola_directive[ind_dir].skip) || (Tavola_directive[ind_dir-1].skip));
              else
                Tavola_directive[ind_dir].skip=(!Tavola_directive[ind_dir].skip);
              if (Tavola_directive[ind_dir].skip)
                Blocco=Skip_directive();
              else
                return;
            }
          break;
        }
      break;

      case WHILE_TOKEN :
        ind_dir++;
        if (ind_dir>1023)
          Messaggio(ERR,"Troppe direttive annidate");

        if (ind_dir>0)
        {
          if (!Tavola_directive[ind_dir-1].skip)
          {
            i=j=0;
            strcpy(Appo,Parse_expr(j));
            if (Calcola(Appo,cond,vec,s,i)==1)
#ifdef FSEEK1
              fseek(Fileparse, i-j , SEEK_CUR);
#else
              fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif

            else
              Messaggio(ERR,"Condizione del While di tipo sbagliato : %s",Appo);
            Tavola_directive[ind_dir].pos=ftell(Fileparse);
            strcpy(Tavola_directive[ind_dir].cond,Appo);
          }
          else
            cond=1.0;
        }
        else
        {
          i=j=0;
          strcpy(Appo,Parse_expr(j));
          if (Calcola(Appo,cond,vec,s,i)==1)
#ifdef FSEEK1
              fseek(Fileparse, i-j , SEEK_CUR);
#else
              fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif
          else
            Messaggio(ERR,"Condizione del While di tipo sbagliato : %s",Appo);
          Tavola_directive[ind_dir].pos=ftell(Fileparse);
          strcpy(Tavola_directive[ind_dir].cond,Appo);
        }

        Tavola_directive[ind_dir].tipo=WHILE;

        if (ind_dir>0)
          Tavola_directive[ind_dir].skip=((cond!=1.0) || (Tavola_directive[ind_dir-1].skip));
        else
          Tavola_directive[ind_dir].skip=(cond!=1.0);
        if (Tavola_directive[ind_dir].skip)
          Blocco=Skip_directive();
        else
          return;
      break;

      case SWITCH_TOKEN :
        ind_dir++;
        if (ind_dir>1023)
          Messaggio(ERR,"Troppe direttive annidate");

        if (ind_dir>0)
        {
          if (!Tavola_directive[ind_dir-1].skip)
            Tavola_directive[ind_dir].val=Parse_float();
          else
            Tavola_directive[ind_dir].val=1.0;
        }
        else
          Tavola_directive[ind_dir].val=Parse_float();

        Tavola_directive[ind_dir].sat=FALSE;
        Tavola_directive[ind_dir].tipo=SWITCH;
        Tavola_directive[ind_dir].skip=TRUE;

        if (Tavola_directive[ind_dir].skip)
          Blocco=Skip_directive();
        else
          return;
      break;

      case CASE_TOKEN :
        if (ind_dir==-1)
        {
          Messaggio(ERR,"#case non corrispondente ad uno #switch");
        }
        switch (Tavola_directive[ind_dir].tipo)
        {
          case SWITCH :
            if (Tavola_directive[ind_dir].sat==FALSE)
            {
              if (ind_dir>0)
              {
                if (!Tavola_directive[ind_dir-1].skip)
                  cond=Parse_float();
                else
                  cond=1.0;
              }
              else
                cond=Parse_float();


              if (fabs(cond-Tavola_directive[ind_dir].val)<1.0e-8)
              {
                Tavola_directive[ind_dir].sat=TRUE;
                Tavola_directive[ind_dir].tipo=CASE;
                Tavola_directive[ind_dir].skip=Tavola_directive[ind_dir-1].skip;
                if (Tavola_directive[ind_dir].skip)
                  Blocco=Skip_directive();
                else
                  return;
              }
              else
              {
                if (Tavola_directive[ind_dir].skip)
                  Blocco=Skip_directive();
                else
                  return;
              }
            }
            else
            {
              if (Tavola_directive[ind_dir].skip)
                Blocco=Skip_directive();
              else
                return;
            }
          break;

          case CASE :
            if (ind_dir>0)
            {
              if (!Tavola_directive[ind_dir-1].skip)
                cond=Parse_float();
              else
                cond=1.0;
            }
            else
              cond=Parse_float();

            Tavola_directive[ind_dir].skip=Tavola_directive[ind_dir-1].skip;
            if (Tavola_directive[ind_dir].skip)
              Blocco=Skip_directive();
            else
              return;
          break;
        }
      break;

      case RANGE_TOKEN :
        if (ind_dir==-1)
        {
          Messaggio(ERR,"#range non corrispondente ad uno #switch");
        }
        switch (Tavola_directive[ind_dir].tipo)
        {
          case SWITCH :
            if (Tavola_directive[ind_dir].sat==FALSE)
            {
              if (ind_dir>0)
              {
                if (!Tavola_directive[ind_dir-1].skip)
                {
                  if (!Skip()) Messaggio(ERR,"Fine file prematura");
                  Ch = fgetc(Fileparse);
                  if (Ch!='(') Messaggio(ERR,"Manca (");
                  cond=Parse_float();
                  Ch = fgetc(Fileparse);
                  if (Ch!=',') Messaggio(ERR,"Manca ,");
                  cond2=Parse_float();
                  Ch = fgetc(Fileparse);
                  if (Ch!=')') Messaggio(ERR,"Manca )");
                }
                else
                {
                  cond=1.0;
                  cond2=1.0;
                }
              }
              else
              {
                if (!Skip()) Messaggio(ERR,"Fine file prematura");
                Ch = fgetc(Fileparse);
                if (Ch!='(') Messaggio(ERR,"Manca (");
                cond=Parse_float();
                Ch = fgetc(Fileparse);
                if (Ch!=',') Messaggio(ERR,"Manca ,");
                cond2=Parse_float();
                Ch = fgetc(Fileparse);
                if (Ch!=')') Messaggio(ERR,"Manca )");
              }

              if ((Tavola_directive[ind_dir].val-cond>-1.0e-8) && (Tavola_directive[ind_dir].val-cond2)<1.0e-8)
              {
                Tavola_directive[ind_dir].sat=TRUE;
                Tavola_directive[ind_dir].tipo=CASE;
                Tavola_directive[ind_dir].skip=Tavola_directive[ind_dir-1].skip;
                if (Tavola_directive[ind_dir].skip)
                  Blocco=Skip_directive();
                else
                  return;
              }
              else
              {
                if (Tavola_directive[ind_dir].skip)
                  Blocco=Skip_directive();
                else
                  return;
              }
            }
            else
            {
              if (Tavola_directive[ind_dir].skip)
                Blocco=Skip_directive();
              else
                return;
            }
          break;

          case CASE :
            if (ind_dir>0)
            {
              if (!Tavola_directive[ind_dir-1].skip)
              {
                if (!Skip()) Messaggio(ERR,"Fine file prematura");
                Ch = fgetc(Fileparse);
                if (Ch!='(') Messaggio(ERR,"Manca (");
                cond=Parse_float();
                Ch = fgetc(Fileparse);
                if (Ch!=',') Messaggio(ERR,"Manca ,");
                cond2=Parse_float();
                Ch = fgetc(Fileparse);
                if (Ch!=')') Messaggio(ERR,"Manca )");
              }
              else
              {
                cond=1.0;
                cond2=1.0;
              }
            }
            else
            {
              if (!Skip()) Messaggio(ERR,"Fine file prematura");
              Ch = fgetc(Fileparse);
              if (Ch!='(') Messaggio(ERR,"Manca (");
              cond=Parse_float();
              Ch = fgetc(Fileparse);
              if (Ch!=',') Messaggio(ERR,"Manca ,");
              cond2=Parse_float();
              Ch = fgetc(Fileparse);
              if (Ch!=')') Messaggio(ERR,"Manca )");
            }

            Tavola_directive[ind_dir].skip=Tavola_directive[ind_dir-1].skip;
            if (Tavola_directive[ind_dir].skip)
              Blocco=Skip_directive();
            else
              return;
          break;
        }
      break;

      case BREAK_TOKEN :
        if (ind_dir==-1)
        {
          Messaggio(ERR,"#break non corrispondente ad un #case o ad un #range");
        }
        switch (Tavola_directive[ind_dir].tipo)
        {
          case SWITCH :
            if (Tavola_directive[ind_dir].skip)
              Blocco=Skip_directive();
            else
              return;
          break;

          case CASE :
            Tavola_directive[ind_dir].tipo=SWITCH;
            Tavola_directive[ind_dir].skip=TRUE;
            if (Tavola_directive[ind_dir].skip)
              Blocco=Skip_directive();
            else
              return;
          break;
        }
      break;

      case END_TOKEN :
        if (ind_dir==-1)
        {
          Messaggio(ERR,"#end non corrispondente ad altra direttiva");
        }
        switch (Tavola_directive[ind_dir].tipo)
        {
          case IF :
          case SWITCH :
            ind_dir--;
            if (ind_dir>-1)
            {
              if (Tavola_directive[ind_dir].skip)
                Blocco=Skip_directive();
              else
                return;
            }
            else
              return;
          break;

          case WHILE :
            if (ind_dir>0)
            {
              if (Tavola_directive[ind_dir-1].skip)
              {
                ind_dir--;
                Blocco=Skip_directive();
              }
              else
              {
                if (Tavola_directive[ind_dir].skip)
                {
                  ind_dir--;
                  if (ind_dir>-1)
                  {
                    if (Tavola_directive[ind_dir].skip)
                      Blocco=Skip_directive();
                    else
                      return;
                  }
                  else
                    return;
                }
                else
                {
                  i=0;
                  Calcola(Tavola_directive[ind_dir].cond,cond,vec,s,i);
                  if (cond==1.0)
                  {
                    fseek(Fileparse,Tavola_directive[ind_dir].pos,SEEK_SET);
                    return;
                  }
                  else
                  {
                    ind_dir--;
                    if (ind_dir>-1)
                    {
                      if (Tavola_directive[ind_dir].skip)
                        Blocco=Skip_directive();
                      else
                        return;
                    }
                    else
                      return;
                  }
                }
              }
            }
            else
            if (ind_dir==0)
            {
              if (Tavola_directive[ind_dir].skip)
              {
                ind_dir--;
                return;
              }
              else
              {
                i=0;
                Calcola(Tavola_directive[ind_dir].cond,cond,vec,s,i);
                if (cond==1.0)
                {
                  fseek(Fileparse,Tavola_directive[ind_dir].pos,SEEK_SET);
                  return;
                }
                else
                {
                  ind_dir--;
                  return;
                }
              }
            }
          break;
        }
      break;
      default :
        Messaggio(ERR,"Direttiva non conosciuta : %s",Key_stringa);
      break;
    }
  }
}


void Unget_token()
{
  fseek(Fileparse, parsepos , SEEK_SET);
}

Tipotoken Get_token()
{
char Ch;
int i,j;
Tipoassociazioni *Ris;
Tipotoken Blocco;
char Appo[1024];
int pos,old_def,temp_def,act_def,esiste;
char Nome_define[1024];
double *Datadbl;
char *Datastring;
Tipocolore *Datacolor;
Punttile Datatile;
Puntpattern Datapatt;
Puntfinish Datafin;
Puntbump Databump;
Tipoprimitiva Dataprim;
Puntmap Datamap;
Osservatore *Datacamera;
Tipofonte Dataluce;
Tipocolore Datacolor2;
Punttrasf Datatrasf;

  while(TRUE)
  {
  parsepos=ftell(Fileparse);

  if (!Skip()) return FINE_FILE_TOKEN;

  Ch = fgetc(Fileparse);
  switch (Ch)
  {
    case '{' : return GRAFFA_APERTA_TOKEN; break;
    case '}' : return GRAFFA_CHIUSA_TOKEN; break;
    //case '#' : return CANCELLETTO_TOKEN; break;
    case '#' :
      Blocco=Get_token();
      switch(Blocco)
      {
        case INCLUDE_TOKEN :
          Unget_token();
          return CANCELLETTO_TOKEN;
        break; // Fine #INCLUDE

        case PRINT_TOKEN:
          strcpy(Appo,Parse_string());
          printf("\r                                                     \r");
          printf("%s\n",Appo);
          continue;
        break;

        case DEFINE_TOKEN :
          strcpy(Nome_define,Parse_keyword());

          if (!Skip())
            Messaggio(ERR,"Fine file prematura");
          Ch = fgetc(Fileparse);
          if (Ch!='=') Messaggio(ERR,"Manca =");  //  si assicura che sia presente un uguale

          esiste=Exist_define(Nome_define,old_def);
          if (esiste==TRUE)
            act_def=old_def;
          else
          {
            act_def=ind_def;
            ind_def++;
            Tavola_define[act_def].Keyword=(char *)imalloc(strlen(Nome_define)+1,"Memoria non sufficiente per il define\n");
            strcpy(Tavola_define[act_def].Keyword,Nome_define);   //copia il nome del define
            Tavola_define[act_def].Keyword[strlen(Nome_define)]='\0';
          }

          if (!Skip())
            Messaggio(ERR,"Fine file prematura");

          pos=ftell(Fileparse);
          Blocco=Get_token();
          if (
                 (Blocco!= COLORE_TOKEN) && (Blocco!= MATERIALE_TOKEN)  &&
                 (Blocco!= FINISH_TOKEN) && (Blocco!= NORMALE_TOKEN)  &&
                 (Blocco!= OGGETTO_TOKEN) && (Blocco!= PATTERN_TOKEN)  &&
                 (Blocco!= UNIONE_TOKEN) && (Blocco!= INTERSEZIONE_TOKEN)  &&
                 (Blocco!= DIFFERENZA_TOKEN) && (Blocco!= FUSIONE_TOKEN)  &&
                 (Blocco!= COLORMAP_TOKEN) && (Blocco!= CAMERA_TOKEN) &&
                 (Blocco!= LUCE_TOKEN) && (Blocco!= PATTERN_MAP_TOKEN) &&
                 (Blocco!= NORMAL_MAP_TOKEN) && (Blocco != SLOPE_MAP_TOKEN ) &&
                 (Blocco!= TRASFORMAZIONE_TOKEN)

             )          // puo' essere un float un vettore o un colore
          {
            fseek(Fileparse, pos , SEEK_SET);

            j=Parse_string_or_color(Datacolor2,Appo);
            switch (j)
            {
              case 1 :
                   Tavola_define[act_def].Tipo=DFLOAT;
                   Datadbl=(DBL *)imalloc(sizeof(DBL),"Memoria non sufficiente per il define\n");
                   *Datadbl=Datacolor2[R];
                   Tavola_define[act_def].Data=(void *)Datadbl;
              break;
              case 2 :
              case 3 :
              case 4 :
              case 5 :
                 Tavola_define[act_def].Tipo=DCOLOR;
                 Datacolor=(Tipocolore *)imalloc(sizeof(Tipocolore),"Memoria non sufficiente per il define\n");
                 for (i=0;i<j;i++)
                   (*Datacolor)[i]=Datacolor2[i];
                 for (i=j;i<5;i++)
                   (*Datacolor)[i]=0.0;
                 Tavola_define[act_def].Data=(void *)Datacolor;
              break;
            }
            if (j<0)
            {
               Tavola_define[act_def].Tipo=DSTRING;
               Datastring=(char *)imalloc(strlen(Appo)*sizeof(char),"Memoria non sufficiente per il define\n");
               strcpy(Datastring,Appo);
               Tavola_define[act_def].Data=(void *)Datastring;
            }
          }
          else       // e' un'altra cosa
          {
            switch(Blocco)
            {
              case COLORE_TOKEN :
                  Tavola_define[act_def].Tipo=DCOLOR;
                  Datacolor=(Tipocolore *)imalloc(sizeof(Tipocolore),"Memoria non sufficiente per il colore\n");
                  Parse_colore((*Datacolor));
                  Tavola_define[act_def].Data=(void *)Datacolor;
              break;
              case MATERIALE_TOKEN :
                  Tavola_define[act_def].Tipo=DMATERIAL;
                  Datatile=NULL;
                  Parse_material(Datatile);
                  Tavola_define[act_def].Data=(void *)Datatile;
              break;
              case PATTERN_TOKEN :
                  Tavola_define[act_def].Tipo=DPATTERN;
                  Datapatt=NULL;
                  Parse_pattern(Datapatt);
                  Tavola_define[act_def].Data=(void *)Datapatt;
              break;
              case FINISH_TOKEN :
                  Tavola_define[act_def].Tipo=DFINISH;
                  Datafin=NULL;
                  Parse_finish(Datafin);
                  Tavola_define[act_def].Data=(void *)Datafin;
              break;
              case NORMALE_TOKEN :
                  Tavola_define[act_def].Tipo=DBUMP;
                  Databump=NULL;
                  Parse_normal(Databump);
                  Tavola_define[act_def].Data=(void *)Databump;
              break;
              case OGGETTO_TOKEN :
                  Tavola_define[act_def].Tipo=DOGG;
                  Dataprim=NULL;
                  Parse_oggetto(Dataprim);
                  Tavola_define[act_def].Data=(void *)Dataprim;
              break;
              case UNIONE_TOKEN :
                  Tavola_define[act_def].Tipo=DCSG;
                  Dataprim=NULL;
                  Parse_CSG(Dataprim,CSG_UN);
                  Tavola_define[act_def].Data=(void *)Dataprim;
              break;
              case INTERSEZIONE_TOKEN :
                  Tavola_define[act_def].Tipo=DCSG;
                  Dataprim=NULL;
                  Parse_CSG(Dataprim,CSG_IN);
                  Tavola_define[act_def].Data=(void *)Dataprim;
              break;
              case DIFFERENZA_TOKEN :
                  Tavola_define[act_def].Tipo=DCSG;
                  Dataprim=NULL;
                  Parse_CSG(Dataprim,CSG_DI);
                  Tavola_define[act_def].Data=(void *)Dataprim;
              break;
              case FUSIONE_TOKEN :
                  Tavola_define[act_def].Tipo=DCSG;
                  Dataprim=NULL;
                  Parse_CSG(Dataprim,CSG_FU);
                  Tavola_define[act_def].Data=(void *)Dataprim;
              break;
              case COLORMAP_TOKEN :
                  Tavola_define[act_def].Tipo=DCOLOR_MAP;
                  Datamap=NULL;
                  Tavola_define[act_def].user=Parse_colormap(Datamap);
                  Tavola_define[act_def].Data=(void *)Datamap;
              break;
              case CAMERA_TOKEN :
                  Tavola_define[act_def].Tipo=DCAMERA;
                  Datacamera=NULL;
                  Init_camera(Datacamera);
                  Parse_camera(Datacamera);
                  Tavola_define[act_def].Data=(void *)Datacamera;
              break;
              case LUCE_TOKEN :
                  Tavola_define[act_def].Tipo=DLIGHT;
                  Dataluce=NULL;
                  Parse_luce(Dataluce);
                  Tavola_define[act_def].Data=(void *)Dataluce;
              break;
              case PATTERN_MAP_TOKEN :
                  Tavola_define[act_def].Tipo=DPATTERN_MAP;
                  Datamap=NULL;
                  Tavola_define[act_def].user=Parse_pattern_map(Datamap);
                  Tavola_define[act_def].Data=(void *)Datamap;
              break;
              case SLOPE_MAP_TOKEN :
                  Tavola_define[act_def].Tipo=DSLOPE_MAP;
                  Datamap=NULL;
                  Tavola_define[act_def].user=Parse_slopemap(Datamap);
                  Tavola_define[act_def].Data=(void *)Datamap;
              break;
              case NORMAL_MAP_TOKEN :
                  Tavola_define[act_def].Tipo=DNORMAL_MAP;
                  Datamap=NULL;
                  Tavola_define[act_def].user=Parse_normal_map(Datamap);
                  Tavola_define[act_def].Data=(void *)Datamap;
              break;
              case TRASFORMAZIONE_TOKEN :
                  Tavola_define[act_def].Tipo=DTRANSFORM;
                  Datatrasf=NULL;
                  Trasf_init(Datatrasf);
                  Parse_transform(Datatrasf);
                  Tavola_define[act_def].Data=(void *)Datatrasf;
              break;

              default :
                Messaggio(ERR,"%s non puo essere definito",Key_stringa);
              break;
            }
          }
          continue;
        break;  // Fine #DEFINE

        default :
          Directive(Blocco);
          continue;
        break;
      }
    break; // Fine CANCELLETTO

    default  : break;
  }
  Key_stringa[0]=Ch;
  i=1;

  while (!(
          (Ch==' ') ||
          (Ch=='\n') ||
          (Ch=='\t') ||
          (Ch=='}') ||
          (Ch=='{') ||
          (Ch=='"') ||
          (Ch=='[') ||
          (Ch==']') ||
          (Ch=='<') ||
          (Ch=='>') ||
          (Ch=='#') ||
          (Ch=='(') ||
          (Ch==')') ||
          (Ch=='=')
        ))
  {
    Ch = fgetc(Fileparse);
    Key_stringa[i]=Ch;
    i++;
  }
  Back(Ch);

  if (i==1)
  {
    Key_stringa[1]='\0';
    Ch = fgetc(Fileparse);
  }
  else
  {
    Key_stringa[i-1]='\0';
  }

  Ris=(Tipoassociazioni *)bsearch(Key_stringa,Tabella,Max_token+1,sizeof(Tipoassociazioni),bscomp);
  if ( Ris==NULL)
    return (CHECK_DEFINE_TOKEN);
  else
    return(Ris->Token);
  }
}

int Check_define(char *s)
{
int i;
boolean trovato;

  trovato=FALSE;
  i=0;

  while ((!trovato) && (i<ind_def))
  {
    if (strcmp(s,Tavola_define[i].Keyword)==0)
    {
      trovato=TRUE;
    }
    else
     i++;
  }
  if (trovato)
    return i;
  else
    return -1;
}

int Exist_define(char *Nome,int &num)
{
int i;
boolean trovato;

  trovato=FALSE;
  i=0;
  while ((!trovato) && (i<ind_def))
  {
    if (strcmp(Nome,Tavola_define[i].Keyword)==0)
    {
      trovato=TRUE;
    }
    else
     i++;
  }
  if (trovato)
  {
    num=i;
    return TRUE;
  }
  else
    return FALSE;
}


char *Parse_expr(int &i)
{
char Ch;

  Key_stringa[0]='\0';
  if (!Skip()) Messaggio(ERR,"Fine file prematura");

  while (i<1023)
  {
    Ch = fgetc(Fileparse);
    if ((Ch=='\n') || (Ch=='\t'))
    {
      Back(Ch);
      break;
    }
    Key_stringa[i]=Ch;
    i++;
  }
  Key_stringa[i]='\0';

  return Key_stringa;
}


char *Parse_string()
{
char Appo[1024];
int i,j;
Vettore vec;
DBL val;

  i=j=0;
  strcpy(Appo,Parse_expr(j));
  if (Calcola(Appo,val,vec,Key_stringa,i)>0)
  {
    strcpy(Key_stringa,Appo);
    Messaggio(ERR,"Non posso convertire in una stringa :",Key_stringa);
  }
#ifdef FSEEK1
  fseek(Fileparse, i-j , SEEK_CUR);
#else
  fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif
  return Key_stringa;
}


int Parse_string_or_color(Tipocolore Col_vect,char *s)
{
char Appo[1024];
DBL val;
Tipocolore vec;
int i,j,ret;

  i=j=0;
  strcpy(Appo,Parse_expr(j));
  ret=Calcola(Appo,val,vec,s,i);
  switch (ret)
  {
      case 1 :
        Col_vect[R]=val;
        Col_vect[G]=val;
        Col_vect[B]=val;
        Col_vect[F]=0.0;
        Col_vect[T]=0.0;
      break;
      case 2:
        Col_vect[R]=vec[X];
        Col_vect[G]=vec[Y];
        Col_vect[B]=0.0;
        Col_vect[F]=0.0;
        Col_vect[T]=0.0;
      break;
      case 3:
        Col_vect[R]=vec[X];
        Col_vect[G]=vec[Y];
        Col_vect[B]=vec[Z];
        Col_vect[F]=0.0;
        Col_vect[T]=0.0;
      break;
      case 4:
        Col_vect[R]=vec[X];
        Col_vect[G]=vec[Y];
        Col_vect[B]=vec[Z];
        Col_vect[F]=vec[W];
        Col_vect[T]=0.0;
      break;
      case 5:
        Col_vect[R]=vec[R];
        Col_vect[G]=vec[G];
        Col_vect[B]=vec[B];
        Col_vect[F]=vec[F];
        Col_vect[T]=vec[T];
        if (vec[T]>1)
          Messaggio(ERR,"sting_or_color trasmit %f",vec[T]);
      break;
   }
#ifdef FSEEK1
   fseek(Fileparse, i-j , SEEK_CUR);
#else
   fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif
  return ret;
}


DBL Parse_float()
{
char Appo[1024],s[1024];
DBL val;
Tipocolore vec;
int i,j,ret;

  i=j=0;
  strcpy(Appo,Parse_expr(j));
  ret=Calcola(Appo,val,vec,s,i);
  if (ret==1)
  {
#ifdef FSEEK1
   fseek(Fileparse, i-j , SEEK_CUR);
#else
   fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif
    return val;
  }
  if (ret>1)
  {
#ifdef FSEEK1
   fseek(Fileparse, i-j , SEEK_CUR);
#else
   fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif
    return vec[X];
  }
  if (ret<0)
    Messaggio(ERR,"Non posso convertire in uno scalare :",Key_stringa);
  return 0;
}


void Parse_vector2d(Vettore Vector)
{
char Appo[1024],s[1024];
DBL val;
Tipocolore vec;
int i,j,ret;

  i=j=0;
  strcpy(Appo,Parse_expr(j));
  ret=Calcola(Appo,val,vec,s,i);
  if (ret==1)
  {
    Vector[X]=val;
    Vector[Y]=val;
  }
  if (ret>1)
  {
    Vector[X]=vec[X];
    Vector[Y]=vec[Y];
  }
  if (ret<0)
    Messaggio(ERR,"Non posso convertire in vettore 2D :",Key_stringa);

#ifdef FSEEK1
   fseek(Fileparse, i-j , SEEK_CUR);
#else
   fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif
  return;
}

void Parse_vector(Vettore Vector)
{
char Appo[1024],s[1024];
DBL val;
Tipocolore vec;
int i,j,ret;

  i=j=0;
  strcpy(Appo,Parse_expr(j));
  ret=Calcola(Appo,val,vec,s,i);
  if (ret<0)
   Messaggio(ERR,"Non posso convertire in un vettore :",Key_stringa);
  switch(ret)
    {
      case 1 :
        Vector[X]=val;
        Vector[Y]=val;
        Vector[Z]=val;
      break;
      case 2:
        Vector[X]=vec[X];
        Vector[Y]=vec[Y];
        Vector[Z]=0.0;
      break;
      case 3:
      case 4:
      case 5:
        Vector[X]=vec[X];
        Vector[Y]=vec[Y];
        Vector[Z]=vec[Z];
      break;
   }
#ifdef FSEEK1
   fseek(Fileparse, i-j , SEEK_CUR);
#else
   fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif
}


void Parse_vector4d(Vettore4d Vector)
{
char Appo[1024],s[1024];
DBL val;
Tipocolore vec;
int i,j,ret;

  i=j=0;
  strcpy(Appo,Parse_expr(j));
  ret=Calcola(Appo,val,vec,s,i);
  if (ret<0)
   Messaggio(ERR,"Non posso convertire in un vettore 4D :",Key_stringa);
  switch(ret)
    {
      case 1 :
        Vector[X]=val;
        Vector[Y]=val;
        Vector[Z]=val;
        Vector[W]=1.0;
      break;
      case 2:
        Vector[X]=vec[X];
        Vector[Y]=vec[Y];
        Vector[Z]=0.0;
        Vector[W]=1.0;
      break;
      case 3:
        Vector[X]=vec[X];
        Vector[Y]=vec[Y];
        Vector[Z]=vec[Z];
        Vector[W]=1.0;
      break;
      case 4:
      case 5:
        Vector[X]=vec[X];
        Vector[Y]=vec[Y];
        Vector[Z]=vec[Z];
        Vector[W]=vec[W];
      break;
    }
   fseek(Fileparse, i-j-1 , SEEK_CUR);
}


int Parse_colore(Tipocolore Col_vect)
{
char Appo[1024],s[1024];
DBL val;
Tipocolore vec;
int i,j,ret;

  i=j=0;
  strcpy(Appo,Parse_expr(j));
  ret=Calcola(Appo,val,vec,s,i);
  if (ret<0)
   Messaggio(ERR,"Non posso convertire in un colore :",Key_stringa);
  switch (ret)
    {
      case 1 :
        Col_vect[R]=val;
        Col_vect[G]=val;
        Col_vect[B]=val;
        Col_vect[F]=0.0;
        Col_vect[T]=0.0;
      break;
      case 2:
        Col_vect[R]=vec[X];
        Col_vect[G]=vec[Y];
        Col_vect[B]=0.0;
        Col_vect[F]=0.0;
        Col_vect[T]=0.0;
      break;
      case 3:
        Col_vect[R]=vec[X];
        Col_vect[G]=vec[Y];
        Col_vect[B]=vec[Z];
        Col_vect[F]=0.0;
        Col_vect[T]=0.0;
      break;
      case 4:
        Col_vect[R]=vec[X];
        Col_vect[G]=vec[Y];
        Col_vect[B]=vec[Z];
        Col_vect[F]=vec[W];
        Col_vect[T]=0.0;
      break;
      case 5:
        Col_vect[R]=vec[R];
        Col_vect[G]=vec[G];
        Col_vect[B]=vec[B];
        Col_vect[F]=vec[F];
        Col_vect[T]=vec[T];
        if (vec[T]>1)
          Messaggio(ERR,"color trasmit %f",vec[T]);
      break;
   }
#ifdef FSEEK1
   fseek(Fileparse, i-j , SEEK_CUR);
#else
   fseek(Fileparse, i-j-1 , SEEK_CUR);
#endif
   return ret;
}


void Parse_knots(DBL *kv,int n)
{
int i;
char Ch;

  if (!Skip()) Messaggio(ERR,"Fine file prematura");
  Ch = fgetc(Fileparse);
  if (Ch!='[') Messaggio(ERR,"Trovato %s invece di [",&Ch);

  for (i=0; i<n-1 ; i++)
  {
    kv[i]=Parse_float();
    if (!Skip()) Messaggio(ERR,"Fine file prematura");
    Ch = fgetc(Fileparse);
    if (Ch!=',') Messaggio(ERR,"Trovato %s invece di ,",&Ch);
  }
  kv[n-1]=Parse_float();

  if (!Skip()) Messaggio(ERR,"Fine file prematura");
  Ch = fgetc(Fileparse);
   if (Ch!=']') Messaggio(ERR,"Trovato %s invece di ]",&Ch);
}


void Parse_transform(Punttrasf Tra)
{
Tipotoken Blocco;
int Exit_flag;
Vettore Vet;
Trasformazione Tmp;
int i;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        Componi_trasf(*Tra,*Tra,Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        Componi_trasf(*Tra,*Tra,Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        Componi_trasf(*Tra,*Tra,Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        Componi_trasf(*Tra,*Tra,Tmp);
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
            case DTRANSFORM :
              Componi_trasf(*Tra,*Tra,*((Punttrasf)(Tavola_define[i].Data)));
            break;
            default :
              Messaggio(ERR,"Non posso convertire %s in una luce",Key_stringa);
            break;
          }
        }
      break;

      default :
        Messaggio(ERR,"Attendevo una } ho trovato invece %s",Key_stringa);
      break;
    }
  }
}

void Parse_matrix(Trasformazione &Tra)
{
Tipotoken Blocco;
int Exit_flag;
int i;
int j;
char Ch;

  if (!Skip())
    Messaggio(ERR,"Fine file prematura");
  Ch = fgetc(Fileparse);
  if (Ch!='<')
    Messaggio(ERR,"Trovato %s invece di <",&Ch);

  for (i=0; i<3 ; i++)
  {
    for (j=0; j<3 ; j++)
    {
      if (!Skip())
        Messaggio(ERR,"Fine file prematura");

      Tra.Dir.Mat[i][j]=Parse_float();

      if (!Skip())
        Messaggio(ERR,"Fine file prematura");
      Ch = fgetc(Fileparse);
      if (Ch!=',')
        Messaggio(ERR,"Trovato %s invece di ,",&Ch);
    }
  }

  for (i=0; i<3; i++)
  {
    if (!Skip())
      Messaggio(ERR,"Fine file prematura");

    Tra.Dir.Trasl[i]=Parse_float();

    if (!Skip())
      Messaggio(ERR,"Fine file prematura");

    if (i!=2)
    {
      Ch = fgetc(Fileparse);
      if (Ch!=',')
        Messaggio(ERR,"Trovato %s invece di ,",&Ch);
    }
  }

  Ch = fgetc(Fileparse);
  if (Ch!='>')
    Messaggio(ERR,"Trovato %s invece di >",&Ch);
}



int Cerca_path(char *nome)
{
char tmp[1024];
char path[_MAX_PATH],drive[_MAX_DRIVE],dir[_MAX_DIR],fname[_MAX_FNAME],ext[_MAX_EXT];
int i;

  if ( (access(nome,F_OK) ) != -1 )
    return TRUE;

  strcpy(path,nome);
  _splitpath(path,drive,dir,fname,ext);

  if (drive[0]!=0)
  {
    if ( (access(nome,F_OK) ) != -1 )
      return TRUE;
    else
      return FALSE;
  }
  else
  {
    for (i=0; i<ind_path; i++)
    {
      tmp[0]='\0';
      sprintf(tmp,"%s\%s",Tavola_path[i].path,dir);
      _makepath(path,drive,tmp,fname,ext);
      if ( (access(path,F_OK) ) != -1 )
      {
        strcpy(nome,path);
        return TRUE;
      }
    }
    return FALSE;
  }
  return FALSE;
}


// INIZIO PARSE_LIGHT

void Init_luce(Tipofonte &F_luce)
{
  F_luce->Posizione[X]=-4.0;
  F_luce->Posizione[Y]=4.0;
  F_luce->Posizione[Z]=2.0;
  F_luce->Colore[R]=1.0;
  F_luce->Colore[G]=1.0;
  F_luce->Colore[B]=1.0;
  F_luce->Intensita=1.0;
  F_luce->Attenuazione=0.0;
  F_luce->Raggio=0.5;
  F_luce->Spot_centro[X]=0.0;
  F_luce->Spot_centro[Y]=1.0;
  F_luce->Spot_centro[Z]=5.0;
  F_luce->assex[X]=1.0;
  F_luce->assex[Y]=0.0;
  F_luce->assex[Z]=0.0;
  F_luce->assey[X]=0.0;
  F_luce->assey[Y]=0.0;
  F_luce->assey[Z]=1.0;
  F_luce->Apertura=30.0/180.0*PI;
  F_luce->Falloff=45.0/180.0*PI;
  F_luce->Vel_falloff=1.0;
  F_luce->Scatter=FALSE;
  F_luce->L_trasf=NULL;
  F_luce->Cache_object=NULL;
  F_luce->Tipo=OMNI;
  F_luce->flags=0;
}


void Copy_luce(Tipofonte dest,Tipofonte src)
{
  *dest=*src;
  dest->L_trasf=NULL;
  if (src->L_trasf!=NULL)
  {
    Trasf_init(dest->L_trasf);
    Componi_trasf(*(dest->L_trasf),*(dest->L_trasf),*(src->L_trasf));
  }
}

void Parse_luce(Tipofonte &Luci)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Tipofonte F_luce;
int i;
Vettore Vet;
Trasformazione Tmp;

  PARSE

  F_luce = (Luce *)imalloc(sizeof(Luce),"Memoria non sufficiente per allocare la Luce\n");
  Init_luce(F_luce);

  Graffa_aperta=FALSE;
  Exit_flag=FALSE;

  Blocco=Get_token();
  switch(Blocco)
  {
    case GRAFFA_APERTA_TOKEN :
      Graffa_aperta=TRUE;
      F_luce->Tipo=OMNI;
    break;
    case SPOT_TOKEN :
      F_luce->Tipo=SPOT;
    break;
    case ESTESA_TOKEN :
      F_luce->Tipo=ESTESA;
    break;
    case AREA_TOKEN :
      F_luce->Tipo=AREA;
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
      case POSIZIONE_TOKEN : Parse_vector(F_luce->Posizione);  break;
      case COLORE_TOKEN : Parse_colore(F_luce->Colore);  break;
      case INTENSITA_TOKEN : F_luce->Intensita=Parse_float(); break;
      case ATTENUAZIONE_TOKEN : F_luce->Attenuazione=Parse_float(); break;
      case PUNTA_A_TOKEN :  Parse_vector(F_luce->Spot_centro);  break;
      case RAGGIO_TOKEN :  F_luce->Raggio=Parse_float(); break;
      case APERTURA_TOKEN :  F_luce->Apertura=(Parse_float())/180*PI;  break;
      case FALLOFF_TOKEN :  F_luce->Falloff=(Parse_float())/180*PI;  break;
      case VELOCITA_FALLOFF_TOKEN :  F_luce->Vel_falloff=Parse_float(); break;
      case LATI_TOKEN :  Parse_vector(F_luce->assex); Parse_vector(F_luce->assey); break;
      case SCATTER_TOKEN : F_luce->Scatter=TRUE; break;
      case NO_SHADOW_TOKEN : F_luce->flags |=NO_CAST_SHADOW; break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        if (F_luce->L_trasf==NULL)
          Trasf_init(F_luce->L_trasf);
        Componi_trasf(*(F_luce->L_trasf),*(F_luce->L_trasf),Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        if (F_luce->L_trasf==NULL)
          Trasf_init(F_luce->L_trasf);
        Componi_trasf(*(F_luce->L_trasf),*(F_luce->L_trasf),Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        if (F_luce->L_trasf==NULL)
          Trasf_init(F_luce->L_trasf);
        Componi_trasf(*(F_luce->L_trasf),*(F_luce->L_trasf),Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        if (F_luce->L_trasf==NULL)
          Trasf_init(F_luce->L_trasf);
        Componi_trasf(*(F_luce->L_trasf),*(F_luce->L_trasf),Tmp);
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
                if (F_luce->L_trasf==NULL)
                  Trasf_init(F_luce->L_trasf);
                Componi_trasf(*(F_luce->L_trasf),*(F_luce->L_trasf),*((Punttrasf)(Tavola_define[i].Data)));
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
            case DLIGHT :
              Copy_luce(F_luce, ((Tipofonte)(Tavola_define[i].Data)) );
            break;
            default :
              Messaggio(ERR,"Non posso convertire %s in una luce",Key_stringa);
            break;
          }
        }
      break;

      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }
  F_luce->Next_luce=Luci;
  Luci=F_luce;
  PARSE
}

// FINE PARSE_LIGHT


// INIZIO PARSE_MONDO

void Init_world()
{
  World = (Mondo *)imalloc(sizeof(Mondo),"Memoria non sufficiente per allocare la struttura mondo\n");

  World->Qualita=9;
  strcpy(World->Nome_file,"OUT.TGA");
  World->Out_type=TGA_OUT;
  World->Diffuse_color[R]=1.0;
  World->Diffuse_color[G]=1.0;
  World->Diffuse_color[B]=1.0;
  World->Ambient_sampling=FALSE;

  World->Colore_sfondo[R]=0.0;
  World->Colore_sfondo[G]=0.6;//0.0
  World->Colore_sfondo[B]=0.6;//0.0

  World->Back_text=NULL;
  World->Atmosf_IOR=1.0;
  World->Fog[R]=0.6;
  World->Fog[G]=0.6;
  World->Fog[B]=0.6;
  World->Fog_dist=2.0;
  World->Fog_present=FALSE;

  World->Mist[R]=0.7;
  World->Mist[G]=0.7;
  World->Mist[B]=0.7;
  World->Mist_dist=0.1;
  World->Mist_start=1.0;
  World->Mist_turbulence=0.0;
  World->Mist_step=20;
  World->Mist_present=FALSE;
  World->Mist_trasf=NULL;

  World->Scatter=NULL;

  World->Arcobaleno=NULL;

  World->Cache_obj=NULL;
  World->Primitive=NULL;
  World->Unbounded=NULL;
  World->Luci=NULL;
  World->Arcobaleno=NULL;
  World->Opt=GRID;

  World->Wgrid = (Grid *)imalloc(sizeof(Grid),"Memoria non sufficiente per allocare la World Grid\n");

  World->Wgrid->Min[X]=
  World->Wgrid->Max[X]=
  World->Wgrid->Min[Y]=
  World->Wgrid->Max[Y]=
  World->Wgrid->Min[Z]=
  World->Wgrid->Max[Z]=0.0;
  World->Wgrid->Nx=
  World->Wgrid->Ny=
  World->Wgrid->Nz=10;

  World->Nsamp=1;
  World->Smooth=0;
  World->Contrasto[R]=0.004;
  World->Contrasto[G]=0.004;
  World->Contrasto[B]=0.004;
  World->Adaptive=FALSE;
  World->Maxrecur=8;
  World->Cutoff=0.004;
  World->usetree=FALSE;

}

void Parse_tipo_Opt()
{
Tipotoken Blocco;

  if (!Skip()) Messaggio(ERR,"Fine file prematura");
  Blocco=Get_token();
  switch(Blocco)
  {
    case BF_TOKEN     : World->Opt=BF; break;
    case GRID_TOKEN   : World->Opt=GRID; break;
    case BSP_TOKEN    : World->Opt=BSP; break;
    case OCTREE_TOKEN : World->Opt=OCTREE; break;
    default           :
      Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
    break;
  }
}


void Parse_nebbia()
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;

  World->Fog_present=TRUE;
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
      case COLORE_TOKEN   : Parse_colore(World->Fog);  break;
      case DISTANZA_TOKEN : World->Fog_dist=Parse_float(); break;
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

void Parse_foschia()
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;

  World->Mist_present=TRUE;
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
      case COLORE_TOKEN    : Parse_colore(World->Mist);  break;
      case TURBOLENZA_TOKEN : World->Mist_turbulence=Parse_float();  break;
      case PARAMETRI_TOKEN : World->Mist_start=Parse_float();
                         World->Mist_dist=Parse_float();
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
}


void Init_arcobaleno()
{
DBL ind;
mapval val;

  World->Arcobaleno = (Punt_arcobaleno) imalloc(sizeof(Arcobaleno_struct),"Memoria non sufficiente per allocare la struttura arcobaleno\n");

  World->Arcobaleno->Distanza=25;
  World->Arcobaleno->Apertura=cos(70.0/180*PI);
  World->Arcobaleno->Falloff=cos(90.0/180*PI);
  World->Arcobaleno->Ang_min=cos(40.0/180*PI);
  World->Arcobaleno->Ang_max=cos(45.0/180*PI);

  World->Arcobaleno->numcmap=4;
  World->Arcobaleno->Colormap = (Puntmap)imalloc(4*sizeof(Tipomap),"Memoria non sufficiente per allocare la Mappa dei colori\n");
  ind=40.0;
  setcolor(val.col,0.0,1.0,1.0,0.5,0.0);
  Insert_map(World->Arcobaleno->Colormap[0],ind,val,COLOR_MAP);
  ind=41.666;
  setcolor(val.col,1.0,1.0,0.0,0.5,0.0);
  Insert_map(World->Arcobaleno->Colormap[1],ind,val,COLOR_MAP);
  ind=43.333;
  setcolor(val.col,1.0,0.0,1.0,0.5,0.0);
  Insert_map(World->Arcobaleno->Colormap[2],ind,val,COLOR_MAP);
  ind=45.0;
  setcolor(val.col,0.0,1.0,1.0,0.5,0.0);
  Insert_map(World->Arcobaleno->Colormap[3],ind,val,COLOR_MAP);

  World->Arcobaleno->Sun_dir[X]=0;
  World->Arcobaleno->Sun_dir[Y]=-0.5;
  World->Arcobaleno->Sun_dir[Z]=1;
  Normalizza(World->Arcobaleno->Sun_dir);
}


static void Parse_arcobaleno()
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;

  Init_arcobaleno();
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
      case DISTANZA_TOKEN : World->Arcobaleno->Distanza=Parse_float();  break;
      case APERTURA_TOKEN : World->Arcobaleno->Apertura=cos(Parse_float()/180*PI);  break;
      case FALLOFF_TOKEN : World->Arcobaleno->Falloff=cos(Parse_float()/180*PI);  break;
      case ANGOLI_TOKEN :  World->Arcobaleno->Ang_max=cos(Parse_float()/180*PI);
                           World->Arcobaleno->Ang_min=cos(Parse_float()/180*PI);
                           Ordina(World->Arcobaleno->Ang_max,World->Arcobaleno->Ang_min);
                           break;
      case COLORMAP_TOKEN  : World->Arcobaleno->numcmap=Parse_colormap(World->Arcobaleno->Colormap);
                              break;
      case DIREZIONE_SOLE_TOKEN : Parse_vector(World->Arcobaleno->Sun_dir);
                                  Mulvet(World->Arcobaleno->Sun_dir,-1,World->Arcobaleno->Sun_dir);
                                  Normalizza(World->Arcobaleno->Sun_dir);
                                  break;
      case TRASPARENZA_TOKEN : World->Arcobaleno->Trasparenza=Parse_float();  break;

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


void Init_scatter()
{
  World->Scatter = (Punt_scatter) imalloc(sizeof(Scatter_struct),"Memoria non sufficiente per allocare la struttura scatter\n");

  World->Scatter->Turbulence=0.0;
  World->Scatter->Distance=0.0;
  World->Scatter->Trasf=NULL;
  World->Scatter->nstep=20;
  World->Scatter->Max_level=0;
  World->Scatter->Jitter=0.0;
  World->Scatter->Soglia=0.1;
}

void Parse_scatter()
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
int i;

  Init_scatter();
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
      case TURBOLENZA_TOKEN : World->Scatter->Turbulence=Parse_float();  break;
      case DISTANZA_TOKEN : World->Scatter->Distance=Parse_float(); break;
      case SAMPLE_TOKEN : World->Scatter->nstep=(int)Parse_float(); break;
      case JITTER_TOKEN : World->Scatter->Jitter=Parse_float();  break;
      case ADAPTIVE_TOKEN :
        World->Scatter->Max_level=(int)Parse_float();
        World->Scatter->Soglia=Parse_float();
      break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        if (World->Scatter->Trasf==NULL)
          Trasf_init(World->Scatter->Trasf);
        Componi_trasf(*(World->Scatter->Trasf),*(World->Scatter->Trasf),Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        if (World->Scatter->Trasf==NULL)
          Trasf_init(World->Scatter->Trasf);
        Componi_trasf(*(World->Scatter->Trasf),*(World->Scatter->Trasf),Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        if (World->Scatter->Trasf==NULL)
          Trasf_init(World->Scatter->Trasf);
        Componi_trasf(*(World->Scatter->Trasf),*(World->Scatter->Trasf),Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        if (World->Scatter->Trasf==NULL)
          Trasf_init(World->Scatter->Trasf);
        Componi_trasf(*(World->Scatter->Trasf),*(World->Scatter->Trasf),Tmp);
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
                if (World->Scatter->Trasf==NULL) Trasf_init(World->Scatter->Trasf);
                  Componi_trasf(*(World->Scatter->Trasf),*(World->Scatter->Trasf),*((Punttrasf)(Tavola_define[i].Data)));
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
}


void Parse_mondo()
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;

  PARSE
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
      case ARCOBALENO_TOKEN :
        Parse_arcobaleno();
      break;
      case SCATTER_TOKEN :
        Parse_scatter();
      break;
      case LUCE_DIFFUSA_TOKEN : Parse_colore(World->Diffuse_color);  break;
      case IDR_TOKEN : World->Atmosf_IOR=Parse_float(); break;
      case NEBBIA_TOKEN : Parse_nebbia(); break;
      case FOSCHIA_TOKEN : Parse_foschia();  break;
      case COLORE_SFONDO_TOKEN : Parse_colore(World->Colore_sfondo); break;
      case MAT_SFONDO_TOKEN :
        Parse_material(World->Back_text);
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
  PARSE
}

// FINE PARSE_MONDO


// INIZIO PARSE_CAMERA

void Init_camera(Puntoss &O)
{
  O = (Osservatore *) imalloc(sizeof(Osservatore),"Memoria non sufficiente per allocare la struttura osservatore\n");

  O->Larg_schermo=160;
  O->Alt_schermo=120;

  O->Xiniz=1;
  O->Yiniz=1;
  O->Xfin=10000;
  O->Yfin=10000;
  O->Posizione[X]=0.0;
  O->Posizione[Y]=0.0;
  O->Posizione[Z]=-5.0;
  O->Target[X]=0.0;
  O->Target[Y]=0.0;
  O->Target[Z]=0.0;
  O->Up[X]=0.0;
  O->Up[Y]=1.0;
  O->Up[Z]=0.0;
  O->Lung_foc=-1.0;
  O->Apertura=-1.0;
  O->Blur=FALSE;
  O->fov=45.0/180.0*PI;
  O->aspetto=1.33;
  O->Tilt_ang=0.0/180.0*PI;
  O->Renderer=RAY;
  O->Camera_trasf=NULL;
  O->tipo=PERSPECTIVE;
}


void Copy_camera(Puntoss dest,Puntoss src)
{
  *dest=*src;
  dest->Camera_trasf=NULL;
  if (src->Camera_trasf!=NULL)
  {
    Trasf_init(dest->Camera_trasf);
    Componi_trasf(*(dest->Camera_trasf),*(dest->Camera_trasf),*(src->Camera_trasf));
  }
}


void Parse_camera(Puntoss &O)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Trasformazione Tmp;
Vettore Vet;
int i;

  PARSE
  O->Larg_schermo=Oss->Larg_schermo;
  O->Alt_schermo=Oss->Alt_schermo;

  Graffa_aperta=FALSE;
  Exit_flag=FALSE;

  Blocco=Get_token();
  switch(Blocco)
  {
    case GRAFFA_APERTA_TOKEN :
      Graffa_aperta=TRUE;
      O->tipo=PERSPECTIVE;
    break;
    case ORTHOGRAFIC_TOKEN :
      O->tipo=ORTHOGRAFIC;
    break;
    case PANORAMIC_TOKEN :
      O->tipo=PANORAMIC;
    break;
    case FISHEYE_TOKEN :
      O->tipo=FISHEYE;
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
      case POSIZIONE_TOKEN : Parse_vector(O->Posizione); break;
      case PUNTA_A_TOKEN : Parse_vector(O->Target); break;
      case UP_TOKEN : Parse_vector(O->Up); break;
      case ANGOLO_DI_VISTA_TOKEN : O->fov=(Parse_float())/180*PI; break;
      case DISTANZA_FOCALE_TOKEN : O->Blur=TRUE; O->Lung_foc=Parse_float(); break;
      case APERTURA_TOKEN : O->Blur=TRUE; O->Apertura=Parse_float(); break;
      case ASPETTO_TOKEN : O->aspetto=Parse_float(); break;
      case TILT_TOKEN : O->Tilt_ang=(Parse_float())/180*PI; break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        if (O->Camera_trasf==NULL)
          Trasf_init(O->Camera_trasf);
        Componi_trasf(*(O->Camera_trasf),*(O->Camera_trasf),Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        if (O->Camera_trasf==NULL)
          Trasf_init(O->Camera_trasf);
        Componi_trasf(*(O->Camera_trasf),*(O->Camera_trasf),Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        if (O->Camera_trasf==NULL)
          Trasf_init(O->Camera_trasf);
        Componi_trasf(*(O->Camera_trasf),*(O->Camera_trasf),Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        if (O->Camera_trasf==NULL)
          Trasf_init(O->Camera_trasf);
        Componi_trasf(*(O->Camera_trasf),*(O->Camera_trasf),Tmp);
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
                if (O->Camera_trasf==NULL)
                  Trasf_init(O->Camera_trasf);
                Componi_trasf(*(O->Camera_trasf),*(O->Camera_trasf),*((Punttrasf)(Tavola_define[i].Data)));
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
            case DCAMERA :
              Copy_camera(O,(Puntoss)(Tavola_define[i].Data));
            break;

            default :
              Messaggio(ERR,"Non posso convertire %s in una camera",Key_stringa);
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

// FINE PARSE_CAMERA

// INIZIO PRIMITIVA

void Alloc_primitiva(Tipoprimitiva &Prim)
{
  Prim = (Primitiva *) imalloc(sizeof(Primitiva),"Memoria non sufficiente per allocare la primitiva\n");
}

void Init_primitiva(Tipoprimitiva &Prim)
{
  Prim->Prim_trasf=NULL;
  Prim->flags=0;

  Prim->Default_text=FALSE;
  Prim->Quick_color[R]=1.0;
  Prim->Quick_color[G]=1.0;
  Prim->Quick_color[B]=1.0;
  Prim->Clip=NULL;
  Prim->Texture=NULL;
  Prim->counter=0;
  Prim->Clip_int=NULL;
}

void Copy_primitiva(Tipoprimitiva dest,Tipoprimitiva src); //e' la definizione

void Copy_primitive_CSG(Tipoprimitiva &dest,Tipoprimitiva src)
{
Tipoprimitiva src_scan,dest_scan,lastscan;

  dest->Def.Def_CSG = (CSG_prim *) imalloc(sizeof(CSG_prim),"Memoria non sufficiente per allocare la CSG\n");

  dest->Def.Def_CSG->Operazione=src->Def.Def_CSG->Operazione;

  src_scan=src->Def.Def_CSG->Primitive;
  Alloc_primitiva(dest_scan);
  Init_primitiva(dest_scan);
  Copy_primitiva(dest_scan,src_scan);
  dest->Def.Def_CSG->Primitive=dest_scan;

  lastscan=dest_scan;
  src_scan=src_scan->Prossima_prim;
  while(src_scan!=NULL)
  {
    Alloc_primitiva(dest_scan);
    Init_primitiva(dest_scan);
    Copy_primitiva(dest_scan,src_scan);
    lastscan->Prossima_prim=dest_scan;
    lastscan=dest_scan;
    src_scan=src_scan->Prossima_prim;
  }
}


void Copy_primitiva(Tipoprimitiva dest,Tipoprimitiva src)
{
Tipoprimitiva src_scan,dest_scan,lastscan;

  *dest=*src;
  dest->Prossima_prim=NULL;

  dest->Prim_trasf=NULL;
  if (src->Prim_trasf!=NULL)
  {
    Trasf_init(dest->Prim_trasf);
    Componi_trasf(*(dest->Prim_trasf),*(dest->Prim_trasf),*(src->Prim_trasf));
  }

  if (src->Texture!=NULL)
  {
    dest->Texture=NULL;
    Alloc_material(dest->Texture);
    Copy_tile(dest->Texture,src->Texture);
  }

  dest->Clip=NULL;
  if (src->Clip!=NULL)
  {
    src_scan=src->Clip;
    Alloc_primitiva(dest_scan);
    Init_primitiva(dest_scan);
    Copy_primitiva(dest_scan,src_scan);
    dest->Clip=dest_scan;

    lastscan=dest_scan;
    src_scan=src_scan->Prossima_prim;
    while(src_scan!=NULL)
    {
      Alloc_primitiva(dest_scan);
      Init_primitiva(dest_scan);
      Copy_primitiva(dest_scan,src_scan);
      lastscan->Prossima_prim=dest_scan;
      lastscan=dest_scan;
      src_scan=src_scan->Prossima_prim;
    }
  }

  if (src->Tipo==CSG)
    Copy_primitive_CSG(dest,src);
}


#define OGGCHECK  if (Ogg) Messaggio(ERR,"E' gia presente una definizione di oggetto"); \
                  else Ogg=TRUE;


void Parse_Clip(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
boolean Ogg;
Tipoprimitiva New_prim;
Trasformazione Tmp;
Vettore Vet;
int i;

  PARSE
  Alloc_primitiva(New_prim);
  Init_primitiva(New_prim);
  New_prim->Prossima_prim=NULL;
  Graffa_aperta=FALSE;
  Exit_flag=FALSE;
  Ogg=FALSE;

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
        case DOGG :
          OGGCHECK
          Copy_primitiva(New_prim,(Tipoprimitiva)(Tavola_define[i].Data));
        break;

        case DCSG :
          OGGCHECK
          Copy_primitiva(New_prim,(Tipoprimitiva)(Tavola_define[i].Data));
        break;

        default :
          Messaggio(ERR,"Non posso convertire %s in un oggetto",Key_stringa);
        break;
      }
    }
  }
  else
    Unget_token();


  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case SFERA_TOKEN : OGGCHECK Parse_sfera(New_prim); break;
      case PIANO_TOKEN : OGGCHECK Parse_piano(New_prim); break;
      case TUBO_TOKEN : OGGCHECK Parse_tubo(New_prim);  break;
      case CONO_TOKEN : OGGCHECK Parse_cono(New_prim);  break;
      case BOX_TOKEN :  OGGCHECK Parse_box(New_prim);  break;
      case QUADRICA_TOKEN : OGGCHECK Parse_quadrica(New_prim);  break;
      case TORO_TOKEN :  OGGCHECK Parse_toro(New_prim);  break;
      case HF_TOKEN :  OGGCHECK Parse_hf(New_prim);  break;
      case BLOB_TOKEN :  OGGCHECK Parse_blob(New_prim);  break;

      case UNIONE_TOKEN : OGGCHECK Parse_CSG(New_prim,CSG_UN); break;
      case INTERSEZIONE_TOKEN : OGGCHECK Parse_CSG(New_prim,CSG_IN); break;
      case DIFFERENZA_TOKEN : OGGCHECK Parse_CSG(New_prim,CSG_DI); break;
      case FUSIONE_TOKEN : OGGCHECK Parse_CSG(New_prim,CSG_FU); break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Unget_token();
        Exit_flag=TRUE;
      break;
    }
  }

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        Add_trasf_to_Prim(New_prim,Tmp);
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
                Add_trasf_to_Prim(New_prim,*((Punttrasf)(Tavola_define[i].Data)));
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
    }
  }

  if (!Ogg) Messaggio(ERR,"Deve essere presente almeno un oggetto nel clipped_by");

  Prim->Intersezioni=Intersezioni_Clip;

  Prim->Clip=New_prim;

  PARSE

}

void Parse_obj_modifier(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Exit_flag;
Trasformazione Tmp;
Vettore Vet;
int i;

  Prim->Clip_int=Prim->Intersezioni;
  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case NO_BLOCKING_TOKEN : Prim->flags |=NO_BLOCKING; break;
      case NO_SHADOW_TOKEN : Prim->flags |=NO_SHADOW; break;
      case NO_OPT_TOKEN : Prim->flags |=NO_OPT; break;
      case INVERTITA_TOKEN : Prim->flags |=INVERTITA; break;

      case COLORE_TOKEN : Parse_colore(Prim->Quick_color); break;

      case MATERIALE_TOKEN :
        Parse_material(Prim->Texture);
      break;

      case MATERIAL_MAP_TOKEN :
        Parse_tile(Prim->Texture);
      break;

      case CLIPPED_BY_TOKEN :
        Parse_Clip(Prim);
      break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        Add_trasf_to_Prim(Prim,Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        Add_trasf_to_Prim(Prim,Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        Add_trasf_to_Prim(Prim,Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        Add_trasf_to_Prim(Prim,Tmp);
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
                Add_trasf_to_Prim(Prim,*((Punttrasf)(Tavola_define[i].Data)));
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

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Unget_token();
        Exit_flag=TRUE;
      break;
    }
  }
}



void Parse_oggetto(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
boolean Ogg;
Tipoprimitiva New_prim;
Trasformazione Tmp;
Vettore Vet;
int i;

  PARSE
  Alloc_primitiva(New_prim);
  Init_primitiva(New_prim);
  Graffa_aperta=FALSE;
  Exit_flag=FALSE;
  Ogg=FALSE;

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
        case DOGG :
          OGGCHECK
          Copy_primitiva(New_prim,(Tipoprimitiva)(Tavola_define[i].Data));
        break;
        case DCSG :
          OGGCHECK
          Copy_primitiva(New_prim,(Tipoprimitiva)(Tavola_define[i].Data));
        break;

        default :
          Messaggio(ERR,"Non posso convertire %s in un oggetto",Key_stringa);
        break;
      }
    }
  }
  else
    Unget_token();

  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case SFERA_TOKEN : OGGCHECK  Parse_sfera(New_prim);  break;
      case PIANO_TOKEN : OGGCHECK  Parse_piano(New_prim);  break;
      case TUBO_TOKEN :  OGGCHECK  Parse_tubo(New_prim);  break;
      case CONO_TOKEN :  OGGCHECK  Parse_cono(New_prim);  break;
      case BOX_TOKEN :  OGGCHECK  Parse_box(New_prim);  break;
      case QUADRICA_TOKEN : OGGCHECK Parse_quadrica(New_prim);  break;
      case TORO_TOKEN :  OGGCHECK Parse_toro(New_prim);  break;
      case DISCO_TOKEN :  OGGCHECK Parse_disco(New_prim);  break;
      case TRIANGOLO_TOKEN :  OGGCHECK Parse_triangolo(New_prim);  break;
      case TRIANGOLO_PHONG_TOKEN :  OGGCHECK Parse_triangolo_phong(New_prim);  break;
      case POLIGONO_TOKEN :  OGGCHECK Parse_poligono(New_prim);  break;
      case NURBS_TOKEN :  OGGCHECK Parse_nurbs(New_prim);  break;
      case SURF_REV_TOKEN :  OGGCHECK Parse_surf_rev(New_prim);  break;
      case LIN_EXT_TOKEN :  OGGCHECK Parse_lin_extrusion(New_prim);  break;
      case HF_TOKEN :  OGGCHECK Parse_hf(New_prim);  break;
      case BLOB_TOKEN :  OGGCHECK Parse_blob(New_prim);  break;
      case BEZIER_PATCH_TOKEN :  OGGCHECK Parse_Bezier_patch(New_prim);  break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      default :
        Unget_token();
        Exit_flag=TRUE;
      break;
    }
  }

  /* MODIFICATORI */
  New_prim->Clip_int=New_prim->Intersezioni;

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case MATERIALE_TOKEN :
        Parse_material(New_prim->Texture);
      break;

      case MATERIAL_MAP_TOKEN :
        Parse_tile(New_prim->Texture);
      break;

      case CLIPPED_BY_TOKEN :
        Parse_Clip(New_prim);
      break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        Add_trasf_to_Prim(New_prim,Tmp);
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
                Add_trasf_to_Prim(New_prim,*((Punttrasf)(Tavola_define[i].Data)));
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


  if (!Ogg) Messaggio(ERR,"Deve essere presente almeno una definizione geometrica nell'oggetto");

  New_prim->Prossima_prim=Prim;
  Prim=New_prim;

  PARSE

}


void Parse_CSG(Tipoprimitiva &Prim,Tipooperazione Op)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
boolean Ogg,Lay_trov;
Tipoprimitiva New_prim,Ogg_prim;
Trasformazione Tmp;
Vettore Vet;
int i;

  PARSE

  Alloc_primitiva(New_prim);
  Init_primitiva(New_prim);

  Lay_trov=FALSE;
  Graffa_aperta=FALSE;
  Exit_flag=FALSE;
  Ogg=FALSE;
  New_prim->Tipo=CSG;

  New_prim->Def.Def_CSG = (CSG_prim *) imalloc(sizeof(CSG_prim),"Memoria non sufficiente per allocare la CSG\n");
  New_prim->Def.Def_CSG->Operazione=Op;
  New_prim->Def.Def_CSG->Primitive=NULL;

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case OGGETTO_TOKEN :
        Parse_oggetto(New_prim->Def.Def_CSG->Primitive);
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;

      case SFERA_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_sfera(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;

      case PIANO_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_piano(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case TUBO_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_tubo(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case CONO_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_cono(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case BOX_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_box(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case QUADRICA_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_quadrica(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case TORO_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_toro(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case DISCO_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_disco(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case TRIANGOLO_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_triangolo(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case TRIANGOLO_PHONG_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_triangolo_phong(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case POLIGONO_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_poligono(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case NURBS_TOKEN :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_nurbs(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case SURF_REV_TOKEN  :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_surf_rev(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;

      case LIN_EXT_TOKEN  :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_lin_extrusion(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;

      case HF_TOKEN  :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_hf(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;

      case BLOB_TOKEN  :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_blob(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;

      case BEZIER_PATCH_TOKEN  :
        Alloc_primitiva(Ogg_prim);
        Init_primitiva(Ogg_prim);
        Parse_Bezier_patch(Ogg_prim);
        Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
        New_prim->Def.Def_CSG->Primitive=Ogg_prim;
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;

      case UNIONE_TOKEN :
        Parse_CSG(New_prim->Def.Def_CSG->Primitive,CSG_UN);
        if ( (Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case INTERSEZIONE_TOKEN :
        Parse_CSG(New_prim->Def.Def_CSG->Primitive,CSG_IN);
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case DIFFERENZA_TOKEN :
        Parse_CSG(New_prim->Def.Def_CSG->Primitive,CSG_DI);
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;
      case FUSIONE_TOKEN :
        Parse_CSG(New_prim->Def.Def_CSG->Primitive,CSG_FU);
        if ((Op==CSG_DI) && (Ogg))
        {
          New_prim->Def.Def_CSG->Operazione=CSG_IN;
          if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
            New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
          else
            New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
        }
        Ogg=TRUE;
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      case CHECK_DEFINE_TOKEN :
        if ( (i=Check_define(Key_stringa)) == -1 )
        {
          Unget_token();
          Exit_flag=TRUE;
        }
        else
        {
          switch(Tavola_define[i].Tipo)
          {
            case DOGG :
              Ogg_prim = (Primitiva *) imalloc(sizeof(Primitiva),"Memoria non sufficiente per allocare la primitiva\n");
              Copy_primitiva(Ogg_prim,(Tipoprimitiva)(Tavola_define[i].Data));
              Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
              New_prim->Def.Def_CSG->Primitive=Ogg_prim;
              if ((Op==CSG_DI) && (Ogg))
              {
                New_prim->Def.Def_CSG->Operazione=CSG_IN;
                if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
                  New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
                else
                  New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
              }
              Ogg=TRUE;
            break;
            case DCSG :
              Ogg_prim = (Primitiva *) imalloc(sizeof(Primitiva),"Memoria non sufficiente per allocare la primitiva\n");
              Copy_primitiva(Ogg_prim,(Tipoprimitiva)(Tavola_define[i].Data));
              Ogg_prim->Prossima_prim=New_prim->Def.Def_CSG->Primitive;
              New_prim->Def.Def_CSG->Primitive=Ogg_prim;
              if ((Op==CSG_DI) && (Ogg))
              {
                New_prim->Def.Def_CSG->Operazione=CSG_IN;
                if (!(New_prim->Def.Def_CSG->Primitive->flags&INVERTITA))
                  New_prim->Def.Def_CSG->Primitive->flags |= INVERTITA;
                else
                  New_prim->Def.Def_CSG->Primitive->flags &= ~INVERTITA;
              }
              Ogg=TRUE;
            break;

            default :
              Messaggio(ERR,"Non posso convertire %s in un oggetto",Key_stringa);
            break;
          }
        }
      break;

      default :
        Unget_token();
        Exit_flag=TRUE;
      break;
    }
  }

  /* MODIFICATORI */

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case MATERIALE_TOKEN :
        Parse_material(New_prim->Texture);
      break;

      case MATERIAL_MAP_TOKEN :
        Parse_tile(New_prim->Texture);
      break;

      case SCALA_TOKEN :
        Parse_vector(Vet);
        Componi_scala(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case TRASLAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_traslazione(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case ROTAZIONE_TOKEN :
        Parse_vector(Vet);
        Componi_rotazione(Tmp,Vet);
        Add_trasf_to_Prim(New_prim,Tmp);
      break;

      case MATRIX_TOKEN :
        Parse_matrix(Tmp);
        Componi_matrix(Tmp);
        Add_trasf_to_Prim(New_prim,Tmp);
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
                Add_trasf_to_Prim(New_prim,*((Punttrasf)(Tavola_define[i].Data)));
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

      case CLIPPED_BY_TOKEN :
        Parse_Clip(New_prim);
      break;

      case FINE_FILE_TOKEN :
        Messaggio(ERR,"Fine file prematura");
      break;

      case GRAFFA_CHIUSA_TOKEN :
        Exit_flag=TRUE;
      break;

      default:
        Messaggio(ERR,"Attendevo una parentesi } ma ho trovato %s",Key_stringa);
      break;
    }
  }

  if (!Ogg) Messaggio(ERR,"Deve essere presente almeno un oggetto nella CSG");

  New_prim->Prossima_prim=Prim;
  Prim=New_prim;

  PARSE
}



void Sub_parse()
{
Tipotoken Blocco;
boolean Exit_flag;
Tipoprimitiva New_prim;
char *Fil_buff;
FILE *Loc;
char Appo[1024],Appo1[1024];
int Locdim,i,LocOldnum;
Punttile Datatile;

  if ( (Fileparse=fopen(File_parse,"rt") ) == NULL)
  {
    printf("Non trovo il file  : %s\n",File_parse);
    exit(EXIT_FAILURE);
  }

  filedim=filelength(Fileparse);
  Oldnum=0;

  if ((Fil_buff = (char *) malloc(10000*sizeof(char)) ) == NULL)
  {
    printf("Memoria insufficiente per allocare il buffer del file %s\n",File_parse);
    exit(EXIT_FAILURE);
  }
  if (setvbuf(Fileparse,Fil_buff,_IOFBF,10000*sizeof(char)) != 0)
  {
    printf("Non posso settare il buffer per il file %s\n",File_parse);
    exit(EXIT_FAILURE);
  }

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    PARSE
    Blocco=Get_token();
    switch(Blocco)
    {
      case CANCELLETTO_TOKEN :
        Blocco=Get_token();
        switch(Blocco)
        {
          case INCLUDE_TOKEN :
            strcpy(Appo1,File_parse);
            Loc=Fileparse;
            Locdim=filedim;
            LocOldnum=Oldnum;

            strcpy(Appo,Parse_string());
            if (Cerca_path(Appo)==TRUE)
            {
              strcpy(File_parse,Appo);
              Sub_parse();
            }
            else
            {
              strcpy(File_parse,Appo1);
              Messaggio(ERR,"Non trovo il file %s.",Appo);
            }

            Oldnum=LocOldnum;
            filedim=Locdim;
            Fileparse=Loc;
            strcpy(File_parse,Appo1);
          break; // Fine #INCLUDE

          default :
            Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
          break;
        }     // Fine CANCELLETTO
      break;


      case MONDO_TOKEN : Parse_mondo(); break;
      case COLORE_SFONDO_TOKEN : Parse_colore(World->Colore_sfondo); break;
      case CAMERA_TOKEN : Parse_camera(Oss); break;

      case LUCE_TOKEN :  Parse_luce(World->Luci); break;

      case MATERIALE_TOKEN :       //Materiale di default
        Parse_material(Datatile);
        Default_text=Datatile;
      break;

      case OGGETTO_TOKEN :
        Parse_oggetto(World->Primitive);
        //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case SFERA_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_sfera(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case PIANO_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_piano(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case TUBO_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_tubo(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case CONO_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_cono(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case BOX_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_box(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case QUADRICA_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_quadrica(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case TORO_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_toro(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case DISCO_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_disco(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
        //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case TRIANGOLO_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_triangolo(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case TRIANGOLO_PHONG_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_triangolo_phong(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
        break;

      case POLIGONO_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_poligono(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case NURBS_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_nurbs(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
        //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case SURF_REV_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_surf_rev(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case LIN_EXT_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_lin_extrusion(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case HF_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_hf(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
        //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case BLOB_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_blob(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case BEZIER_PATCH_TOKEN :
        Alloc_primitiva(New_prim);
        Init_primitiva(New_prim);
        Parse_Bezier_patch(New_prim);
        New_prim->Prossima_prim=World->Primitive;
        World->Primitive=New_prim;
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case UNIONE_TOKEN :
        Parse_CSG(World->Primitive,CSG_UN);
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case INTERSEZIONE_TOKEN :
        Parse_CSG(World->Primitive,CSG_IN);
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case DIFFERENZA_TOKEN :
        Parse_CSG(World->Primitive,CSG_DI);
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case FUSIONE_TOKEN :
        Parse_CSG(World->Primitive,CSG_FU);
         //aggiungi il materiale di default se c'e bisogno
        if (World->Primitive->Texture==NULL)
          Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
        else
          Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
      break;

      case FINE_FILE_TOKEN : Exit_flag=TRUE; break;
      case CHECK_DEFINE_TOKEN :
        if ( (i=Check_define(Key_stringa)) == -1 )
          Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
        else
        {
          switch(Tavola_define[i].Tipo)
          {
            case DOGG :
              Alloc_primitiva(New_prim);
              Copy_primitiva(New_prim,(Tipoprimitiva)(Tavola_define[i].Data));
              New_prim->Prossima_prim=World->Primitive;
              World->Primitive=New_prim;
               //aggiungi il materiale di default se c'e bisogno
              if (World->Primitive->Texture==NULL)
                Link_mat_to_Prim(World->Primitive,Default_text,TRUE);
              else
                Link_mat_to_Prim(World->Primitive,World->Primitive->Texture,FALSE);
            break;
            default :
              Messaggio(ERR,"Non posso convertire %s in un oggetto",Key_stringa);
            break;
          }
        }
      break;
      default :
        Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
      break;
    }
  }

  free(Fil_buff);
  fclose(Fileparse);
}


void Parse_file()
{
  State=PARSING;

  ind_def=0;
  ind_dir=-1;
  parsepos=0;
  num_rand=0;
  rand_gen=NULL;
  //inizializzo Mondo e osservatore con i valori di default
  printf("\n");


  //Inizializzo i default
  Default_text = (Punttile)imalloc(sizeof(Tile),"Memoria non sufficiente per allocare la texture di default\n");
  Default_text->Tipo=NOTILE;
  Default_text->Tilepattern=NULL;
  Default_text->Tiles=NULL;
  Default_text->Bump=NULL;
  Alloc_finish(Default_text->Finish);
  Init_finish(Default_text->Finish);
  Alloc_pattern(Default_text->Pattern);
  Init_pattern(Default_text->Pattern);

  Sub_parse();

  State=OTHER;
  printf("\rParsing....  Completato.                       \n");
}

extern Tipocolore  ambval;           /* global ambient component */
extern DBL  ambacc;          /* ambient accuracy */
extern int  ambres;             /* ambient resolution */
extern int  ambdiv;             /* number of divisions for calculation */
extern int  ambssamp;           /* number of super-samples */
extern int  ambounce;           /* number of ambient bounces */


void Parse_file_ini()
{
Tipotoken Blocco;
boolean Exit_flag;
Tipocolore Clip;
char locfile[1024],Appo[1024];
Vettore Dim;
int oldMax_token;
Tipoassociazioni *oldTab;

  strcpy(locfile,File_parse);
  strcpy(File_parse,File_ini);

  oldMax_token=Max_token;
  Max_token=Max_ini_token;

  oldTab=Tabella;
  Tabella=Tab_ini;

  if ( (access(File_parse,F_OK) ) != -1 )
  {

    if ( (Fileparse=fopen(File_parse,"rt") ) == NULL)
    {
      printf("\nNon posso aprire il file %s",File_parse);
      exit(EXIT_FAILURE);
    }

    Exit_flag=FALSE;
    while (!Exit_flag)
    {
      Blocco=Get_token();
      switch(Blocco)
      {
        case QUALITA_TOKEN : World->Qualita=(int)(Parse_float()); break;
        case SAMPLE_TOKEN :
          World->Nsamp=(int)(Parse_float());
          if (World->Nsamp<1)
            World->Nsamp=1;
        break;

        case AMBIENTE_TOKEN :
          ambounce=(int)Parse_float();
          ambres=(int)Parse_float();
          ambacc=Parse_float();
          ambdiv=(int)Parse_float();
          ambssamp=(int)Parse_float();
          World->Ambient_sampling=TRUE;
        break;

        case SMOOTH_TOKEN :
          World->Smooth=1;
        break;
        case OTTIMIZZAZIONE_TOKEN :
          Parse_tipo_Opt();
        break;
        case GRID_TOKEN :
          Parse_vector(Dim);
          World->Wgrid->Nx=(int)Dim[X];
          World->Wgrid->Ny=(int)Dim[Y];
          World->Wgrid->Nz=(int)Dim[Z];
        break;
        case CUTOFF_TOKEN : World->Cutoff=Parse_float(); break;
        case MAXRECUR_TOKEN : World->Maxrecur=(int)Parse_float();  break;
        case SOGLIA_TOKEN : Parse_colore(World->Contrasto); break;
        case ADAPTIVE_TOKEN : World->Adaptive=TRUE;  break;

        case X_RIS_TOKEN :
          Oss->Larg_schermo=(int)(Parse_float());
          Oss->Xfin=Oss->Larg_schermo;
        break;

        case Y_RIS_TOKEN :
          Oss->Alt_schermo=(int)(Parse_float());
          Oss->Yfin=Oss->Alt_schermo;
        break;

        case CLIP_TOKEN :
          Parse_colore(Clip);
          Oss->Xiniz=(int)(Clip[R]);
          Oss->Yiniz=(int)(Clip[G]);
          Oss->Xfin=(int)(Clip[B]);
          Oss->Yfin=(int)(Clip[F]);
        break;

        case LIBRARY_TOKEN :
          if (ind_path<MAX_PATH)
          {
            strcpy(Appo,Parse_keyword());
            Tavola_path[ind_path].path=(char *)imalloc(strlen(Appo),"Memoria non sufficiente per allocare la tavola degli include\n");
            strcpy(Tavola_path[ind_path].path,Appo);
            ind_path++;
           }
        break;

        case SHUTTER_TOKEN :
          Shutter_speed=Parse_float();
        break;

        case FRAMES_TOKEN :
          Start_frame=(int)(Parse_float());
          End_frame=(int)(Parse_float());
          if (Start_frame<End_frame)
            Animation=TRUE;
        break;

        case FRAME_LENGTH_TOKEN :
          Frame_length=Parse_float();
        break;

        case START_TIME_TOKEN :
          Start_time=Parse_float();
        break;

        case FILTER_TOKEN :
          Blocco=Get_token();
          switch(Blocco)
          {
            case BOX_TOKEN :
              World->Filter_type=BOX_FILTER;
            break;

            case GAUSS_TOKEN :
              World->Filter_type=GAUSS_FILTER;
            break;

            default;
              Messaggio(ERR,"Tipo di filtro non conosciuto : %s",Key_stringa);
            break;
          }
        break;

        case FINE_FILE_TOKEN : Exit_flag=TRUE; break;

        default :
          Messaggio(ERR,"%s non e' una parola chiave conosciuta",Key_stringa);
        break;
      }
    }
    fclose(Fileparse);
  }

  Tabella=oldTab;

  Max_token=oldMax_token;

  strcpy(File_parse,locfile);
}


