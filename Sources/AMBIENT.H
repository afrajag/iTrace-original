/* Copyright (c) 1991 Regents of the University of California */

/* SCCSid "@(#)ambient.h 2.4 8/10/92 LBL" */

/*
 * Common definitions for interreflection routines.
 */

/*
 * Since we've defined our vectors as float below to save space,
 * watch out for changes in the definitions of VCOPY() and DOT()
 * and don't pass these vectors to fvect routines.
 */
typedef struct ambrec {
        Vettore pos;          /* position in space */
        Vettore dir;          /* normal direction */
        int  lvl;               /* recursion level of parent ray */
        DBL  weight;          /* weight of parent ray */
        DBL  rad;             /* validity radius */
        Tipocolore  val;             /* computed ambient value */
        Vettore gpos;         /* gradient wrt. position */
        Vettore gdir;         /* gradient wrt. direction */
        struct ambrec  *next;   /* next in list */
}  AMBVAL;                      /* ambient value */

extern Tipocolore  ambval;           /* global ambient component */
extern DBL  ambacc;          /* ambient accuracy */
extern int  ambres;             /* ambient resolution */
extern int  ambdiv;             /* number of divisions for calculation */
extern int  ambssamp;           /* number of super-samples */
extern int  ambounce;           /* number of ambient bounces */
extern DBL  maxarad;         /* maximum ambient radius */
extern DBL  minarad;         /* minimum ambient radius */

#define  AVGREFL        0.5     /* assumed average reflectance */
