extern DBL Tempv;
extern int max_ric;

#define check_max_ricorsione(a) max_ric=(a>max_ric ? a : max_ric)


#define sqr(a) ((a)*(a))

#define Subvet(r,V1,V2) { (r)[X]=(V1)[X]-(V2)[X]; \
                          (r)[Y]=(V1)[Y]-(V2)[Y]; \
                          (r)[Z]=(V1)[Z]-(V2)[Z]; }

#define Addvet(r,V1,V2) { (r)[X]=(V1)[X]+(V2)[X]; \
                          (r)[Y]=(V1)[Y]+(V2)[Y]; \
                          (r)[Z]=(V1)[Z]+(V2)[Z]; }

#define Scaprd(V1,V2) ( (V1)[X]*(V2)[X] + (V1)[Y]*(V2)[Y] + (V1)[Z]*(V2)[Z] )

#define Mulvet(r,s,v) { (r)[X]=(v)[X]*s; \
                        (r)[Y]=(v)[Y]*s; \
                        (r)[Z]=(v)[Z]*s; }

#define Assinvvet(d,s) { (d)[X]=-(s)[X]; \
                         (d)[Y]=-(s)[Y]; \
                         (d)[Z]=-(s)[Z]; }

#define Addmulvet(r,sa,s,sb) { (r)[X]=(sb)[X]*(s); \
                               (r)[Y]=(sb)[Y]*(s); \
                               (r)[Z]=(sb)[Z]*(s); \
                               (r)[X]=(r)[X]+(sa)[X];    \
                               (r)[Y]=(r)[Y]+(sa)[Y];    \
                               (r)[Z]=(r)[Z]+(sa)[Z];    }

#define Invvet(v)     { (v)[X]=-(v)[X]; \
                        (v)[Y]=-(v)[Y]; \
                        (v)[Z]=-(v)[Z]; }


#define Lungvet(v) ( sqrt(Scaprd(v,v)) )

#define Normalizza(v) { Tempv=Lungvet(v);     \
                        (v)[X]=(v)[X]/Tempv;  \
                        (v)[Y]=(v)[Y]/Tempv;  \
                        (v)[Z]=(v)[Z]/Tempv;  }

#define Vetprd(r,V1,V2) { (r)[X]=(V1)[Y]*(V2)[Z]-(V1)[Z]*(V2)[Y]; \
                          (r)[Y]=(V1)[Z]*(V2)[X]-(V1)[X]*(V2)[Z]; \
                          (r)[Z]=(V1)[X]*(V2)[Y]-(V1)[Y]*(V2)[X]; }


#define Assvet(Vetd,Vets) { (Vetd)[X]=(Vets)[X]; \
                            (Vetd)[Y]=(Vets)[Y]; \
                            (Vetd)[Z]=(Vets)[Z]; }


#define Combvett(Vr,a,Va,b,Vb) { (Vr)[X]=(a)*(Va)[X]+(b)*(Vb)[X]; \
                                 (Vr)[Y]=(a)*(Va)[Y]+(b)*(Vb)[Y]; \
                                 (Vr)[Z]=(a)*(Va)[Z]+(b)*(Vb)[Z]; }

#define Segno(v) ( (fabs((DBL)v)/((DBL)v)) )


#define Assvet4d(Vetd,Vets) { (Vetd)[X]=(Vets)[X]; \
                              (Vetd)[Y]=(Vets)[Y]; \
                              (Vetd)[Z]=(Vets)[Z]; \
                              (Vetd)[W]=(Vets)[W]; }

/*  COLORI */

#define bright(c)   ( .263*(c)[R]+.655*(c)[G]+.082*(c)[B] )
#define mbright(c1,c2)   ( .263*(c1)[R]*(c2)[R]+.655*(c1)[G]*(c2)[G]+.082*(c1)[B]*(c2)[B] )

#define copycolor(c1,c2) { (c1)[R]=(c2)[R]; \
                           (c1)[G]=(c2)[G]; \
                           (c1)[B]=(c2)[B]; \
                           (c1)[F]=(c2)[F]; \
                           (c1)[T]=(c2)[T]; }

#define addcolor(r,c) { (r)[R]=(r)[R]+(c)[R]; \
                        (r)[G]=(r)[G]+(c)[G]; \
                        (r)[B]=(r)[B]+(c)[B]; }

#define setcolor(c,r,g,b,f,t) { (c)[R]=(r); \
                                (c)[G]=(g); \
                                (c)[B]=(b); \
                                (c)[F]=(f); \
                                (c)[T]=(t); }

#define scalecolor(c,b)   { (c)[R]*=(b); \
                            (c)[G]*=(b); \
                            (c)[B]*=(b); }
