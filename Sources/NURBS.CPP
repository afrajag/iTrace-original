#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Osservatore *Oss;
extern void Init_primitiva(Tipoprimitiva &Prim);
extern char *Key_stringa;

void Init_nurbs(Tipoprimitiva &Prim)
{
NurbSurface_prim *torus;

  torus=Prim->Def.Def_nurbs;

  /* These define the shape of a unit torus centered about the origin. */
  DBL xvalues[] = { 0.0, -1.0, -1.0, -1.0, 0.0, 1.0, 1.0, 1.0, 0.0 };
  DBL yvalues[] = { 1.0, 1.0, 0.0, -1.0, -1.0, -1.0, 0.0, 1.0, 1.0 };
  DBL zvalues[] = { 0.0, 1.0, 1.0, 1.0, 0.0, -1.0, -1.0, -1.0, 0.0 };
  DBL offsets[] = { -1.0, -1.0, 0.0, 1.0, 1.0, 1.0, 0.0, -1.0, -1.0 };

  /* Piecewise Bezier knot vector for a quadratic curve with four segments */
  long knots[] = { 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 4 };

  long i, j;

  DBL r2over2 = sqrt( 2.0 ) / 2.0;
  DBL weight,rmax,rmin;
  rmax=1.0;
  rmin=0.2;

  /* Set up the dimension and orders of the surface */

  torus->numU = 9;          /* A circle is formed from nine points */
  torus->numV = 9;
  torus->orderU = 3;        /* Quadratic in both directions */
  torus->orderV = 3;

  /* After the dimension and orders are set, AllocNurb creates the dynamic
   * storage for the control points and the knot vectors */

  AllocNurb( torus, NULL, NULL );

  for (i = 0; i < 9; i++)
  {
    for (j = 0; j < 9; j++)
    {
      weight = ((j & 1) ? r2over2 : 1.0) * ((i & 1) ? r2over2 : 1.0);
      /* Notice how the weights are pre-multiplied with the x, y and z values */
      torus->points[i][j][X] = xvalues[j] * (rmax + offsets[i] * rmin) * weight;
      torus->points[i][j][Y] = yvalues[j] * (rmax + offsets[i] * rmin) * weight;
      torus->points[i][j][Z] = (zvalues[i] * rmin) * weight;
      torus->points[i][j][W] = weight;
    }
  }

  /* The knot vectors define piecewise Bezier segments (the same in both U and V). */

  for (i = 0; i < torus->numU + torus->orderU; i++)
    torus->kvU[i] = torus->kvV[i] = (DBL) knots[i];
  torus->SubdivTolerance = 2.0;
  torus->triangoli=NULL;
}


void Parse_nurbs(Tipoprimitiva &Prim)
{
Tipotoken Blocco;
boolean Graffa_aperta,Exit_flag;
Vettore Vet;
Trasformazione Tmp;
int i,j;


  Prim->Tipo=NURBS;
  Prim->Def.Def_nurbs = (NurbSurface_prim *) imalloc(sizeof(NurbSurface_prim),"Memoria non sufficiente per allocare la nurbs\n");
  Init_nurbs(Prim);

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
        Prim->Def.Def_nurbs->orderV=(int)Parse_float();
        Prim->Def.Def_nurbs->numV=(int)Parse_float();
        AllocNurb(Prim->Def.Def_nurbs , NULL, NULL );
        Parse_knots(Prim->Def.Def_nurbs->kvU,Prim->Def.Def_nurbs->orderU+Prim->Def.Def_nurbs->numU);
        Parse_knots(Prim->Def.Def_nurbs->kvV,Prim->Def.Def_nurbs->orderV+Prim->Def.Def_nurbs->numV);
        for(j=0; j<Prim->Def.Def_nurbs->numV; j++)
          for(i=0; i<Prim->Def.Def_nurbs->numU; i++)
            Parse_vector4d(Prim->Def.Def_nurbs->points[j][i]);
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

void Addimalloc_nurb(NurbSurface_prim *n)
{
int i;
  Addimalloc(n->kvU);
  Addimalloc(n->kvV);
  Addimalloc(n->points);
  for (i = 0; i < n->numV; i++)
    Addimalloc(n->points[i]);
}



/* These drawing routines assume a window of around 400x400 pixels */

void ScreenProject( Vettore4d * worldPt, Vettore * screenPt )
{
    (*screenPt)[X] = (*worldPt)[X] / (*worldPt)[W] * (Oss->Larg_schermo/4) + (Oss->Larg_schermo/2);
    (*screenPt)[Y] = (*worldPt)[Y] / (*worldPt)[W] * (Oss->Larg_schermo/4) + (Oss->Larg_schermo/2);
    (*screenPt)[Z] = (*worldPt)[Z] / (*worldPt)[W] * (Oss->Larg_schermo/4) + (Oss->Larg_schermo/2);
}


/*
 * Allocate memory for a NURB (assumes numU, numV, orderU
 * and orderV have been set).  If ukv or vkv are not NIL, they
 * are assumed to be pointers to valid knot vectors.
 */

void
AllocNurb( NurbSurface_prim * n, DBL * ukv, DBL * vkv )
{
    long i;

    if (! ukv)
        CHECK( n->kvU = (DBL *) malloc( (n->numU + n->orderU) * sizeof( DBL ) ) )
    else
        n->kvU = ukv;

    if (! vkv)
        CHECK( n->kvV = (DBL *) malloc( (n->numV + n->orderV) * sizeof( DBL ) ) )
    else
        n->kvV = vkv;

    CHECK( n->points = (Vettore4d **) malloc( (long) n->numV
                                           * (long) sizeof( Vettore4d * ) ) );
    for (i = 0; i < n->numV; i++)
        CHECK( n->points[i] = (Vettore4d *) malloc( (long) n->numU
                                                 * (long) sizeof( Vettore4d )) );
}

/*
 * Release storage for a patch
 */

void
FreeNurb( NurbSurface_prim * n )
{
    long i;

    if (n->kvU) free( n->kvU );
    n->kvU = NULL;
    if (n->kvV) free( n->kvV );
    n->kvV = NULL;
    for (i = 0; i < n->numV; i++)
        free( n->points[i] );
    free( n->points );
}

/*
 * Clone a nurb (deep copy)
 */

void
CloneNurb( NurbSurface_prim * src, NurbSurface_prim * dst )
{
    long i, j;
    DBL * srcp, *dstp;

    *dst = *src;        /* Copy fields that don't change */
    dst->kvU = NULL;
    dst->kvV = NULL;    /* So they get allocated */
    dst->points = NULL;

    AllocNurb( dst, NULL, NULL );

    /* Copy kv's */
    srcp = src->kvU;
    dstp = dst->kvU;
    for (i = 0; i < src->numU + src->orderU; i++)
        *dstp++ = *srcp++;

    srcp = src->kvV;
    dstp = dst->kvV;
    for (i = 0; i < src->numV + src->orderV; i++)
        *dstp++ = *srcp++;

    /* Copy control points */
    for (i = 0; i < src->numV; i++)
        for (j = 0; j < src->numU; j++)
            Assvet4d(dst->points[i][j],src->points[i][j]);
}


/*
 * Return the current knot the parameter u is less than or equal to.
 * Find this "breakpoint" allows the evaluation routines to concentrate on
 * only those control points actually effecting the curve around u.]
 *
 *      m   is the number of points on the curve (or surface direction)
 *      k   is the order of the curve (or surface direction)
 *      kv  is the knot vector ([0..m+k-1]) to find the break point in.
 */

long
FindBreakPoint( DBL u, DBL * kv, long m, long k )
{
    long i;

    if (u == kv[m+1])   /* Special case for closed interval */
        return m;

    i = m + k;
    while ((u < kv[i]) && (i > 0))
        i--;
    return( i );
}


/*
 * Given the original knot vector ukv, and a new knotvector vkv, compute
 * the "alpha matrix" used to generate the corresponding new control points.
 * This routines allocates the alpha matrix if it isn't allocated already.
 *
 * This is from Bartels, Beatty & Barsky, p. 407
 */
static void
CalcAlpha( DBL * ukv, DBL * wkv, long m, long n, long k, DBL *** alpha )
{
    register long i, j;
    long brkPoint, r, rm1, last, s;
    DBL omega;
    DBL aval[MAXORDER];

    if (! *alpha)       /* Must allocate alpha */
    {
        CHECK( *alpha = (DBL **) malloc( (long) ((k+1) * sizeof( DBL * ))) );
        for (i = 0; i <= k; i++)
            CHECK( (*alpha)[i] = (DBL *) malloc( (long) ((m + n + 1)
                                                    * sizeof( DBL ))) );
    }

    for (j = 0; j <= m + n; j++)
    {
        brkPoint = FindBreakPoint( wkv[j], ukv, m, k );
        aval[0] = 1.0;
        for (r = 2; r <= k; r++)
        {
            rm1 = r - 1;
            last = MIN( rm1, brkPoint );
            i = brkPoint - last;
            if (last < rm1)
                aval[last] = aval[last] * (wkv[j + r - 1] - ukv[i])
                            / (ukv[i + r - 1] - ukv[i]);
            else
                aval[last] = 0.0;

            for (s = last - 1; s >= 0; s-- )
            {
                i++;
                omega = (wkv[j + r - 1] - ukv[i]) / (ukv[i + r - 1] - ukv[i]);
                aval[s + 1] = aval[s+1] + (1 - omega) * aval[s];
                aval[s] = omega * aval[s];
            }
        }
        last = MIN( k - 1, brkPoint );
        for (i = 0; i <= k; i++)
            (*alpha)[i][j] = 0.0;
        for (s = 0; s <= last; s++)
            (*alpha)[last - s][j] = aval[s];
    }
}

/*
 * Apply the alpha matrix computed above to the rows (or columns)
 * of the surface.  If dirflag is true do the U's (row), else do V's (col).
 */
void
RefineSurface( NurbSurface_prim * src, NurbSurface_prim * dest, boolean dirflag )
{
    register long i, j, out;
    register Vettore4d * dp, * sp;
    long i1, brkPoint, maxj, maxout;
    register DBL tmp;
    DBL ** alpha = NULL;

    /* Compute the alpha matrix and indexing variables for the requested direction */

    if (dirflag)
    {
        CalcAlpha( src->kvU, dest->kvU, src->numU - 1, dest->numU - src->numU,
                   src->orderU, &alpha );
        maxj = dest->numU;
        maxout = src->numV;
    }
    else
    {
        CalcAlpha( src->kvV, dest->kvV, src->numV - 1, dest->numV - src->numV,
                   src->orderV, &alpha );
        maxj = dest->numV;
        maxout = dest->numU;
    }

    /* Apply the alpha matrix to the original control points, generating new ones */

    for (out = 0; out < maxout; out++)
        for (j = 0; j < maxj; j++)
        {
            if (dirflag)
            {
                dp = &(dest->points[out][j]);
                brkPoint = FindBreakPoint( dest->kvU[j], src->kvU,
                                           src->numU-1, src->orderU );
                i1 = MAX( brkPoint - src->orderU + 1, 0 );
                sp = &(src->points[out][i1]);
            } else {
                dp = &(dest->points[j][out]);
                brkPoint = FindBreakPoint( dest->kvV[j], src->kvV,
                                           src->numV-1, src->orderV );
                i1 = MAX( brkPoint - src->orderV + 1, 0 );
                sp = &(src->points[i1][out]);
            }
            (*dp)[X] = 0.0;
            (*dp)[Y] = 0.0;
            (*dp)[Z] = 0.0;
            (*dp)[W] = 0.0;
            for (i = i1; i <= brkPoint; i++)
            {
                tmp = alpha[i - i1][j];
                sp = (dirflag ? &(src->points[out][i]) : &(src->points[i][out]) );
                (*dp)[X] += tmp * (*sp)[X];
                (*dp)[Y] += tmp * (*sp)[Y];
                (*dp)[Z] += tmp * (*sp)[Z];
                (*dp)[W] += tmp * (*sp)[W];
            }
        }

    /* Free up the alpha matrix */
    for (i = 0; i <= (dirflag ? src->orderU : src->orderV); i++)
        free( alpha[i] );
    free( alpha );
}



/*
 * Split a knot vector at the center, by adding multiplicity k knots near
 * the middle of the parameter range.  Tries to start with an existing knot,
 * but will add a new knot value if there's nothing in "the middle" (e.g.,
 * a Bezier curve).
 */
static long
SplitKV( DBL * srckv,
         DBL ** destkv,
         long * splitPt,    /* Where the knot interval is split */
         long m, long k )
{
    long i, last;
    long middex, extra, same;   /* "middex" ==> "middle index" */
    DBL midVal;

    extra = 0L;
    last = (m + k);

    middex = last / 2;
    midVal = srckv[middex];

    /* Search forward and backward to see if multiple knot is already there */

    i = middex+1L;
    same = 1L;
    while ((i < last) && (srckv[i] == midVal)) {
        i++;
        same++;
    }

    i = middex-1L;
    while ((i > 0L) && (srckv[i] == midVal)) {
        i--;
        middex--;           /* middex is start of multiple knot */
        same++;
    }

    if (i <= 0L)            /* No knot in middle, must create it */
    {
        midVal = (srckv[0L] + srckv[last]) / 2.0;
        middex = last / 2L;
        while (srckv[middex + 1L] < midVal)
            middex++;
        same = 0L;
    }

    extra = k - same;
    CHECK( *destkv = (DBL *) malloc( (long) (sizeof( DBL )
                                        * (m+k+extra+1L) ) ) );

    if (same < k)           /* Must add knots */
    {
        for (i = 0L; i <= middex; i++)
            (*destkv)[i] = srckv[i];

        for (i = middex+1L; i <= middex+extra; i++)
            (*destkv)[i] = midVal;

        for (i = middex + k - same + 1L; i <= m + k + extra; i++)
            (*destkv)[i] = srckv[i - extra];
    }
    else
    {
        for (i = 0L; i <= m + k; i++)
        (*destkv)[i] = srckv[i];
    }

    *splitPt = (extra < k) ? middex - 1L : middex;
    return( extra );
}

/*
 * Given a line defined by firstPt and lastPt, project midPt onto
 * that line.  Used for fixing "cracks".
 */
static void
ProjectToLine( Vettore * firstPt, Vettore * lastPt, Vettore * midPt )
{
    Vettore base, v0, vm;
    DBL fraction, denom;

    Assvet(base,*firstPt);

    Subvet(v0,*lastPt,base);
    Subvet(vm,*midPt ,base);

    denom = Scaprd(v0,v0);

    fraction = (denom == 0.0) ? 0.0 : (Scaprd( v0, vm ) / denom);

    (*midPt)[X] = base[X] + fraction * v0[X];
    (*midPt)[Y] = base[Y] + fraction * v0[Y];
    (*midPt)[Z] = base[Z] + fraction * v0[Z];
}

/*
 * If a normal has collapsed to zero (normLen == 0.0) then try
 * and fix it by looking at its neighbors.  If all the neighbors
 * are sick, then re-compute them from the plane they form.
 * If that fails too, then we give up...
 */
static void
FixNormals( SurfSample * s0, SurfSample * s1, SurfSample * s2 )
{
    boolean goodnorm;
    long i, j, ok;
    DBL dist;
    SurfSample * V[3];
    Vettore norm;

    V[0] = s0; V[1] = s1; V[2] = s2;

    /* Find a reasonable normal */
    for (ok = 0, goodnorm = FALSE;
        (ok < 3L) && !(goodnorm = (V[ok]->normLen > 0.0)); ok++);

    if (! goodnorm)     /* All provided normals are zilch, try and invent one */
    {
        norm[X] = 0.0; norm[Y] = 0.0; norm[Z] = 0.0;

        for (i = 0; i < 3L; i++)
        {
            j = (i + 1L) % 3L;
            norm[X] += (V[i]->point[Y] - V[j]->point[Y]) * (V[i]->point[Z] + V[j]->point[Z]);
            norm[Y] += (V[i]->point[Z] - V[j]->point[Z]) * (V[i]->point[X] + V[j]->point[X]);
            norm[Z] += (V[i]->point[X] - V[j]->point[X]) * (V[i]->point[Y] + V[j]->point[Y]);
        }
        dist = Scaprd(norm,norm);
        if (dist == 0.0)
            return;             /* This sucker's hopeless... */

        DIVPT( norm, dist );

        for (i = 0; i < 3; i++)
        {
            Assvet(V[i]->normal,norm);
            V[i]->normLen = dist;
        }
    }
    else            /* Replace a sick normal with a healthy one nearby */
    {
        for (i = 0; i < 3; i++)
            if ((i != ok) && (V[i]->normLen == 0.0))
                Assvet(V[i]->normal,V[ok]->normal);
    }
    return;
}

/*
 * Normalize the normal in a sample.  If it's degenerate,
 * flag it as such by setting the normLen to 0.0
 */
static void
AdjustNormal( SurfSample * samp )
{
    /* If it's not degenerate, do the normalization now */
    samp->normLen = Scaprd(samp->normal,samp->normal );

    if (samp->normLen < NEPSILON)
        samp->normLen = 0.0;
    else
        DIVPT( (samp->normal), samp->normLen );
}

/*
 * Compute the normal of a corner point of a mesh.  The
 * base is the value of the point at the corner, indU and indV
 * are the mesh indices of that point (either 0 or numU|numV).
 */
void GetNormal( NurbSurface_prim * n, long indV, long indU )
{
    Vettore tmpL, tmpR;  /* "Left" and "Right" of the base point */
    SurfSample * crnr;

    if ( (indU && indV) || ((! indU) && (!indV)) )
    {
        if (indU)
            crnr = &(n->cnn);
        else
            crnr = &(n->c00);
        DIVW( &(n->points[indV][(indU ? (indU-1L) : 1L)]), &tmpL );
        DIVW( &(n->points[(indV ? (indV-1L) : 1L)][indU]), &tmpR );
    }
    else
    {
        if (indU)
            crnr = &(n->c0n);
        else
            crnr = &(n->cn0);
        DIVW( &(n->points[indV][(indU ? (indU-1L) : 1L)]), &tmpR );
        DIVW( &(n->points[(indV ? (indV-1L) : 1L)][indU]), &tmpL );
    }

    Subvet(tmpL,tmpL,crnr->point);
    Subvet(tmpR,tmpR,crnr->point);
    Vetprd(crnr->normal,tmpL,tmpR);
    AdjustNormal( crnr );
}

/*
 * Build the new corners in the two new surfaces, computing both
 * point on the surface along with the normal.  Prevent cracks that may occur.
 */
static void
MakeNewCorners( NurbSurface_prim * parent,
                NurbSurface_prim * kid0,
                NurbSurface_prim * kid1,
                boolean dirflag )
{
    DIVW( &(kid0->points[maxV(kid0)][maxU(kid0)]), &(kid0->cnn.point) );
    GetNormal( kid0, maxV(kid0), maxU(kid0) );

    if (dirflag)
    {
        kid0->strUn = FALSE;    /* Must re-test new edge straightness */

        DIVW( &(kid0->points[0L][maxU(kid0)]), &(kid0->c0n.point) );
        GetNormal( kid0, 0L, maxU(kid0) );
        /*
         * Normals must be re-calculated for kid1 in case the surface
         * was split at a c1 (or c0!) discontinutiy
         */
        Assvet(kid1->c00.point,kid0->c0n.point);
        GetNormal( kid1, 0L, 0L );
        Assvet(kid1->cn0.point,kid0->cnn.point);
        GetNormal( kid1, maxV(kid1), 0L );

        /*
         * Prevent cracks from forming by forcing the points on the seam to
         * lie along any straight edges.  (Must do this BEFORE finding normals)
         */
        if (parent->strV0)
            ProjectToLine( &(parent->c00.point),
                           &(parent->c0n.point),
                           &(kid0->c0n.point) );
        if (parent->strVn)
            ProjectToLine( &(parent->cn0.point),
                           &(parent->cnn.point),
                           &(kid0->cnn.point) );

        Assvet(kid1->c00.point,kid0->c0n.point);
        Assvet(kid1->cn0.point,kid0->cnn.point);
        kid1->strU0 = FALSE;
    }
    else
    {
        kid0->strVn = FALSE;

        DIVW( &(kid0->points[maxV(kid0)][0]), &(kid0->cn0.point) );
        GetNormal( kid0, maxV(kid0), 0L );
        Assvet(kid1->c00.point,kid0->cn0.point);
        GetNormal( kid1, 0L, 0L );
        Assvet(kid1->c0n.point,kid0->cnn.point);
        GetNormal( kid1, 0L, maxU(kid1) );

        if (parent->strU0)
            ProjectToLine( &(parent->c00.point),
                           &(parent->cn0.point),
                           &(kid0->cn0.point) );
        if (parent->strUn)
            ProjectToLine( &(parent->c0n.point),
                           &(parent->cnn.point),
                           &(kid0->cnn.point) );

        Assvet(kid1->c00.point,kid0->cn0.point);
        Assvet(kid1->c0n.point,kid0->cnn.point);
        kid1->strV0 = FALSE;
    }
}

/*
 * Split a surface into two halves.  First inserts multiplicity k knots
 * in the center of the parametric range.  After refinement, the two
 * resulting surfaces are copied into separate data structures.  If the
 * parent surface had straight edges, the points of the children are
 * projected onto those edges.
 */
static void
SplitSurface( NurbSurface_prim * parent,
              NurbSurface_prim * kid0, NurbSurface_prim * kid1,
              boolean dirflag )     /* If true subdivided in U, else in V */
{
    NurbSurface_prim tmp;
    DBL * newkv;
    long i, j, splitPt;

    /*
     * Add a multiplicty k knot to the knot vector in the direction
     * specified by dirflag, and refine the surface.  This creates two
     * adjacent surfaces with c0 discontinuity at the seam.
     */

    tmp = *parent;      /* Copy order, # of points, etc. */
    if (dirflag)
    {
        tmp.numU = parent->numU + SplitKV( parent->kvU,
                                            &newkv,
                                            &splitPt,
                                            maxU(parent),
                                            parent->orderU );
        AllocNurb( &tmp, newkv, NULL );
        for (i = 0L; i < tmp.numV + tmp.orderV; i++)
            tmp.kvV[i] = parent->kvV[i];
    }
    else
    {
        tmp.numV = parent->numV + SplitKV( parent->kvV,
                                            &newkv,
                                            &splitPt,
                                            maxV(parent),
                                            parent->orderV );
        AllocNurb( &tmp, NULL, newkv );
        for (i = 0L; i < tmp.numU + tmp.orderU; i++)
            tmp.kvU[i] = parent->kvU[i];
    }
    RefineSurface( parent, &tmp, dirflag );

    /*
     * Build the two child surfaces, and copy the data from the refined
     * version of the parent (tmp) into the two children
     */

    /* First half */

    *kid0 = *parent;    /* copy various edge flags and orders */

    kid0->numU = dirflag ? splitPt+1L : parent->numU;
    kid0->numV = dirflag ? parent->numV : splitPt+1L;
    kid0->kvU = kid0->kvV = NULL;
    kid0->points = NULL;
    AllocNurb( kid0, NULL, NULL );

    for (i = 0L; i < kid0->numV; i++)   /* Copy the point and kv data */
        for (j = 0L; j < kid0->numU; j++)
            Assvet4d(kid0->points[i][j],tmp.points[i][j]);
    for (i = 0L; i < kid0->orderU + kid0->numU; i++)
        kid0->kvU[i] = tmp.kvU[i];
    for (i = 0L; i < kid0->orderV + kid0->numV; i++)
        kid0->kvV[i] = tmp.kvV[i];

    /* Second half */

    splitPt++;
    *kid1 = *parent;

    kid1->numU = dirflag ? tmp.numU - splitPt : parent->numU;
    kid1->numV = dirflag ? parent->numV : tmp.numV - splitPt;
    kid1->kvU = kid1->kvV = NULL;
    kid1->points = NULL;
    AllocNurb( kid1, NULL, NULL );

    for (i = 0L; i < kid1->numV; i++)   /* Copy the point and kv data */
        for (j = 0L; j < kid1->numU; j++)
            Assvet4d(kid1->points[i][j],
                   tmp.points[dirflag ? i: (i + splitPt) ][dirflag ? (j + splitPt) : j]);
    for (i = 0L; i < kid1->orderU + kid1->numU; i++)
        kid1->kvU[i] = tmp.kvU[dirflag ? (i + splitPt) : i];
    for (i = 0L; i < kid1->orderV + kid1->numV; i++)
        kid1->kvV[i] = tmp.kvV[dirflag ? i : (i + splitPt)];

    /* Construct new corners on the boundry between the two kids */
    MakeNewCorners( parent, kid0, kid1, dirflag );

    FreeNurb( &tmp );       /* Get rid of refined parent */
}

/*
 * Test if a particular row or column of control points in a mesh
 * is "straight" with respect to a particular tolerance.  Returns true
 * if it is.
 */

#define GETPT( i )  (( dirflag ? &(n->points[crvInd][i]) : &(n->points[i][crvInd]) ))

static boolean
IsCurveStraight( NurbSurface_prim * n,
                 DBL tolerance,
                 long crvInd,
                 boolean dirflag )  /* If true, test in U direction, else test in V */
{
    Vettore p, vec, prod;
    Vettore cp, e0;
    long i, last;
    DBL linelen, dist;

    /* Special case: lines are automatically straight. */
    if ((dirflag ? n->numU : n->numV) == 2L)
        return( TRUE );

    last = (dirflag ? n->numU : n->numV) - 1L;
    ScreenProject( GETPT( 0L ), &e0 );

    /* Form an initial line to test the other points against (skiping degen lines) */

    linelen = 0.0;
    for (i = last; (i > 0L) && (linelen < NEPSILON); i--)
    {
        ScreenProject( GETPT( i ), &cp );
        Subvet(vec,cp,e0);

        linelen = Lungvet(vec);
    }

    DIVPT( vec, linelen );

    if (linelen > NEPSILON)     /* If no non-degenerate lines found, it's all degen */
        for (i = 1L; i <= last; i++)
        {
            /* The cross product of the vector defining the
             * initial line with the vector of the current point
             * gives the distance to the line. */
            ScreenProject( GETPT( i ), &cp );
            Subvet(p,cp,e0);

            Vetprd(prod,p,vec);
            dist = Lungvet(prod);

            if (dist > tolerance)
                return( FALSE );
        }

    return( TRUE );
}

/*
 * Check to see if a surface is flat.  Tests are only performed on edges and
 * directions that aren't already straight.  If an edge is flagged as straight
 * (from the parent surface) it is assumed it will stay that way.
 */
static boolean
TestFlat( NurbSurface_prim * n, DBL tolerance )
{
    long i;
    boolean straight;
    Vettore cp00, cp0n, cpn0, cpnn, planeEqn;
    DBL dist,d ;

    /* Check edge straightness */

    if (! n->strU0)
        n->strU0 = IsCurveStraight( n, tolerance, 0L, FALSE );
    if (! n->strUn)
        n->strUn = IsCurveStraight( n, tolerance, maxU(n), FALSE );
    if (! n->strV0)
        n->strV0 = IsCurveStraight( n, tolerance, 0L, TRUE );
    if (! n->strVn)
        n->strVn = IsCurveStraight( n, tolerance, maxV(n), TRUE );

    /* Test to make sure control points are straight in U and V */

    straight = TRUE;
    if ( (! n->flatU) && (n->strV0) && (n->strVn) )
        for (i = 1L;
             (i < maxV(n)) && (straight = IsCurveStraight( n, tolerance, i, TRUE ));
             i++);

    if (straight && n->strV0 && n->strVn)
        n->flatU = TRUE;

    straight = TRUE;
    if ( (! n->flatV) && (n->strU0) && (n->strUn) )
        for (i = 1L;
             (i < maxU(n)) && (straight = IsCurveStraight( n, tolerance, i, FALSE ));
             i++);

    if (straight && n->strU0 && n->strUn)
        n->flatV = TRUE;

    if ( (! n->flatV) || (! n->flatU) )
        return( FALSE );

    /* The surface can pass the above tests but still be twisted. */

    ScreenProject( &(n->points[0L][0L]),            &cp00 );
    ScreenProject( &(n->points[0L][maxU(n)]),       &cp0n );
    ScreenProject( &(n->points[maxV(n)][0L]),       &cpn0 );
    ScreenProject( &(n->points[maxV(n)][maxU(n)]),  &cpnn );

    Subvet(cp0n,cp0n,cp00);           /* Make edges into vectors */

    Subvet(cpn0,cpn0,cp00);

    /*
     * Compute the plane equation from two adjacent sides, and
     * measure the distance from the far point to the plane.  If it's
     * larger than tolerance, the surface is twisted.
     */


    Vetprd(planeEqn,cpn0,cp0n);

    Normalizza(planeEqn);   /* Normalize to keep adds in sync w/ mults */

    d = Scaprd( planeEqn, cp00 );
    dist = fabs( Scaprd ( planeEqn, cpnn ) - d );

    if ( dist > tolerance ) /* Surface is twisted */
        return( FALSE );
    else
        return( TRUE );
}


void Add_tri_to_list(SurfSample *c1,SurfSample *c2,SurfSample *c3,Tipoprimitiva &lista)
{
Tipoprimitiva New_prim;

  New_prim = (Primitiva *) imalloc(sizeof(Primitiva),"Memoria non sufficiente per allocare il triangolo della nurbs\n");
  Init_primitiva(New_prim);

  New_prim->Tipo=TRIANGOLO;

  New_prim->Def.Def_triangolo = (Triangolo_prim *) imalloc(sizeof(Triangolo_prim),"Memoria non sufficiente per allocare il triangolo della nurbs\n");
  Init_triangolo_phong(New_prim);

  Assvet(New_prim->Def.Def_triangolo->p[0],c1->point);
  Assvet(New_prim->Def.Def_triangolo->vnorm[0],c1->normal);

  Assvet(New_prim->Def.Def_triangolo->p[1],c2->point);
  Assvet(New_prim->Def.Def_triangolo->vnorm[1],c2->normal);

  Assvet(New_prim->Def.Def_triangolo->p[2],c3->point);
  Assvet(New_prim->Def.Def_triangolo->vnorm[2],c3->normal);

  New_prim->Prossima_prim=lista;
  lista=New_prim;

}

/*
 * Turn a sufficiently flat surface into triangles.
 */
static void
EmitTriangles( NurbSurface_prim * n ,Tipoprimitiva &lista)
{
    Vettore vecnn, vec0n;                /* Diagonal vectors */
    DBL len2nn, len20n;              /* Diagonal lengths squared */

    /*
     * Measure the distance along the two diagonals to decide the best
     * way to cut the rectangle into triangles.
     */

    Subvet(vecnn,n->c00.point,n->cnn.point);
    Subvet(vec0n,n->c0n.point,n->cn0.point);


    len2nn = Scaprd(vecnn,vecnn); /* Use these to reject triangles */
    len20n = Scaprd(vec0n,vec0n); /* that are too small to render */


    if (MAX(len2nn, len20n) < NEPSILON)
        return;                         /* Triangles are too small to render */


    /*
     * If any normals are sick, fix them now.
     */
    if ((n->c00.normLen == 0.0) || (n->cnn.normLen == 0.0) || (n->cn0.normLen == 0.0))
        FixNormals( &(n->c00), &(n->cnn), &(n->cn0) );
    if (n->c0n.normLen == 0.0)
        FixNormals( &(n->c00), &(n->c0n), &(n->cnn) );


    if ( len2nn < len20n )
    {
        Add_tri_to_list(&n->c00,&n->cnn,&n->cn0,lista);
        Add_tri_to_list(&n->c00,&n->c0n,&n->cnn,lista);
    }
    else
    {
        Add_tri_to_list(&n->c0n,&n->cnn,&n->cn0,lista);
        Add_tri_to_list(&n->c0n,&n->cn0,&n->c00,lista);
    }
}

/*
 * The recursive subdivision algorithm.  Test if the surface is flat.
 * If so, split it into triangles.  Otherwise, split it into two halves,
 * and invoke the procedure on each half.
 */

void Nurbs_to_tri( NurbSurface_prim * n, DBL tolerance, boolean dirflag, long level,Tipoprimitiva &lista )
{
    NurbSurface_prim left, right;    /* ...or top or bottom. Whatever spins your wheels. */

    if (TestFlat( n, tolerance ))
    {
        EmitTriangles( n,lista );
    }
    else
    {
        if ( ((! n->flatV) && (! n->flatU)) || ((n->flatV) && (n->flatU)) )
            dirflag = ! dirflag;    /* If twisted or curved in both directions, */
        else                        /* then alternate subdivision direction */
        {
            if (n->flatU)           /* Only split in directions that aren't flat */
                dirflag = FALSE;
            else
                dirflag = TRUE;
        }
        SplitSurface( n, &left, &right, dirflag );
        Nurbs_to_tri( &left, tolerance, dirflag, level + 1L ,lista);
        Nurbs_to_tri( &right, tolerance, dirflag, level + 1L ,lista);
        FreeNurb( &left );
        FreeNurb( &right );         /* Deallocate surfaces made by SplitSurface */
    }
}

