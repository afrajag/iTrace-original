#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern char *Key_stringa;

void Init_lin_extrusion(Tipoprimitiva &Prim)
{
DBL r2over2 = sqrt( 2.0 ) / 2.0;
DBL weight;
NurbSurface_prim *cil;

  cil=Prim->Def.Def_nurbs;

  DBL segnix[] = { 1.0, 1.0, 0.0, -1.0, -1.0, -1.0, 0.0, 1.0, 1.0 } ;
  DBL segniz[] = { 0.0, 1.0, 1.0, 1.0, 0.0, -1.0, -1.0, -1.0, 0.0 } ;

  long knotsU[] = { 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 4 };
  long i;

  /* Set up the dimension and orders of the surface */

  cil->numV = 2;
  cil->numU = 9;
  cil->orderV = 2;
  cil->orderU = 3;

  /* After the dimension and orders are set, AllocNurb creates the dynamic
   * storage for the control points and the knot vectors */

  AllocNurb( cil, NULL, NULL );

  for (i = 0; i < cil->numU; i++) // le u
  {
    weight = ((i & 1) ? r2over2 : 1.0) ;

    cil->points[0][i][X] = segnix[i] * weight;
    cil->points[0][i][Y] = 0;
    cil->points[0][i][Z] = segniz[i] * weight;
    cil->points[0][i][W] = weight;

  }

  for (i = 0; i < cil->numU + cil->orderU; i++)
    cil->kvU[i] = (DBL) knotsU[i];

  cil->SubdivTolerance = 2.0;
  cil->triangoli=NULL;
}

void Completa_lin_extrusion(Tipoprimitiva Prim,DBL alt)
{
NurbSurface_prim *cil;
long i;

  long knotsV[] = { 0, 0, 1, 1 };

  cil=Prim->Def.Def_nurbs;
  for (i = 0; i < cil->numU; i++) // le u
  {
      cil->points[1][i][X] = cil->points[0][i][X];
      cil->points[1][i][Y] = alt * cil->points[0][i][W];;
      cil->points[1][i][Z] = cil->points[0][i][Z];
      cil->points[1][i][W] = cil->points[0][i][W];
  }

  for (i = 0; i < cil->numV + cil->orderV; i++)
    cil->kvV[i] = (DBL) knotsV[i];
}


void Parse_lin_extrusion(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
int i;
DBL alt;

  alt=1;
  Prim->Tipo=LIN_EXT;
  Prim->Def.Def_nurbs = (NurbSurface_prim *)imalloc(sizeof(NurbSurface_prim),"Memoria non sufficiente per allocare la nurbs\n");

  Init_lin_extrusion(Prim);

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
        FreeNurb(Prim->Def.Def_nurbs);
        Prim->Def.Def_nurbs->orderU=(int)Parse_float();
        Prim->Def.Def_nurbs->numU=(int)Parse_float();
        AllocNurb(Prim->Def.Def_nurbs , NULL, NULL );
        Parse_knots(Prim->Def.Def_nurbs->kvU,Prim->Def.Def_nurbs->orderU+Prim->Def.Def_nurbs->numU);
        for(i=0; i<Prim->Def.Def_nurbs->numU; i++)
        {
          Parse_vector(Vet);
          Prim->Def.Def_nurbs->points[0][i][X]=Vet[X];
          Prim->Def.Def_nurbs->points[0][i][Y]=0;
          Prim->Def.Def_nurbs->points[0][i][Z]=Vet[Y];
          Prim->Def.Def_nurbs->points[0][i][W]=Vet[Z];
        }
      break;
      case TOLLERANZA_TOKEN : Prim->Def.Def_nurbs->SubdivTolerance = Parse_float(); break;
      case ALTEZZA_TOKEN : alt = Parse_float(); break;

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
  Completa_lin_extrusion(Prim,alt);
  Addimalloc_nurb(Prim->Def.Def_nurbs);
}

