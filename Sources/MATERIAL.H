#define MINX	-10000
#define MINY	-10000
#define MINZ	-10000

#define MAXSIZE 267
#define RNDMASK 0x7FFF
#define RNDDIVISOR (DBL) RNDMASK
#define NUMBER_OF_WAVES 10
#define SINTABSIZE 1000

#define FLOOR(x) ((x) >= 0.0 ? floor(x) : (0.0 - floor(0.0 - (x)) - 1.0))
#define FABS(x) ((x) < 0.0 ? (0.0 - x) : (x))
#define SCURVE(a) ((a)*(a)*(3.0-2.0*(a)))
#define REALSCALE ( 2.0 / 65535.0 )
#define Hash3d(a,b,c) Hashtable[(int)(Hashtable[(int)(Hashtable[(int)((a) & 0xfffL)] \
						 ^ ((b) & 0xfffL))] ^ ((c) & 0xfffL))]
#define Hash2d(a,b) Hashtable[(int)(Hashtable[(int)((a) & 0xfffL)] ^ ((b) & 0xfffL))]
#define Hash1d(a,b) Hashtable[(int)(a) ^ ((b) & 0xfffL)]
#define INCRSUM(m,s,x,y,z)	((s)*(Rtable[m]*0.5		\
					+ Rtable[m+1]*(x)	\
					+ Rtable[m+2]*(y)	\
					+ Rtable[m+3]*(z)))

#define INCRSUMP(mp,s,x,y,z) ((s)*((mp[0])*0.5 + (mp[1])*(x) + (mp[2])*(y) + (mp[3])*(z)))
