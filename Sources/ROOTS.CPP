#include "tipi.h"
#include "itrproto.h"
/*
 *
 *
 *   functions to build and evaluate the Sturm sequence
 */


/*
 * modp
 *
 *      calculates the modulus of u(x) / v(x) leaving it in r, it
 *  returns 0 if r(x) is a constant.
 *  note: this function assumes the leading coefficient of v
 *      is 1 or -1
 */
static int
modp(Poly *u,Poly *v,Poly *r)
{
        int             k, j;
        DBL     *nr, *end, *uc;

        nr = r->coef;
        end = &u->coef[u->ord];

        uc = u->coef;
        while (uc <= end)
                        *nr++ = *uc++;

        if (v->coef[v->ord] < 0.0) {


                        for (k = u->ord - v->ord - 1; k >= 0; k -= 2)
                                r->coef[k] = -r->coef[k];

                        for (k = u->ord - v->ord; k >= 0; k--)
                                for (j = v->ord + k - 1; j >= k; j--)
                                        r->coef[j] = -r->coef[j] - r->coef[v->ord + k]
                                        * v->coef[j - k];
        } else {
                        for (k = u->ord - v->ord; k >= 0; k--)
                                for (j = v->ord + k - 1; j >= k; j--)
                                r->coef[j] -= r->coef[v->ord + k] * v->coef[j - k];
        }

        k = v->ord - 1;
        while (k >= 0 && fabs(r->coef[k]) < SMALL_ENOUGH) {
                r->coef[k] = 0.0;
                k--;
        }

        r->ord = (k < 0) ? 0 : k;

        return(r->ord);
}

/*
 * buildsturm
 *
 *      build up a sturm sequence for a polynomial in smat, returning
 * the number of polynomials in the sequence
 */
int buildsturm(int ord,Poly *sseq)
{
        int             i;
        DBL     f, *fp, *fc;
        Poly    *sp;

        sseq[0].ord = ord;
        sseq[1].ord = ord - 1;


        /*
         * calculate the derivative and normalise the leading
         * coefficient.
         */
        f = fabs(sseq[0].coef[ord] * ord);
        fp = sseq[1].coef;
        fc = sseq[0].coef + 1;
        for (i = 1; i <= ord; i++)
                        *fp++ = *fc++ * i / f;

        /*
         * construct the rest of the Sturm sequence
         */
        for (sp = sseq + 2; modp(sp - 2, sp - 1, sp); sp++) {

                /*
                 * reverse the sign and normalise
                 */
                f = -fabs(sp->coef[sp->ord]);
                for (fp = &sp->coef[sp->ord]; fp >= sp->coef; fp--)
                                *fp /= f;
        }

        sp->coef[0] = -sp->coef[0];     /* reverse the sign */

        return(sp - sseq);
}

/*
 * numroots
 *
 *      return the number of distinct real roots of the polynomial
 * described in sseq.
 */
int numroots(int np,Poly *sseq,int *atneg,int *atpos)
{
                int             atposinf, atneginf;
                Poly    *s;
                DBL     f, lf;

                atposinf = atneginf = 0;


        /*
         * changes at positve infinity
         */
        lf = sseq[0].coef[sseq[0].ord];

        for (s = sseq + 1; s <= sseq + np; s++) {
                        f = s->coef[s->ord];
                        if (lf == 0.0 || lf * f < 0)
                                atposinf++;
                lf = f;
        }

        /*
         * changes at negative infinity
         */
        if (sseq[0].ord & 1)
                        lf = -sseq[0].coef[sseq[0].ord];
        else
                        lf = sseq[0].coef[sseq[0].ord];

        for (s = sseq + 1; s <= sseq + np; s++) {
                        if (s->ord & 1)
                                f = -s->coef[s->ord];
                        else
                                f = s->coef[s->ord];
                        if (lf == 0.0 || lf * f < 0)
                                atneginf++;
                        lf = f;
        }

        *atneg = atneginf;
        *atpos = atposinf;

        return(atneginf - atposinf);
}

/*
 * numchanges
 *
 *      return the number of sign changes in the Sturm sequence in
 * sseq at the value a.
 */
int numchanges(int np,Poly *sseq,DBL a)
{
        int             changes;
        DBL     f, lf;
        Poly    *s;

        changes = 0;

        lf = evalpoly(sseq[0].ord, sseq[0].coef, a);

        for (s = sseq + 1; s <= sseq + np; s++) {
                        f = evalpoly(s->ord, s->coef, a);
                        if (lf == 0.0 || lf * f < 0)
                                changes++;
                        lf = f;
        }

        return(changes);
}

/*
 * sbisect
 *
 *      uses a bisection based on the sturm sequence for the polynomial
 * described in sseq to isolate intervals in which roots occur,
 * the roots are returned in the roots array in order of magnitude.
 */
void sbisect(int np,Poly *sseq,DBL min,DBL max,int atmin,int atmax,DBL *roots)
{
        DBL     mid;
        int             n1, n2, its, atmid, nroot;

        if ((nroot = atmin - atmax) == 1) {

                /*
                 * first try a less expensive technique.
                 */
                if (modrf(sseq->ord, sseq->coef, min, max, &roots[0]))
                        return;


                /*
                 * if we get here we have to evaluate the root the hard
                 * way by using the Sturm sequence.
                 */
                for (its = 0; its < MAXIT; its++) {
                                mid = (min + max) / 2;

                                atmid = numchanges(np, sseq, mid);

                                if (fabs(mid) > RELERROR) {
                                        if (fabs((max - min) / mid) < RELERROR) {
                                                roots[0] = mid;
                                                return;
                                        }
                                } else if (fabs(max - min) < RELERROR) {
                                        roots[0] = mid;
                                        return;
                                }

                                if ((atmin - atmid) == 0)
                                        min = mid;
                                else
                                        max = mid;
                        }

                if (its == MAXIT) {
                                /*fprintf(stderr, "sbisect: overflow min %f max %f\
                                        diff %e nroot %d n1 %d n2 %d\n",
                                        min, max, max - min, nroot, n1, n2);*/
                        roots[0] = mid;
                }

                return;
        }

        /*
         * more than one root in the interval, we have to bisect...
         */
        for (its = 0; its < MAXIT; its++) {

                        mid = (min + max) / 2;

                        atmid = numchanges(np, sseq, mid);

                        n1 = atmin - atmid;
                        n2 = atmid - atmax;


                        if (n1 != 0 && n2 != 0) {
                                sbisect(np, sseq, min, mid, atmin, atmid, roots);
                                sbisect(np, sseq, mid, max, atmid, atmax, &roots[n1]);
                                break;
                        }

                        if (n1 == 0)
                                min = mid;
                        else
                                max = mid;
        }

        if (its == MAXIT) {
                        /*fprintf(stderr, "sbisect: roots too close together\n");
                        fprintf(stderr, "sbisect: overflow min %f max %f diff %e\
                                nroot %d n1 %d n2 %d\n",
                                min, max, max - min, nroot, n1, n2);*/
                        for (n1 = atmax; n1 < atmin; n1++)
                        roots[n1 - atmax] = mid;
        }
}

/*
 *
 *
 *   some utlity functions for root polishing and evaluating
 *   polynomials.
 */

/*
 * evalpoly
 *
 *      evaluate polynomial defined in coef returning its value.
 */
DBL evalpoly (int ord,DBL *coef,DBL x)
{
        DBL     *fp, f;

        fp = &coef[ord];
        f = *fp;

        for (fp--; fp >= coef; fp--)
        f = x * f + *fp;

        return(f);
}


/*
 * modrf
 *
 *      uses the modified regula-falsi method to evaluate the root
 * in interval [a,b] of the polynomial described in coef. The
 * root is returned is returned in *val. The routine returns zero
 * if it can't converge.
 */
int modrf(int ord,DBL *coef,DBL a,DBL b,DBL *val)
{
        int             its;
        DBL     fa, fb, x, lx, fx, lfx;
        DBL     *fp, *scoef, *ecoef;

        scoef = coef;
        ecoef = &coef[ord];

        fb = fa = *ecoef;
        for (fp = ecoef - 1; fp >= scoef; fp--) {
                fa = a * fa + *fp;
                fb = b * fb + *fp;
        }

        /*
         * if there is no sign difference the method won't work
         */
        if (fa * fb > 0.0)
                return(0);

        if (fabs(fa) < RELERROR) {
                *val = a;
                return(1);
        }

        if (fabs(fb) < RELERROR) {
                *val = b;
                return(1);
        }

        lfx = fa;
        lx = a;


        for (its = 0; its < MAXIT; its++) {

                x = (fb * a - fa * b) / (fb - fa);

                fx = *ecoef;
                for (fp = ecoef - 1; fp >= scoef; fp--)
                                fx = x * fx + *fp;

                if (fabs(x) > RELERROR) {
                                if (fabs(fx / x) < RELERROR) {
                                        *val = x;
                                        return(1);
                                }
                } else if (fabs(fx) < RELERROR) {
                                *val = x;
                                return(1);
                }

                if ((fa * fx) < 0) {
                                b = x;
                                fb = fx;
                                if ((lfx * fx) > 0)
                                        fa /= 2;
                } else {
                                a = x;
                                fa = fx;
                                if ((lfx * fx) > 0)
                                        fb /= 2;
                }

                lx = x;
                lfx = fx;
        }

        //fprintf(stderr, "modrf overflow %f %f %f\n", a, b, fx);

        return(0);
}


/*
 *
 *
 *  Utility functions to find cubic and quartic roots,
 *  coefficients are passed like this:
 *
 *      c[0] + c[1]*x + c[2]*x^2 + c[3]*x^3 + c[4]*x^4 = 0
 *
 *  The functions return the number of non-complex roots and
 *  put the values into the s array.
 *
 *  Author:         Jochen Schwarze (schwarze@isa.de)
 *
 *  Jan 26, 1990    Version for Graphics Gems
 *  Oct 11, 1990    Fixed sign problem for negative q's in SolveQuartic
 *                  (reported by Mark Podlipec),
 *                  Old-style function definitions,
 *                  IsZero() as a macro
 *  Nov 23, 1990    Some systems do not declare acos() and cbrt() in
 *                  <math.h>, though the functions exist in the library.
 *                  If large coefficients are used, EQN_EPS should be
 *                  reduced considerably (e.g. to 1E-30), results will be
 *                  correct but multiple roots might be reported more
 *                  than once.
 */


/* epsilon surrounding for near zero values */

#define COEFF_LIMIT 1.0e-20
#define FUDGE_FACTOR1 1.0e12
#define     EQN_EPS     1e-9
#define     IsZero(x)   ((x) > -EQN_EPS && (x) < EQN_EPS)

#define     cbrt(x)     ((x) > 0.0 ? pow((DBL)(x), 1.0/3.0) : \
                          ((x) < 0.0 ? -pow((DBL)-(x), 1.0/3.0) : 0.0))

int SolveQuadric(DBL c[3],DBL s[2])
{
    DBL p, q, D;

    /* normal form: x^2 + px + q = 0 */

    p = c[ 1 ] / (2 * c[ 2 ]);
    q = c[ 0 ] / c[ 2 ];

    D = p * p - q;

    if (IsZero(D))
    {
        s[ 0 ] = - p;
        return 1;
    }
    else if (D < 0)
    {
        return 0;
    }
    else if (D > 0)
    {
        DBL sqrt_D = sqrt(D);

        s[ 0 ] =   sqrt_D - p;
        s[ 1 ] = - sqrt_D - p;
        return 2;
    }
    return 0;
}


int SolveCubic(DBL c[4],DBL s[3])
{
    int     i, num;
    DBL  sub;
    DBL  A, B, C;
    DBL  sq_A, p, q;
    DBL  cb_p, D;

    if (c[3]==0.0) return SolveQuadric(c,s);
    else if (c[3]!=1.0)
         {
           /* normal form: x^3 + Ax^2 + Bx + C = 0 */
           A = c[ 2 ] / c[ 3 ];
           B = c[ 1 ] / c[ 3 ];
           C = c[ 0 ] / c[ 3 ];
         }
         else
         {
           A = c[ 2 ];
           B = c[ 1 ];
           C = c[ 0 ];
         }
    /*  substitute x = y - A/3 to eliminate quadric term:
        x^3 +px + q = 0 */
    sq_A = A * A;
    p = 1.0/3 * (- 1.0/3 * sq_A + B);
    q = 1.0/2 * (2.0/27 * A * sq_A - 1.0/3 * A * B + C);

    /* use Cardano's formula */
    cb_p = p * p * p;
    D = q * q + cb_p;

    if (IsZero(D))
    {
        if (IsZero(q)) /* one triple solution */
        {
            s[ 0 ] = 0;
            num = 1;
        }
        else /* one single and one DBL solution */
        {
            DBL u = cbrt(-q);
            s[ 0 ] = 2 * u;
            s[ 1 ] = - u;
            num = 2;
        }
    }
    else if (D < 0) /* Casus irreducibilis: three real solutions */
    {
        DBL phi = 1.0/3 * acos(-q / sqrt(-cb_p));
        DBL t = 2 * sqrt(-p);

        s[ 0 ] =   t * cos(phi);
        s[ 1 ] = - t * cos(phi + PI / 3);
        s[ 2 ] = - t * cos(phi - PI / 3);
        num = 3;
    }
    else /* one real solution */
    {
        DBL sqrt_D = sqrt(D);
        DBL u = cbrt(sqrt_D - q);
        DBL v = - cbrt(sqrt_D + q);

        s[ 0 ] = u + v;
        num = 1;
    }

    /* resubstitute */

    sub = 1.0/3 * A;

    for (i = 0; i < num; ++i)
        s[ i ] -= sub;

    return num;
}


static int Difficult_coeffs(int n,DBL *x)
{
int i, Flag = 0;
DBL t, Biggest;

  Biggest = fabs(x[0]);
  for (i=1;i<=n;i++)
  {
    t = fabs(x[i]);
    if (t > Biggest)
    Biggest = t;
  }

  /* Everything is zero no sense in doing any more */
  if (Biggest == 0.0) return(FALSE);

  Flag=FALSE;
  for (i=0;i<=n;i++)
    if (x[i] != 0.0)
      if (fabs(Biggest / x[i]) > FUDGE_FACTOR1)
      {
        x[i] = 0.0;
        Flag = TRUE;
      }

  return(Flag);
}


int SolveQuartic(DBL c[5],DBL s[4],boolean Sturmflag)
{
    DBL  coeffs[ 4 ];
    DBL  z, u, v, sub;
    DBL  A, B, C, D;
    DBL  sq_A, p, q, r;
    int     i, num;

    if (Difficult_coeffs(4, c))
    {
      if (fabs(c[4]) < COEFF_LIMIT)
        if (fabs(c[3]) < COEFF_LIMIT)
          return SolveQuadric(c,s);
        else
          return SolveCubic(c, s);
      else return Solvepoly(4, c, s);
    }

    /* See if the high order term has vanished */
    if (fabs(c[4]) < COEFF_LIMIT) return SolveCubic(c, s);

    /* See if the constant term has vanished */
    if (fabs(c[0]) < COEFF_LIMIT) return SolveCubic(&c[1], s);

    if (Sturmflag) return Solvepoly(4,c,s);
    /* Make sure the quartic has a leading coefficient of 1.0 */
    if (c[4] != 1.0)
    {
      /* normal form: x^4 + Ax^3 + Bx^2 + Cx + D = 0 */
      A = c[ 3 ] / c[ 4 ];
      B = c[ 2 ] / c[ 4 ];
      C = c[ 1 ] / c[ 4 ];
      D = c[ 0 ] / c[ 4 ];
    }
    else
    {
      A = c[ 3 ];
      B = c[ 2 ];
      C = c[ 1 ];
      D = c[ 0 ];
    }

    /*  substitute x = y - A/4 to eliminate cubic term:
        x^4 + px^2 + qx + r = 0 */

    sq_A = A * A;
    p = - 3.0/8 * sq_A + B;
    q = 1.0/8 * sq_A * A - 1.0/2 * A * B + C;
    r = - 3.0/256*sq_A*sq_A + 1.0/16*sq_A*B - 1.0/4*A*C + D;

    if (IsZero(r))
    {
        /* no absolute term: y(y^3 + py + q) = 0 */

        coeffs[ 0 ] = q;
        coeffs[ 1 ] = p;
        coeffs[ 2 ] = 0;
        coeffs[ 3 ] = 1;

        num = SolveCubic(coeffs, s);

        s[ num++ ] = 0;
    }
    else
    {
        /* solve the resolvent cubic ... */

        coeffs[ 0 ] = 1.0/2 * r * p - 1.0/8 * q * q;
        coeffs[ 1 ] = - r;
        coeffs[ 2 ] = - 1.0/2 * p;
        coeffs[ 3 ] = 1;

        (void) SolveCubic(coeffs, s);

        /* ... and take the one real solution ... */

        z = s[ 0 ];

        /* ... to build two quadric equations */

        u = z * z - r;
        v = 2 * z - p;

        if (IsZero(u))
            u = 0;
        else if (u > 0)
            u = sqrt(u);
        else
            return 0;

        if (IsZero(v))
            v = 0;
        else if (v > 0)
            v = sqrt(v);
        else
            return 0;

        coeffs[ 0 ] = z - u;
        coeffs[ 1 ] = q < 0 ? -v : v;
        coeffs[ 2 ] = 1;

        num = SolveQuadric(coeffs, s);

        coeffs[ 0 ]= z + u;
        coeffs[ 1 ] = q < 0 ? v : -v;
        coeffs[ 2 ] = 1;

        num += SolveQuadric(coeffs, s + num);
    }

    /* resubstitute */

    sub = 1.0/4 * A;

    for (i = 0; i < num; ++i)
        s[ i ] -= sub;

    return num;
}

int Solvepoly(int order,DBL *c,DBL *s)
{
  Poly  sseq[MAX_ORDER];
  DBL min, max;
  int i,nroots, nchanges, np, atmin, atmax;


  for (i =order; i >= 0; i--) sseq[0].coef[i]=c[i]; // trasferisco i coeff.

  np = buildsturm(order, sseq);

  nroots = numroots(np, sseq, &atmin, &atmax);

  if (nroots == 0) return(0);

  min = 0.0;
  atmin = numchanges(np, sseq, min);

  max = 1.0;
  nchanges = numchanges(np, sseq, max);
  for (i = 0; nchanges != atmax && i != MAXPOW; i++)
  {
    max *= 10.0;
    nchanges = numchanges(np, sseq, max);
  }
  if (nchanges != atmax)
  {
    //printf("solve: unable to bracket all positive roots\n");
    atmax = nchanges;
  }
  nroots = atmin - atmax;

  /*
  * perform the bisection.
  */

  if (nroots==0) return(0);
  sbisect(np, sseq, min, max, atmin, atmax, s);
  return(nroots);

}
