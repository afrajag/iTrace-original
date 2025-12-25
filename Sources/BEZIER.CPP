#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern char *Key_stringa;

void Init_Bezier_patch(Tipoprimitiva &Prim)
{
NurbSurface_prim *bez;
long knotsU[] = { 0.0 , 0.0 , 0.0 , 0.0 , 1.0 , 1.0 , 1.0 , 1.0 }; //8 valori
long knotsV[] = { 0.0 , 0.0 , 0.0 , 0.0 , 1.0 , 1.0 , 1.0 , 1.0 }; //8 valori
int i,j;

  bez=Prim->Def.Def_nurbs;

  /* Set up the dimension and orders of the surface */

  bez->numV = 4;
  bez->numU = 4;
  bez->orderV = 4;
  bez->orderU = 4;

  /* After the dimension and orders are set, AllocNurb creates the dynamic
   * storage for the control points and the knot vectors */

  AllocNurb( bez, NULL, NULL );

  for (i = 0; i < bez->numU; i++) // le u
  {
    for (j = 0; j < bez->numV; j++) // le v
    {
      bez->points[i][j][X] = i;
      bez->points[i][j][Y] = 0;
      bez->points[i][j][Z] = j;
      bez->points[i][j][W] = 1.0;
    }
  }

  for (i = 0; i < bez->numU + bez->orderU; i++)
    bez->kvU[i] = (DBL) knotsU[i];
  for (i = 0; i < bez->numV + bez->orderV; i++)
    bez->kvV[i] = (DBL) knotsV[i];

  bez->SubdivTolerance = 2.0;

  bez->triangoli=NULL;
}

void Parse_Bezier_patch(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
DBL pre[4][4],post[4][4];
int i,j;

  pre[0][0]=6.0;  pre[0][1]=-7.0;  pre[0][2]=2.0;  pre[0][3]=0.0;
  pre[1][0]=0.0;  pre[1][1]=2.0;  pre[1][2]=-1.0;  pre[1][3]=0.0;
  pre[2][0]=0.0;  pre[2][1]=-1.0;  pre[2][2]=2.0;  pre[2][3]=0.0;
  pre[3][0]=0.0;  pre[3][1]=2.0;  pre[3][2]=-7.0;  pre[3][3]=6.0;


  post[0][0]=6.0; post[0][1]=0.0; post[0][2]=0.0; post[0][3]=0.0;
  post[1][0]=-7.0; post[1][1]=2.0; post[1][2]=-1.0; post[1][3]=2.0;
  post[2][0]=2.0; post[2][1]=-1.0; post[2][2]=2.0; post[2][3]=-7.0;
  post[3][0]=0.0; post[3][1]=0.0; post[3][2]=0.0; post[3][3]=6.0;


  Prim->Tipo=BEZIER_PATCH;
  Prim->Def.Def_nurbs = (NurbSurface_prim *)imalloc(sizeof(NurbSurface_prim),"Memoria non sufficiente per allocare la superficie di Bezier\n");
  Init_Bezier_patch(Prim);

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
        for(i=0; i<Prim->Def.Def_nurbs->numU; i++)
        {
          for(j=0; j<Prim->Def.Def_nurbs->numV; j++)
          {
            Parse_vector(Vet);
            Prim->Def.Def_nurbs->points[j][i][X]=Vet[X];
            Prim->Def.Def_nurbs->points[j][i][Y]=Vet[Y];
            Prim->Def.Def_nurbs->points[j][i][Z]=Vet[Z];
            Prim->Def.Def_nurbs->points[j][i][W]=1.0;
          }
        }
      break;
      case TOLLERANZA_TOKEN : Prim->Def.Def_nurbs->SubdivTolerance = Parse_float(); break;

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
  Addimalloc_nurb(Prim->Def.Def_nurbs);
}
