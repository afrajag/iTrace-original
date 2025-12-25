#include "tipi.h"
#include "vettori.h"
#include "itrproto.h"

extern Tipodefine Tavola_define[MAX_DEFINE];
extern int ind_def;
extern int Start_frame,End_frame;
extern long int Num_frame;
extern DBL Time;
extern boolean Motion_blur;

char *St;
char *Ct;
extern unsigned long int *rand_gen;
extern int num_rand;

int Espressione(DBL &Valore,Tipocolore Vec,char *s,int &i);
int Fattore(DBL &Valore,Tipocolore Vec,char *s,int &i);
int Termine(DBL &Valore,Tipocolore Vec,char *s,int &i);
void Skip_blank(int &i);
int Vettore_costante(Tipocolore Vec,int &i);
int Stringa_costante(char *s,int &i);
void Costante(DBL &Valore, int &i);
int Controlla(DBL &Valore,Tipocolore Vec,char *s,int &i);

DBL Per(DBL a, int b)
{
DBL r=1.0;

  if (b >= 0)
  {
    for ( ; b-- >0; r*=a);
    return(r);
  }
  else
  {
    for ( ; b++ <0; r/=a);
    return(r);
  }
}

DBL Istrue(DBL a)
{
  if (fabs(a)<1.0e-8) return 0;
  return 1;
}

DBL Not(DBL a)
{
  if (Istrue(a)==1) return 0;
  return 1;
}

int expr_seed(unsigned long int s)
{
  rand_gen = (unsigned long int *)realloc(rand_gen,num_rand+1*sizeof(unsigned long int));
  if (rand_gen==NULL)
    Messaggio(ERR,"Memoria non sufficiente per allocare i generatori random");

  rand_gen[num_rand]=s;
  num_rand++;
  return (num_rand-1);
}


DBL expr_rand(int c)
{
  if (c>=num_rand)
    Messaggio(ERR,"Generatore random numero %d non inizializzato.",c);

  rand_gen[c] = rand_gen[c] << 13 ^ rand_gen[c];

  rand_gen[c] = rand_gen[c]*(rand_gen[c]*rand_gen[c]*15731L+789221L)+1376312589L;

  return (( rand_gen[c] & 0XFFFFFFFFUL) /(DBL) 0XFFFFFFFFUL);
}

void Skip_blank(int &i)
{
  while (St[i]==' ') i++;
}

int Calcola(char espr[],DBL &Valore,Tipocolore Vec,char *s,int &i)
{
  St=espr;
  return Espressione(Valore,Vec,s,i);
}


int Espressione(DBL &Valore,Tipocolore Vec,char *s,int &i)
{
DBL Operandodestro;
Tipocolore Vecdestro;
int sinistro,destro,j;
char Operatore;

  Skip_blank(i);
  sinistro=1;
  if ((St[i]=='+') || (St[i]=='-') || (St[i]=='!'))
  {
    Operatore=St[i];
    i++;
  }
  else Operatore='+';

  sinistro=Fattore(Valore,Vec,s,i);

  if (sinistro<0)
    return sinistro;

  if (sinistro==1)
  {
    if (Operatore=='-') Valore=-Valore;
    if (Operatore=='!') Valore=Not(Valore);
  }
  else
  {
    if (Operatore=='-')
    {
      for (j=0; j<sinistro; j++)
        Vec[j]=-Vec[j];
    }
    if (Operatore=='!')
      Messaggio(ERR,"L'operazione di negazione di un vettore non e' possibile : %s",&St[0]);
  }

  Skip_blank(i);
  while ((St[i]=='+') || (St[i]=='-'))
  {
    if (sinistro<0)
      Messaggio(ERR,"L'operazione su una stringa non e' possibile : %s",&St[0]);

    if (sinistro==1)
    {
      Operatore=St[i];
      i++;
      destro=Fattore(Operandodestro,Vecdestro,s,i);

      if (destro<0)
        Messaggio(ERR,"L'operazione su una stringa non e' possibile : %s",&St[0]);

      if (destro==1)
      {
        if (Operatore=='+')
          Valore+=Operandodestro;
        else
          Valore-=Operandodestro;
      }
      else
      {
        sinistro=destro;
        if (Operatore=='+')
        {
          for (j=0; j<sinistro; j++)
            Vec[j]=Valore+Vecdestro[j];
        }
        else
        {
          for (j=0; j<sinistro; j++)
            Vec[j]=Valore-Vecdestro[j];
        }
      }
    }
    else
    {
      Operatore=St[i];
      i++;
      destro=Fattore(Operandodestro,Vecdestro,s,i);

      if (destro<0)
        Messaggio(ERR,"L'operazione su una stringa non e' possibile : %s",&St[0]);

      if (destro==1)
      {
        if (Operatore=='+')
        {
          for (j=0; j<sinistro; j++)
            Vec[j]=Vec[j]+Valore;
        }
        else
        {
          for (j=0; j<sinistro; j++)
            Vec[j]=Vec[j]-Valore;
        }
      }
      else
      {
        sinistro=MAX(sinistro,destro);
        if (Operatore=='+')
        {
          for (j=0; j<sinistro; j++)
            Vec[j]=Vec[j]+Vecdestro[j];
        }
        else
        {
          for (j=0; j<sinistro; j++)
            Vec[j]=Vec[j]-Vecdestro[j];
        }
      }
    }
    Skip_blank(i);
  }
  return (sinistro);
}

int Fattore(DBL &Valore,Tipocolore Vec,char *s,int &i)
{
DBL Operandodestro;
Tipocolore Vecdestro;
int sinistro,destro;
char Operatore;
int a;

  //sinistro=1;
  sinistro=Termine(Valore,Vec,s,i);

  if (sinistro<0)
    return sinistro;

  Skip_blank(i);
  while((St[i]=='*') || (St[i]=='/'))
  {
    if ((St[i]=='/') && (St[i+1]=='/'))
      break;
    if ((St[i]=='/') && (St[i+1]=='*'))
      break;

    if (sinistro<0)
      Messaggio(ERR,"L'operazione su una stringa non e' possibile : %s",&St[0]);

    if (sinistro==1)  //sinistro Valore : scalare
    {
      Operatore=St[i];
      i++;
      destro=Termine(Operandodestro,Vecdestro,s,i);

      if (destro<0)
        Messaggio(ERR,"L'operazione su una stringa non e' possibile : %s",&St[0]);

      if (destro==1) //destro Operandodestro : scalare
      {
        if (Operatore=='*')
          Valore=Valore*Operandodestro;
        else
          if (Operandodestro!=0.0)
            Valore=Valore/Operandodestro;
          else Messaggio(ERR,"Divisione per zero nell'espressione %s",&St[0]);
      }
      else  // destro Vecdestro : vettore(2,3,4,5)
      {
        sinistro=destro;
        if (Operatore=='*')
        {
          for (a=0; a<sinistro; a++)
            Vec[a]=Valore*Vecdestro[a];
        }
        else
        {
          for (a=0; a<sinistro; a++)
          {
            if (Vecdestro[a]!=0.0)
              Vec[a]=Valore/Vecdestro[a];
            else Messaggio(ERR,"Divisione per zero nell'espressione %s",&St[0]);
          }
        }
      }
    }
    else
    {
      Operatore=St[i];
      i++;
      destro=Termine(Operandodestro,Vecdestro,s,i);

      if (destro<0)
        Messaggio(ERR,"L'operazione su una stringa non e' possibile : %s",&St[0]);

      if (destro==1)   // destro Operandodestro : scalare
      {
        if (Operatore=='*')
        {
          for (a=0; a<sinistro; a++)
            Vec[a]=Vec[a]*Operandodestro;
        }
        else
        {
          if (Operandodestro!=0.0)
          {
            for (a=0; a<sinistro; a++)
              Vec[a]=Vec[a]/Operandodestro;
          }
          else Messaggio(ERR,"Divisione per zero nell'espressione %s",&St[0]);
        }
      }
      else  // destro Vecdestro  : Vettore(2,3,4 o 5)
      {
        if (Operatore=='*')
        {
          sinistro=MAX(sinistro,destro);
          for (a=0; a<sinistro; a++)
            Vec[a]=Vec[a]*Vecdestro[a];
        }
        else
        {
          for (a=0; a<sinistro; a++)
          {
            sinistro=MIN(sinistro,destro);
            if (Vecdestro[a]!=0.0)
              Vec[a]=Vec[a]/Vecdestro[a];
            else Messaggio(ERR,"Divisione per zero nell'espressione %s",&St[0]);
          }
        }
      }
    }
    Skip_blank(i);
  }
  return sinistro;
}

int Termine(DBL &Valore,Tipocolore Vec,char *s,int &i)
{
int destro,sinistro,a,ret;
Tipocolore  vecs;
DBL vals;
char ss[1024];

  Skip_blank(i);
  if (St[i]=='(')
  {
    i++;
    destro=Espressione(Valore,Vec,s,i);
    ret=destro;

    Skip_blank(i);
    if (St[i]!=')')
    {

      if ((St[i]=='!') && (St[i+1]=='='))          //diverso
      {
        if (destro>1)
          Messaggio(ERR,"L'operando di sinistra di != puo essere solo uno scalare o una stringa : %s",&St[0]);

        i+=2;
        ss[0]='\0';
        sinistro=Espressione(vals,vecs,ss,i);
        if (sinistro==1)
        {
          if (destro!=1)
            Messaggio(ERR,"L'operazione != non e' possibile fra operandi di tipo diverso : %s",&St[0]);

          if (fabs(Valore-vals)>1.0e-8)
            Valore=1;
          else
            Valore=0;
        }
        else
        if (sinistro<0)
        {
          if (destro>0)
            Messaggio(ERR,"L'operazione != non e' possibile fra operandi di tipo diverso : %s",&St[0]);
          ret=1;
          if (strcmp(s,ss)==0)
            Valore=0;
          else
            Valore=1;
        }
        else
          Messaggio(ERR,"L'operando di destra di != puo essere solo uno scalare o una stringa : %s",&St[0]);
      }
      else

      if (St[i]=='=')                           //uguale
      {
        if (destro>1)
          Messaggio(ERR,"L'operando di sinistra di = puo essere solo uno scalare o una stringa : %s",&St[0]);

        i++;
        ss[0]='\0';
        sinistro=Espressione(vals,vecs,ss,i);

        if (sinistro==1)
        {
          if (destro!=1)
            Messaggio(ERR,"L'operazione = non e' possibile fra operandi di tipo diverso : %s",&St[0]);
          if (fabs(Valore-vals)>1.0e-8)
            Valore=0;
          else
            Valore=1;
        }
        else
        if (sinistro<0)
        {
          if (destro>0)
            Messaggio(ERR,"L'operazione = non e' possibile fra operandi di tipo diverso : %s",&St[0]);
          ret=1;
          if (strcmp(s,ss)==0)
            Valore=1;
          else
            Valore=0;
        }
        else
          Messaggio(ERR,"L'operando di destra di = puo essere solo uno scalare o una stringa : %s",&St[0]);
      }
      else

      if (St[i]=='>')
      {
        i++;
        if (St[i]=='=')             // maggiore o uguale
        {
          if (destro>1)
          Messaggio(ERR,"L'operando di sinistra di >= puo essere solo uno scalare o una stringa : %s",&St[0]);

          i++;
          ss[0]='\0';
          sinistro=Espressione(vals,vecs,ss,i);

          if (sinistro==1)
          {
            if (destro!=1)
              Messaggio(ERR,"L'operazione >= non e' possibile fra operandi di tipo diverso : %s",&St[0]);
            if ((Valore-vals)>-1.0e-8)
              Valore=1;
            else
              Valore=0;
          }
          else
          if (sinistro<0)
          {
            if (destro>0)
              Messaggio(ERR,"L'operazione >= non e' possibile fra operandi di tipo diverso : %s",&St[0]);
            ret=1;
            if (strcmp(s,ss)>=0)
              Valore=1;
            else
              Valore=0;
          }
          else
            Messaggio(ERR,"L'operando di destra di >= puo essere solo uno scalare o una stringa : %s",&St[0]);
        }
        else                       //maggiore
        {
          if (destro>1)
          Messaggio(ERR,"L'operando di sinistra di > puo essere solo uno scalare o una stringa : %s",&St[0]);

          ss[0]='\0';
          sinistro=Espressione(vals,vecs,ss,i);

          if (sinistro==1)
          {
            if (destro!=1)
              Messaggio(ERR,"L'operazione > non e' possibile fra operandi di tipo diverso : %s",&St[0]);
            if (Valore-vals>1.0e-8)
              Valore=1;
            else
              Valore=0;
          }
          else
          if (sinistro<0)
          {
            if (destro>0)
              Messaggio(ERR,"L'operazione > non e' possibile fra operandi di tipo diverso : %s",&St[0]);
            ret=1;
            if (strcmp(s,ss)>0)
              Valore=1;
            else
              Valore=0;
          }
          else
            Messaggio(ERR,"L'operando di destra di > puo essere solo uno scalare o una stringa : %s",&St[0]);
        }
      }
      else

      if (St[i]=='<')
      {
        i++;
        if (St[i]=='=')             // minore o uguale
        {
          if (destro>1)
          Messaggio(ERR,"L'operando di sinistra di <= puo essere solo uno scalare o una stringa : %s",&St[0]);

          i++;
          ss[0]='\0';
          sinistro=Espressione(vals,vecs,ss,i);

          if (sinistro==1)
          {
            if (destro!=1)
              Messaggio(ERR,"L'operazione <= non e' possibile fra operandi di tipo diverso : %s",&St[0]);
            if ((Valore-vals)<1.0e-8)
              Valore=1;
            else
              Valore=0;
          }
          else
          if (sinistro<0)
          {
            if (destro>0)
              Messaggio(ERR,"L'operazione <= non e' possibile fra operandi di tipo diverso : %s",&St[0]);
            ret=1;
            if (strcmp(s,ss)<=0)
              Valore=1;
            else
              Valore=0;
          }
          else
            Messaggio(ERR,"L'operando di destra di <= puo essere solo uno scalare o una stringa : %s",&St[0]);
        }
        else                       //minore
        {
          if (destro>1)
          Messaggio(ERR,"L'operando di sinistra di < puo essere solo uno scalare o una stringa : %s",&St[0]);

          ss[0]='\0';
          sinistro=Espressione(vals,vecs,ss,i);

          if (sinistro==1)
          {
            if (destro!=1)
              Messaggio(ERR,"L'operazione < non e' possibile fra operandi di tipo diverso : %s",&St[0]);
            if (Valore-vals<-1.0e-8)
              Valore=1;
            else
              Valore=0;
          }
          else
          if (sinistro<0)
          {
            if (destro>0)
              Messaggio(ERR,"L'operazione < non e' possibile fra operandi di tipo diverso : %s",&St[0]);
            ret=1;
            if (strcmp(s,ss)<0)
              Valore=1;
            else
              Valore=0;
          }
          else
            Messaggio(ERR,"L'operando di destra di < puo essere solo uno scalare o una stringa : %s",&St[0]);
        }
      }
      else

      if (St[i]=='&')
      {
        i++;
        sinistro=Espressione(vals,vecs,s,i);
        if (sinistro!=1)
          Messaggio(ERR,"L'operazione & e' possibile solo per gli scalari : %s",&St[0]);
        if ((Istrue(Valore)==1) && (Istrue(vals)==1))
          Valore=1;
        else
          Valore=0;
      }
      else
      if (St[i]=='|')
      {
        i++;
        sinistro=Espressione(vals,vecs,s,i);
        if (sinistro!=1)
          Messaggio(ERR,"L'operazione & e' possibile solo per gli scalari : %s",&St[0]);
        if ((Istrue(Valore)==1) || (Istrue(vals)==1))
          Valore=1;
        else
          Valore=0;
      }
      else

      if (St[i]=='?')
      {
        if (destro!=1)
          Messaggio(ERR,"La condizione dell'operatore ternario ( ? : ) deve essere uno scalare : %s",&St[0]);

        i++;
        if (Istrue(Valore)==1)
        {
          ret=sinistro=Espressione(vals,vecs,s,i);
          if (sinistro!=1)
          {
            for (a=0; a<sinistro; a++)
              Vec[a]=vecs[a];
          }
          else
            Valore=vals;

          if (St[i]==':')
          {
            i++;
            sinistro=Espressione(vals,vecs,ss,i); //scarta
          }
          else
            Messaggio(ERR,"Operatore : mancante : %s",&St[0]);
        }
        else
        {
          sinistro=Espressione(vals,vecs,ss,i); //scarta
          if (St[i]==':')
          {
            i++;
            ret=sinistro=Espressione(vals,vecs,s,i);
            if (sinistro!=1)
            {
              for (a=0; a<sinistro; a++)
                Vec[a]=vecs[a];
            }
            else
              Valore=vals;
          }
          else
            Messaggio(ERR,"Operatore : mancante : %s",&St[0]);
        }
      }
    }

    Skip_blank(i);
    if (St[i]!=')')
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    else
      i++;
    return ret;
  }
  else
  if ( isdigit(St[i]) || (St[i]=='.') )
  {
    Costante(Valore,i);
    return 1;
  }
  else
  if (St[i]=='<')
  {
    i++;
    destro=Vettore_costante(Vec,i);

    Skip_blank(i);

    if (St[i]!='>')
      Messaggio(ERR,"Parentesi <> non bilanciate nell'espressione %s",&St[0]);
    else
      i++;
    return destro;
  }
  else
  if (isalpha(St[i]))
    return Controlla(Valore,Vec,s,i);
  else
  if (St[i]=='"')
  {
    i++;

    s[0]='\0';
    destro=Stringa_costante(s,i);

    if (St[i]!='"')
      Messaggio(ERR,"Parentesi \"\" non bilanciate nell'espressione %s",&St[0]);
    else
      i++;
    return destro;
  }
  return 0;
}


int Vettore_costante(Tipocolore Vec,int &i)
{
int j,res,ret;
DBL Val;
Tipocolore Vett;
char ss[1024];

  ret=0;
  for (j=0;j<5; j++)
  {
    Skip_blank(i);
    res=Espressione(Val,Vett,ss,i);
    if (res<0)
      Messaggio(ERR,"Una componente del vettore e una stringa : ",&St[0]);
    switch (res)
    {
      case 1 :
        ret++;
        Vec[j]=Val;
      break;
      case 2 :
      case 3 :
      case 4 :
      case 5 :
        Vec[j]=Vett[X];
        ret++;
      break;
    }
    Skip_blank(i);
    if (St[i]=='>')
      return ret;
    if (St[i]!=',')
      Messaggio(ERR,", mancante nell'espressione %s",&St[0]);
    else
      i++;
  }
  return ret;
}


int Stringa_costante(char *s,int &i)
{
int j,Esci;
char Ch;

  j=0;
  Esci=FALSE;
  while (!Esci)
  {
    Ch=St[i];
    switch (Ch)
    {
      case '\\' :
        s[j]=Ch; i++; j++;
        Ch=St[i];
        switch(Ch)
        {
          case '\\' :
            i++;
          break;
          case 'n' :
            s[j-1]='\n'; i++;
          break;
          case 't' :
            s[j-1]='\t'; i++;
          break;
          case '"' :
            s[j-1]='"'; i++;
          break;
          default :
            s[j]=Ch; i++; j++;
          break;
        }
      break;
      case '"' :
        Esci=TRUE;
      break;
      default :
        s[j]=Ch; i++; j++;
      break;
    }
  }
  s[j]='\0';
  return (-j);
}

void Costante(DBL &Valore, int &i)
{
DBL Potenza;
char Operatore;

  Potenza=1.0;
  Valore=0.0;
  while( isdigit(St[i]) )
    Valore=Valore*10.0+St[i++]-'0';
  if (St[i]=='.')
  {
    i++;
    for( ; isdigit(St[i]); Potenza*=10.0) Valore=Valore*10.0+St[i++]-'0';
  }
  Valore/=Potenza;
  if ((St[i]=='E') || (St[i]=='e'))
  {
    i++;
    if ((St[i]=='+') || (St[i]=='-')) Operatore=St[i++];
    else Operatore='+';
    Potenza=0.0;
    while(isdigit(St[i])) Potenza=Potenza*10.0+St[i++]-'0';
    if (Potenza>37.0) Messaggio(ERR,"Overflow nell'espressione %s",&St[0]);
    else
    {
      if (Operatore=='-') Potenza=-Potenza;
      Valore*=Per(10.0, (int)Potenza);
    }
  }
}

int Compara(char S1[], int Punt, char S2[])
{
int i,Lun,ret;

  Lun=strlen(S2);
  ret=TRUE;
  for (i=0; i<Lun; i++)
  {
    if (S1[i+Punt]!=S2[i])
      return (FALSE);
  }
  return (
           (ret) && ( !isalpha(St[Punt+Lun])) &&
           ( !isdigit(St[Punt+Lun])) && (St[Punt+Lun]!='_')
         );
}

int Cerca(char ch,int &i)
{
  Skip_blank(i);
  if (St[i]==ch)
  {
    i++;
    return TRUE;
  }
  else
  return FALSE;

}


int Controlla(DBL &Valore,Tipocolore Vec,char *s,int &i)
{
DBL Dd,Dd2,Dd3;
Tipocolore Dv,Dv2,Dv3;
char Ds[1024],Ds2[1024];
int j,res,res2,res3,Esci;
Vettore axis,point;
Trasformazione Tmp;

  if (Compara(St, i,"abs"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo abs nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di abs deve essere uno scalare : %s",&St[0]);
    Valore=fabs(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"acos"))
  {
    i+=4;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo acos nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di acos deve essere uno scalare : %s",&St[0]);
    if ((Dd<-1.0) || (Dd>1.0))
      Messaggio(ERR,"L'argomento di acos deve essere compreso fra -1.0 e 1.0 : %s",&St[0]);
    Valore=acos(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"asc"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo asc nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento di asc deve essere una stringa : %s",&St[0]);
    res=1;
    Valore=Ds[0];
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"asin"))
  {
    i+=4;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo asin nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di asin deve essere uno scalare : %s",&St[0]);
    if ((Dd<-1.0) || (Dd>1.0))
      Messaggio(ERR,"L'argomento di asin deve essere compreso fra -1.0 e 1.0 : %s",&St[0]);
    Valore=asin(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"atan"))
  {
    i+=4;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo atan nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di atan deve essere uno scalare : %s",&St[0]);
    Valore=atan(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"atan2"))
  {
    i+=5;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo atan2 nell'espressione %s",&St[0]);

    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"Il primo argomento di atan2 non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di atan2 sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2!=1)
      Messaggio(ERR,"Il secondo argomento di atan2 non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Valore=atan2(Dd,Dd2);
  }
  else
  if (Compara(St, i,"ceil"))
  {
    i+=4;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo ceil nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di ceil deve essere uno scalare : %s",&St[0]);
    Valore=ceil(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"clock"))
  {
    i+=5;
    res=1;
    if (Start_frame==End_frame)
      Valore=1.0;
    else
      Valore=(Num_frame-Start_frame)/((DBL)(End_frame-Start_frame));
  }
  else
  if (Compara(St, i,"cos"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo cos nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di cos deve essere uno scalare : %s",&St[0]);
    Valore=cos(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"degrees"))
  {
    i+=7;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo degrees nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di degrees deve essere uno scalare : %s",&St[0]);
    Valore=Dd/PI*180;
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"div"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo div nell'espressione %s",&St[0]);

    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"Il primo argomento di div non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di div sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2!=1)
      Messaggio(ERR,"Il secondo argomento di div non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Valore=(int)(Dd/Dd2);
  }
  else
  if (Compara(St, i,"e"))
  {
    Valore=2.718281828;
    res=1;
    i++;
  }
  else
  if (Compara(St, i,"exp"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo exp nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di exp deve essere uno scalare : %s",&St[0]);
    Valore=exp(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"file_exist"))
  {
    i+=10;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo file_exist nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento di file_exist non e' una stringa : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    res=1;
    Valore=Cerca_path(Ds);
  }
  else
  if (Compara(St, i,"floor"))
  {
    i+=5;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo floor nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di floor deve essere uno scalare : %s",&St[0]);
    Valore=floor(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"frame"))
  {
    i+=5;
    res=1;
    Valore=(DBL)(Num_frame);
  }
  else
  if (Compara(St, i,"int"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo int nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di int deve essere uno scalare : %s",&St[0]);
    Valore=(int)Dd;
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"log"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo log nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di log deve essere uno scalare : %s",&St[0]);
    if (Dd<=0)
      Messaggio(ERR,"Argomento di log <= 0 nell'espressione %s",&St[0]);
    Valore=log(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"max"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo max nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"Il primo argomento di max non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di max sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2!=1)
      Messaggio(ERR,"Il secondo argomento di max non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Valore=max(Dd,Dd2);
  }
  else
  if (Compara(St, i,"min"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo min nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"Il primo argomento di min non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di min sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2!=1)
      Messaggio(ERR,"Il secondo argomento di min non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Valore=min(Dd,Dd2);
  }
  else
  if (Compara(St, i,"mod"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo mod nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"Il primo argomento di mod non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di mod sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2!=1)
      Messaggio(ERR,"Il secondo argomento di mod non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Valore=fmod(Dd,Dd2);
  }
  else
  if (Compara(St, i,"pi"))
  {
    i+=2;
    res=1;
    Valore=3.141592654;
  }
  else
  if (Compara(St, i,"pow"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo pow nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"Il primo argomento di pow non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di pow sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2!=1)
      Messaggio(ERR,"Il secondo argomento di pow non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Valore=pow(Dd,Dd2);
  }
  else
  if (Compara(St, i,"radians"))
  {
    i+=7;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo radians nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di radians deve essere uno scalare : %s",&St[0]);
    Valore=Dd*PI/180.0;
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"rand"))
  {
    i+=4;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo rand nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di rand deve essere uno scalare : %s",&St[0]);
    Valore=expr_rand((int)Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"seed"))
  {
    i+=4;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo seed nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di seed deve essere uno scalare : %s",&St[0]);
    Valore=expr_seed((unsigned long int)Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"sin"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo sin nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di sin deve essere uno scalare : %s",&St[0]);
    Valore=sin(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"sqrt"))
  {
    i+=4;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo sqrt nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di sqrt deve essere uno scalare : %s",&St[0]);
    if (Dd<0)
      Messaggio(ERR,"Argomento di sqrt < 0 nell'espressione %s",&St[0]);
    Valore=sqrt(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"strcmp"))
  {
    i+=6;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo strcmp nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"Il primo argomento di strcmp non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di strcmp sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds2,i);
    if (res2>-1)
      Messaggio(ERR,"Il secondo argomento di strcmp non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    res=1;
    Valore=strcmp(Ds,Ds2);
  }
  else
  if (Compara(St, i,"strlen"))
  {
    i+=6;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo strlen nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento di strlen non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    res=1;
    Valore=strlen(Ds);
  }
  else
  if (Compara(St, i,"tan"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo tan nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di tan deve essere uno scalare : %s",&St[0]);
    Valore=sin(Dd)/cos(Dd);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
  }
  else
  if (Compara(St, i,"time"))
  {
    i+=4;
    res=1;
    Valore=Time;
    Motion_blur=TRUE;
  }
  else
  if (Compara(St, i,"val"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo vdot nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento di val non e' una stringa : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    res=1;
    Valore=atof(Ds);
  }
  else
  if (Compara(St, i,"vdot"))
  {
    i+=4;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo vdot nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res<3)
      Messaggio(ERR,"Il primo argomento di vdot non e' un vettore : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di vdot sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2<3)
      Messaggio(ERR,"Il secondo argomento di vdot non e' un vettore : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Valore=0;
    for (j=0;j<3; j++)
      Valore=Valore+Dv[j]*Dv2[j];
    res=1;
  }
  else
  if (Compara(St, i,"vlength"))
  {
    i+=7;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo vlength nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res<3)
      Messaggio(ERR,"L'argomento di vlength non e' un vettore : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Valore=0;
    for (j=0;j<3; j++)
      Valore=Valore+Dv[j]*Dv[j];
    Valore=sqrt(Valore);
    res=1;
  }
  else
  if (Compara(St, i,"yes"))
  {
    i+=3;
    res=1;
    Valore=1.0;
  }
  else
  if (Compara(St, i,"true"))
  {
    i+=4;
    res=1;
    Valore=1.0;
  }
  else
  if (Compara(St, i,"on"))
  {
    i+=2;
    res=1;
    Valore=1.0;
  }
  else
  if (Compara(St, i,"no"))
  {
    i+=2;
    res=1;
    Valore=0.0;
  }
  else
  if (Compara(St, i,"false"))
  {
    i+=5;
    res=1;
    Valore=0.0;
  }
  else
  if (Compara(St, i,"off"))
  {
    i+=3;
    res=1;
    Valore=0.0;
  }
  else

  // QUI COMINCIANO LE FUNZIONI CHE RITORNANO VETTORI

  if (Compara(St, i,"vaxis_rotate"))
  {
    i+=12;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo vaxis_rotate nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res<3)
      Messaggio(ERR,"Il primo argomento di vaxis_rotate non e' un vettore : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di vdot sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2<3)
      Messaggio(ERR,"Il secondo argomento di vaxis_rotate non e' un vettore : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di vaxis_rotate sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd3,Dv3,Ds,i);
    if (res3!=1)
      Messaggio(ERR,"Il terzo argomento di vaxis_rotate non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    res=3;
    Assvet(point,Dv);
    Assvet(axis,Dv2);
    Componi_rotazione_su_asse(Tmp,axis,Dd3);
    Trasforma_punto(Vec,Tmp.Inv,point);
  }
  else
  if (Compara(St, i,"vcross"))
  {
    i+=6;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo vcross nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res<3)
      Messaggio(ERR,"Il primo argomento di vcross non e' un vettore : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di vcross sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2<3)
      Messaggio(ERR,"Il secondo argomento di vcross non e' un vettore : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    Vec[X]=Dv[Y]*Dv2[Z]-Dv[Z]*Dv2[Y];
    Vec[Y]=Dv[Z]*Dv2[X]-Dv[X]*Dv2[Z];
    Vec[Z]=Dv[X]*Dv2[Y]-Dv[Y]*Dv2[X];
    res=3;
  }
  else
  if (Compara(St, i,"vnormalize"))
  {
    i+=10;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo vnormalize nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res<3)
      Messaggio(ERR,"L'argomento di vnormalize deve essere un vettore : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);

    Valore=0;
    for (j=0;j<3; j++)
      Valore=Valore+Dv[j]*Dv[j];
    Valore=sqrt(Valore);
    if (Valore==0.0)
      Messaggio(ERR,"vnormalize : Divisione per zero nell'espressione %s",&St[0]);
    for (j=0;j<3; j++)
      Vec[j]=Dv[j]/Valore;
  }
  else
  if (Compara(St, i,"vrotate"))
  {
    i+=7;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo vrotate nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res<3)
      Messaggio(ERR,"Il primo argomento di vrotate non e' un vettore : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di vrotate sbagliato nell'espressione %s",&St[0]);
    res2=Espressione(Dd2,Dv2,Ds,i);
    if (res2<3)
      Messaggio(ERR,"Il secondo argomento di vrotate non e' un vettore : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    res=3;
    Assvet(point,Dv);
    Assvet(axis,Dv2);
    Componi_rotazione(Tmp,axis);
    Trasforma_punto(Vec,Tmp.Inv,point);
  }
  else
  if (Compara(St, i,"x"))
  {
    i++;
    res=3;
    Vec[X]=1;
    Vec[Y]=0;
    Vec[Z]=0;
  }
  else
  if (Compara(St, i,"y"))
  {
    i++;
    res=3;
    Vec[X]=0;
    Vec[Y]=1;
    Vec[Z]=0;
  }
  else
  if (Compara(St, i,"z"))
  {
    i++;
    res=3;
    Vec[X]=0;
    Vec[Y]=0;
    Vec[Z]=1;
  }
  else

  // QUI COMINCIANO LE FUNZIONI CHE RITORNANO STRINGHE

  if (Compara(St, i,"chr"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo chr nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento di chr deve essere uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);

    s[0]=Ds[0];
    s[1]='\0';
    res=-1;
  }
  else
  if (Compara(St, i,"concat"))
  {
    i+=6;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo concat nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento 1 di concat non e' una stringa : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"concat deve avere almeno due argomenti : %s",&St[0]);
    strcpy(s,Ds);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento 2 di concat non e' una stringa : %s",&St[0]);
    strcat(s,Ds);
    Esci=FALSE;
    j=3;
    while(!Esci)
    {
      if (Cerca(')',i))
        Esci=TRUE;
      else
      {
        if (!Cerca(',',i))
          Messaggio(ERR,"Errore in concat : %s",&St[0]);
        res=Espressione(Dd,Dv,Ds,i);
        if (res>-1)
          Messaggio(ERR,"L'argomento %d di concat non e' una stringa : %s",j,&St[0]);
        strcat(s,Ds);
        j++;
      }
    }
    res=-strlen(s);
  }
  else
  if (Compara(St, i,"str"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo str nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento 1 di str non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di str sbagliato nell'espressione %s",&St[0]);
    res=Espressione(Dd2,Dv2,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento 2 di str non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di str sbagliato nell'espressione %s",&St[0]);
    res=Espressione(Dd3,Dv3,Ds,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento 3 di str non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);

    Ds[0]='\0';
    s[0]='\0';
    if (Dd2>0)     // spazi
    {
      if (Dd3>0)   // ci sono valori decimali
        sprintf(Ds,"%%%d.%df",(int)Dd2,(int)Dd3);
      else         // rappresentazione standard
        sprintf(Ds,"%%%df",(int)Dd2);
    }
    else
    if (Dd2<0)     //zeri
    {
      if (Dd3>0)   // ci sono valori decimali
        sprintf(Ds,"%%0%d.%df",(int)fabs(Dd2),(int)Dd3);
      else         // rappresentazione standard
        sprintf(Ds,"%%0%df",(int)fabs(Dd2));
    }
    else
      Messaggio(ERR,"Il parametro 2 di str deve essere diverso da 0 : %s",&St[0]);
    sprintf(s,Ds,Dd);
    res=-strlen(s);
  }
  else
  if (Compara(St, i,"strlwr"))
  {
    i+=6;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo strlwr nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento di strlwr deve essere una stringa : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    strcpy(s,strlwr(Ds));
    res=-strlen(Ds);
  }
  else
  if (Compara(St, i,"strupr"))
  {
    i+=6;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo strupr nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento di strupr deve essere una stringa : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    strcpy(s,strupr(Ds));
    res=-strlen(Ds);
  }
  else
  if (Compara(St, i,"substr"))
  {
    i+=6;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo substr nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res>-1)
      Messaggio(ERR,"L'argomento 1 di substr non e' una stringa : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di substr sbagliato nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds2,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento 2 di substr non e' uno scalare : %s",&St[0]);
    if (!Cerca(',',i))
      Messaggio(ERR,"Numero argomenti di substr sbagliato nell'espressione %s",&St[0]);
    res=Espressione(Dd2,Dv2,Ds2,i);
    if (res!=1)
      Messaggio(ERR,"L'argomento 3 di substr non e' uno scalare : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);
    if ((Dd+Dd2)>strlen(Ds))
      Messaggio(ERR,"Stringa troppo corta in substr : %s",&St[0]);
    for(j=(int)Dd;j<(int)(Dd+Dd2);j++)
      s[(int)(j-Dd)]=Ds[j];
    s[(int)(j-Dd)]='\0';
    res=-strlen(s);
  }
  else

  //QUI COMINCIANO LE FUNZIONI COLORE

  if (Compara(St, i,"hls"))
  {
    i+=3;
    if (!Cerca('(',i))
      Messaggio(ERR,"Parentesi ( mancante dopo hls nell'espressione %s",&St[0]);
    res=Espressione(Dd,Dv,Ds,i);
    if (res==1)
      Messaggio(ERR,"L'argomento di hls deve essere un colore : %s",&St[0]);
    if (!Cerca(')',i))
      Messaggio(ERR,"Parentesi () non bilanciate nell'espressione %s",&St[0]);

    HLS_to_RGB(Dv,Vec);
    if (res==4)
      Vec[W]=Dv[W];
    if (res==5)
    {
      Vec[F]=Dv[F];
      Vec[T]=Dv[T];
    }
  }

  else //check define
  {
    for(j=0;j<ind_def;j++)
    {
      res2=strlen(Tavola_define[j].Keyword);
      if (Compara(St, i,Tavola_define[j].Keyword))
      {
        if (Tavola_define[j].Tipo==DFLOAT)
        {
          i+=res2;
          Valore=*((DBL *)Tavola_define[j].Data);
          j=ind_def+1;
          res=1;
        }
        if (Tavola_define[j].Tipo==DVECTOR)
        {
          i+=res2;
          if (St[i]!='.')
          {
            Vec[X]=(*((Vettore *)(Tavola_define[j].Data)))[X];
            Vec[Y]=(*((Vettore *)(Tavola_define[j].Data)))[Y];
            Vec[Z]=(*((Vettore *)(Tavola_define[j].Data)))[Z];
            res=3;
          }
          else
          {
            i++;
            switch(St[i])
            {
              case 'x' :
                i++;
                Valore=(*((Vettore *)(Tavola_define[j].Data)))[X];
              break;
              case 'y' :
                i++;
                Valore=(*((Vettore *)(Tavola_define[j].Data)))[Y];
              break;
              case 'z' :
                i++;
                Valore=(*((Vettore *)(Tavola_define[j].Data)))[Z];
              break;
              default:
                Messaggio(ERR,"Operando sconosciuto nell'espressione %s",&St[0]);
              break;
            }
            res=1;
          }
          j=ind_def+1;
        }
        if (Tavola_define[j].Tipo==DCOLOR)
        {
          i+=res2;
          if (St[i]!='.')
          {
            Vec[R]=(*((Tipocolore *)(Tavola_define[j].Data)))[R];
            Vec[G]=(*((Tipocolore *)(Tavola_define[j].Data)))[G];
            Vec[B]=(*((Tipocolore *)(Tavola_define[j].Data)))[B];
            Vec[F]=(*((Tipocolore *)(Tavola_define[j].Data)))[F];
            Vec[T]=(*((Tipocolore *)(Tavola_define[j].Data)))[T];
            res=5;
          }
          else
          {
            i++;
            switch(St[i])
            {
              case 'r' :
              case 'x' :
              case 'u' :
                i++;
                Valore=(*((Tipocolore *)(Tavola_define[j].Data)))[R];
              break;
              case 'g' :
              case 'y' :
              case 'v' :
                i++;
                Valore=(*((Tipocolore *)(Tavola_define[j].Data)))[G];
              break;
              case 'b' :
              case 'z' :
                i++;
                Valore=(*((Tipocolore *)(Tavola_define[j].Data)))[B];
              break;
              case 'f' :
              case 'w' :
                i++;
                Valore=(*((Tipocolore *)(Tavola_define[j].Data)))[F];
              break;
              case 't' :
                i++;
                Valore=(*((Tipocolore *)(Tavola_define[j].Data)))[T];
              break;
              default:
                Messaggio(ERR,"Operando sconosciuto nell'espressione %s",&St[0]);
              break;
            }
            res=1;
          }
          j=ind_def+1;
        }
        else
        if (Tavola_define[j].Tipo==DSTRING)
        {
          i+=res2;
          if (!Cerca('[',i))
          {
            strcpy(s,(char *)(Tavola_define[j].Data));
            res=-strlen((char *)(Tavola_define[j].Data));
          }
          else
          {
            res=Espressione(Dd,Dv,Ds,i);
            if (res!=1)
              Messaggio(ERR,"L'indice all'interno delle parentesi [] non e' uno scalare : %s",&St[0]);
            if (((int)Dd)>=strlen((char *)(Tavola_define[j].Data)))
              Messaggio(ERR,"L'indice all'interno delle parentesi [] e' troppo grande : %s",&St[0]);
            s[0]=((char *)(Tavola_define[j].Data))[(int)Dd];
            s[1]='\0';
            if (!Cerca(']',i))
              Messaggio(ERR,"Parentesi [] non bilanciate nell'espressione %s",&St[0]);
            res=-1;
          }
          j=ind_def+1;
        }
      }
    }
    if (j==ind_def)
      Messaggio(ERR,"Operando sconosciuto nell'espressione %s",&St[0]);
  }
  return res;
}
