#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Inttri;
extern long int Inttriok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_triangolo(Tipoprimitiva &Prim)
{
  Prim->Def.Def_triangolo->p[0][X]=0;
  Prim->Def.Def_triangolo->p[0][Y]=0;
  Prim->Def.Def_triangolo->p[0][Z]=0;

  Prim->Def.Def_triangolo->p[1][X]=0;
  Prim->Def.Def_triangolo->p[1][Y]=1;
  Prim->Def.Def_triangolo->p[1][Z]=0;

  Prim->Def.Def_triangolo->p[2][X]=1;
  Prim->Def.Def_triangolo->p[2][Y]=0;
  Prim->Def.Def_triangolo->p[2][Z]=0;
  Prim->Def.Def_triangolo->Phong=FALSE;
  Prim->Intersezioni=Intersezioni_triangolo;
  Prim->Normale=Normale_triangolo;
}

void Parse_triangolo(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;


  Prim->Tipo=TRIANGOLO;
  Prim->Def.Def_triangolo = (Triangolo_prim *) imalloc(sizeof(Triangolo_prim),"Memoria non sufficiente per allocare il triangolo\n");
  Init_triangolo(Prim);

  Blocco=Get_token();
  if (Blocco!=GRAFFA_APERTA_TOKEN)
    Messaggio(ERR,"Manca la parentesi {,trovato invece %s",Key_stringa);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
      case VERTICI_TOKEN :
        Parse_vector(Prim->Def.Def_triangolo->p[0]);
        Parse_vector(Prim->Def.Def_triangolo->p[1]);
        Parse_vector(Prim->Def.Def_triangolo->p[2]);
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

  Parse_obj_modifier(Prim);

  Exit_flag=FALSE;
  while (!Exit_flag)
  {
    Blocco=Get_token();
    switch(Blocco)
    {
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


void Init_triangolo_phong(Tipoprimitiva &Prim)
{
  Prim->Def.Def_triangolo->p[0][X]=0;
  Prim->Def.Def_triangolo->p[0][Y]=0;
  Prim->Def.Def_triangolo->p[0][Z]=0;

  Prim->Def.Def_triangolo->p[1][X]=0;
  Prim->Def.Def_triangolo->p[1][Y]=1;
  Prim->Def.Def_triangolo->p[1][Z]=0;

  Prim->Def.Def_triangolo->p[2][X]=1;
  Prim->Def.Def_triangolo->p[2][Y]=0;
  Prim->Def.Def_triangolo->p[2][Z]=0;

  Prim->Def.Def_triangolo->vnorm[0][X]=-1;
  Prim->Def.Def_triangolo->vnorm[0][Y]=-1;
  Prim->Def.Def_triangolo->vnorm[0][Z]=-1;

  Prim->Def.Def_triangolo->vnorm[1][X]=0;
  Prim->Def.Def_triangolo->vnorm[1][Y]=1;
  Prim->Def.Def_triangolo->vnorm[1][Z]=-1;

  Prim->Def.Def_triangolo->vnorm[2][X]=1;
  Prim->Def.Def_triangolo->vnorm[2][Y]=0;
  Prim->Def.Def_triangolo->vnorm[2][Z]=-1;

  Prim->Def.Def_triangolo->Phong=TRUE;
  Prim->Intersezioni=Intersezioni_triangolo;
  Prim->Normale=Normale_triangolo;
}

void Parse_triangolo_phong(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;


  Prim->Tipo=TRIANGOLO;
  Prim->Def.Def_triangolo = (Triangolo_prim *) imalloc(sizeof(Triangolo_prim),"Memoria non sufficiente per allocare il triangolo\n");
  Init_triangolo_phong(Prim);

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
      case VERTICI_TOKEN : Parse_vector(Prim->Def.Def_triangolo->p[0]); Parse_vector(Prim->Def.Def_triangolo->vnorm[0]);
                           Parse_vector(Prim->Def.Def_triangolo->p[1]); Parse_vector(Prim->Def.Def_triangolo->vnorm[1]);
                           Parse_vector(Prim->Def.Def_triangolo->p[2]); Parse_vector(Prim->Def.Def_triangolo->vnorm[2]);
                           break;
      case NO_BLOCKING_TOKEN : Prim->flags |=NO_BLOCKING; break;
      case NO_SHADOW_TOKEN : Prim->flags |=NO_SHADOW; break;
      case NO_OPT_TOKEN : Prim->flags |=NO_OPT; break;
      case INVERTITA_TOKEN : Prim->flags |=INVERTITA; break;
      case QUICK_COLOR_TOKEN : Parse_colore(Prim->Quick_color); break;
      case SCALA_TOKEN : Parse_vector(Vet);
                         Componi_scala(Tmp,Vet);
                         if (Prim->Prim_trasf==NULL) Trasf_init(Prim->Prim_trasf);
                         Componi_trasf(*(Prim->Prim_trasf),*(Prim->Prim_trasf),Tmp);
                         break;
      case TRASLAZIONE_TOKEN : Parse_vector(Vet);
                               Componi_traslazione(Tmp,Vet);
                               if (Prim->Prim_trasf==NULL) Trasf_init(Prim->Prim_trasf);
                               Componi_trasf(*(Prim->Prim_trasf),*(Prim->Prim_trasf),Tmp);
                               break;
      case ROTAZIONE_TOKEN :   Parse_vector(Vet);
                               Componi_rotazione(Tmp,Vet);
                               if (Prim->Prim_trasf==NULL) Trasf_init(Prim->Prim_trasf);
                               Componi_trasf(*(Prim->Prim_trasf),*(Prim->Prim_trasf),Tmp);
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


void Assegna_bounding_triangolo(Tipoprimitiva Prim)
{
  Prim->flags &= ~INFINITA;
  Prim->Bounding.Min[X]=min(min(Prim->Def.Def_triangolo->p[0][X],Prim->Def.Def_triangolo->p[1][X]),Prim->Def.Def_triangolo->p[2][X]);
  Prim->Bounding.Min[Y]=min(min(Prim->Def.Def_triangolo->p[0][Y],Prim->Def.Def_triangolo->p[1][Y]),Prim->Def.Def_triangolo->p[2][Y]);
  Prim->Bounding.Min[Z]=min(min(Prim->Def.Def_triangolo->p[0][Z],Prim->Def.Def_triangolo->p[1][Z]),Prim->Def.Def_triangolo->p[2][Z]);
  Prim->Bounding.Max[X]=max(max(Prim->Def.Def_triangolo->p[0][X],Prim->Def.Def_triangolo->p[1][X]),Prim->Def.Def_triangolo->p[2][X]);
  Prim->Bounding.Max[Y]=max(max(Prim->Def.Def_triangolo->p[0][Y],Prim->Def.Def_triangolo->p[1][Y]),Prim->Def.Def_triangolo->p[2][Y]);
  Prim->Bounding.Max[Z]=max(max(Prim->Def.Def_triangolo->p[0][Z],Prim->Def.Def_triangolo->p[1][Z]),Prim->Def.Def_triangolo->p[2][Z]);
}


void Normale_triangolo(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
Triangolo_prim *Tri;

  Tri=obj->Def.Def_triangolo;
  if (Tri->Phong == FALSE)
  {
    Assvet(Normale,Tri->Normale);
    return;
  }

  /*
   * Interpolate normals of Phong-shaded triangles.
   */
  Normale[X] = Tri->b[X]*Tri->vnorm[0][X]+Tri->b[Y]*Tri->vnorm[1][X]+
                        Tri->b[Z]*Tri->vnorm[2][X];
  Normale[Y] = Tri->b[X]*Tri->vnorm[0][Y]+Tri->b[Y]*Tri->vnorm[1][Y]+
                        Tri->b[Z]*Tri->vnorm[2][Y];
  Normale[Z] = Tri->b[X]*Tri->vnorm[0][Z]+Tri->b[Y]*Tri->vnorm[1][Z]+
                        Tri->b[Z]*Tri->vnorm[2][Z];

  Normalizza(Normale);
}



 /*
 * Intersect ray with triangle.  This is an optimized version of the
 * intersection routine from Snyder and Barr's '87 SIGGRAPH paper.
 */
byte Intersezioni_triangolo(Raggio Ray,Tipoprimitiva Obj_tri,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
int i;
DBL Stretch;
DBL qi1, qi2, s, k, b0, b1, b2;

  Stretch=1.0;
  if(Obj_tri->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_tri->Prim_trasf->Inv);
  Mindist*=Stretch;
  Maxdist*=Stretch;

#define TRI Obj_tri->Def.Def_triangolo

  Inttri++;

  /*
   * Plane intersection.
   */
  k = Scaprd(TRI->Normale, Ray.Direzione);
  if (fabs(k) < 1.0e-5)
    return 0;
  s = (TRI->d - Scaprd(TRI->Normale, Ray.Start)) / k;
  if ((s < Mindist) || (s > Maxdist))
    return 0;

  if (TRI->Index == X)
  {
    qi1 = Ray.Start[Y] + s * Ray.Direzione[Y];
    qi2 = Ray.Start[Z] + s * Ray.Direzione[Z];
    b0 = TRI->e[1][Y] * (qi2 - TRI->p[1][Z]) -
         TRI->e[1][Z] * (qi1 - TRI->p[1][Y]);
    if (b0 < 0. || b0 > 1.)
      return 0;
    b1 = TRI->e[2][Y] * (qi2 - TRI->p[2][Z]) -
         TRI->e[2][Z] * (qi1 - TRI->p[2][Y]);
    if (b1 < 0. || b1 > 1.)
      return 0;
    b2 = TRI->e[0][Y] * (qi2 - TRI->p[0][Z]) -
         TRI->e[0][Z] * (qi1 - TRI->p[0][Y]);
    if (b2 < 0. || b2 > 1.)
      return 0;
  }
  else
    if (TRI->Index == Y)
    {
      qi1 = Ray.Start[X] + s * Ray.Direzione[X];
      qi2 = Ray.Start[Z] + s * Ray.Direzione[Z];
      b0 = TRI->e[1][Z] * (qi1 - TRI->p[1][X]) -
           TRI->e[1][X] * (qi2 - TRI->p[1][Z]);
      if (b0 < 0. || b0 > 1.)
        return 0;
      b1 = TRI->e[2][Z] * (qi1 - TRI->p[2][X]) -
           TRI->e[2][X] * (qi2 - TRI->p[2][Z]);
      if (b1 < 0. || b1 > 1.)
        return 0;
      b2 = TRI->e[0][Z] * (qi1 - TRI->p[0][X]) -
           TRI->e[0][X] * (qi2 - TRI->p[0][Z]);
      if (b2 < 0. || b2 > 1.)
        return 0;
    }
    else
    {
      qi1 = Ray.Start[X] + s * Ray.Direzione[X];
      qi2 = Ray.Start[Y] + s * Ray.Direzione[Y];
      b0 = TRI->e[1][X] * (qi2 - TRI->p[1][Y]) -
           TRI->e[1][Y] * (qi1 - TRI->p[1][X]);
      if (b0 < 0. || b0 > 1.)
        return 0;
      b1 = TRI->e[2][X] * (qi2 - TRI->p[2][Y]) -
           TRI->e[2][Y] * (qi1 - TRI->p[2][X]);
      if (b1 < 0. || b1 > 1.)
        return 0;
      b2 = TRI->e[0][X] * (qi2 - TRI->p[0][Y]) -
           TRI->e[0][Y] * (qi1 - TRI->p[0][X]);
      if (b2 < 0. || b2 > 1.)
        return 0;
    }

  TRI->b[X] = b0;
  TRI->b[Y] = b1;
  TRI->b[Z] = b2;
  Inttriok++;

  if (Tutte)
  {
    i=Numhits;
    Numhits++;
  }
  else
   i=0;

  Int[i].Parametro=s/Stretch;
  Int[i].Posizione[X]=Ray.Start[X]+s*Ray.Direzione[X];
  Int[i].Posizione[Y]=Ray.Start[Y]+s*Ray.Direzione[Y];
  Int[i].Posizione[Z]=Ray.Start[Z]+s*Ray.Direzione[Z];
  Int[i].Int_prim=Obj_tri;

  return 1;
}
