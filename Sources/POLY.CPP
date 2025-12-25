#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern long int Intpol;
extern long int Intpolok;
extern Punt_int Hits;
extern int Numhits;
extern char *Key_stringa;

void Init_poligono(Tipoprimitiva &Prim)
{
  if ((Prim->Def.Def_poligono->p = (Vettore *) malloc(sizeof(Vettore)*3)) == NULL)
  {
    printf("Memoria non sufficiente per allocare il poligono\n");
    exit(EXIT_FAILURE);
  }
  if ((Prim->Def.Def_poligono->p2d = (Vettore2d *) malloc(sizeof(Vettore2d)*3)) == NULL)
  {
    printf("Memoria non sufficiente per allocare il poligono\n");
    exit(EXIT_FAILURE);
  }
  Prim->Def.Def_poligono->Num_verts=3;

  Prim->Def.Def_poligono->p[0][X]=0;
  Prim->Def.Def_poligono->p[0][Y]=0;
  Prim->Def.Def_poligono->p[0][Z]=0;

  Prim->Def.Def_poligono->p[1][X]=0;
  Prim->Def.Def_poligono->p[1][Y]=1;
  Prim->Def.Def_poligono->p[1][Z]=0;

  Prim->Def.Def_poligono->p[2][X]=1;
  Prim->Def.Def_poligono->p[2][Y]=0;
  Prim->Def.Def_poligono->p[2][Z]=0;

  Prim->Intersezioni=Intersezioni_poligono;
  Prim->Normale=Normale_poligono;
  Prim->ustep=16;
  Prim->vstep=8;
}

void Parse_poligono(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
int i;


  Prim->Tipo=POLIGONO;
  Prim->Def.Def_poligono = (Poligono_prim *) imalloc(sizeof(Poligono_prim),"Memoria non sufficiente per allocare il poligono\n");
  Init_poligono(Prim);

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
        Prim->Def.Def_poligono->Num_verts=(int)Parse_float();
        free(Prim->Def.Def_poligono->p);
        free(Prim->Def.Def_poligono->p2d);
        if ((Prim->Def.Def_poligono->p = (Vettore *) malloc(sizeof(Vettore)*Prim->Def.Def_poligono->Num_verts)) == NULL)
        {
          printf("Memoria non sufficiente per allocare il poligono\n");
          exit(EXIT_FAILURE);
        }
        if ((Prim->Def.Def_poligono->p2d = (Vettore2d *) malloc(sizeof(Vettore2d)*Prim->Def.Def_poligono->Num_verts)) == NULL)
        {
          printf("Memoria non sufficiente per allocare il poligono\n");
          exit(EXIT_FAILURE);
        }
        for (i=0; i<Prim->Def.Def_poligono->Num_verts; i++)
          Parse_vector(Prim->Def.Def_poligono->p[i]);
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
  Addimalloc(((void *)Prim->Def.Def_poligono->p));    // per animazioni
  Addimalloc(((void *)Prim->Def.Def_poligono->p2d));
}



void Assegna_bounding_poligono(Tipoprimitiva Prim)
{
int i;

  Prim->flags &= ~INFINITA;
  Prim->Bounding.Min[X]=Prim->Bounding.Min[Y]=Prim->Bounding.Min[Z]=FAR_AWAY;
  Prim->Bounding.Max[X]=Prim->Bounding.Max[Y]=Prim->Bounding.Max[Z]=-FAR_AWAY;

  for (i=0; i<Prim->Def.Def_poligono->Num_verts; i++)
  {
    Prim->Bounding.Min[X]=min(Prim->Bounding.Min[X],Prim->Def.Def_poligono->p[i][X]);
    Prim->Bounding.Min[Y]=min(Prim->Bounding.Min[Y],Prim->Def.Def_poligono->p[i][Y]);
    Prim->Bounding.Min[Z]=min(Prim->Bounding.Min[Z],Prim->Def.Def_poligono->p[i][Z]);
    Prim->Bounding.Max[X]=max(Prim->Bounding.Max[X],Prim->Def.Def_poligono->p[i][X]);
    Prim->Bounding.Max[Y]=max(Prim->Bounding.Max[Y],Prim->Def.Def_poligono->p[i][Y]);
    Prim->Bounding.Max[Z]=max(Prim->Bounding.Max[Z],Prim->Def.Def_poligono->p[i][Z]);
  }

}


void Normale_poligono(Vettore Pos,Tipoprimitiva obj,Vettore Normale)
{
  Assvet(Normale,obj->Def.Def_poligono->Normale);
}

//  crossings - count the crossing made by a ray from the test point
/* ======= Crossings algorithm ============================================ */

/* Shoot a test ray along +X axis.  The strategy, from MacMartin, is to
 * compare vertex Y values to the testing point's Y and quickly discard
 * edges which are entirely to one side of the test ray.
 *
 * Input 2D polygon _pgon_ with _numverts_ number of vertices and test point
 * _point_, returns 1 if inside, 0 if outside.  WINDING and CONVEX can be
 * defined for this test.
 */


int CrossingsTest(DBL pgon[][2],int numverts,DBL point[2])
{
int j, yflag0, yflag1, inside_flag, xflag0 ;
DBL ty, tx, *vtx0, *vtx1 ;

  tx = point[X] ;
  ty = point[Y] ;

  vtx0 = pgon[numverts-1] ;
  /* get test bit for above/below X axis */
  yflag0 = ( vtx0[Y] >= ty ) ;
  vtx1 = pgon[0] ;

  inside_flag = 0 ;
  for ( j = numverts+1 ; --j ; )
  {

    yflag1 = ( vtx1[Y] >= ty ) ;
    /* check if endpoints straddle (are on opposite sides) of X axis
     * (i.e. the Y's differ); if so, +X ray could intersect this edge.
     */
    if ( yflag0 != yflag1 )
    {
      xflag0 = ( vtx0[X] >= tx ) ;
      /* check if endpoints are on same side of the Y axis (i.e. X's
       * are the same); if so, it's easy to test if edge hits or misses.
       */
      if ( xflag0 == ( vtx1[X] >= tx ) )
      {
         /* if edge's X values both right of the point, must hit */
        if ( xflag0 )
          inside_flag = !inside_flag ;
      }
      else
      {
        /* compute intersection of pgon segment with +X ray, note
         * if >= point's X; if so, the ray hits it.
         */
        if ( (vtx1[X] - (vtx1[Y]-ty)*( vtx0[X]-vtx1[X])/(vtx0[Y]-vtx1[Y])) >= tx )
        {
          inside_flag = !inside_flag ;
        }
      }
    }
    /* move to next pair of vertices, retaining info as possible */
    yflag0 = yflag1 ;
    vtx0 = vtx1 ;
    vtx1 += 2 ;
  }
  return( inside_flag ) ;
}

byte Intersezioni_poligono(Raggio Ray,Tipoprimitiva Obj_pol,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte)
{
int i;
DBL Stretch,p[2],k,s;

  Stretch=1.0;
  if(Obj_pol->Prim_trasf!=NULL)
    Stretch=Trasforma_raggio(Ray,Obj_pol->Prim_trasf->Inv);
  Mindist*=Stretch;
  Maxdist*=Stretch;

#define POL Obj_pol->Def.Def_poligono

  Intpol++;

  /*
   * Plane intersection.
   */
  k = Scaprd(POL->Normale, Ray.Direzione);
  if (fabs(k) < 1.0e-5)
    return 0;
  s = (POL->d - Scaprd(POL->Normale, Ray.Start)) / k;
  if ((s < Mindist) || (s > Maxdist))
    return 0;

  if (POL->Dominante==X)
  {
    p[0]=Ray.Start[Z]+s*Ray.Direzione[Z];
    p[1]=Ray.Start[Y]+s*Ray.Direzione[Y];
  }
  else if (POL->Dominante==Y)
       {
         p[0]=Ray.Start[X]+s*Ray.Direzione[X];
         p[1]=Ray.Start[Z]+s*Ray.Direzione[Z];
       }
       else
       {
         p[0]=Ray.Start[Y]+s*Ray.Direzione[Y];
         p[1]=Ray.Start[X]+s*Ray.Direzione[X];
       }

  if (!CrossingsTest(POL->p2d,POL->Num_verts,p))
    return 0;


  Intpolok++;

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
  Int[i].Int_prim=Obj_pol;

  return 1;

}
