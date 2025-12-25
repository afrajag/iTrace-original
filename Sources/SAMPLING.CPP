#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Mondo *World;

void multisamp(DBL t[],int n,DBL r)      /* convert 1-dimensional sample to N dimensions */
{
int i,j,k,ti[8];
DBL s;

  i = n;
  while (i-- > 0)
    ti[i] = 0;
  j = 8;
  while (j--)
  {
    k = s = r*(1<<n);
    r = s - k;
    i = n;
    while (i-- > 0)
      ti[i] += ti[i] + ((k>>i) & 1);
  }
  i = n;
  while (i-- > 0)
    t[i] = 1./256. * ti[i];
}

void Init_strata(Punt_strata &s,int n)
{
int i,j;

  s=(Strata *)imalloc(n*sizeof(Strata),"Memoria non sufficiente per lo stratified sampling");
  for(i=0;i<MAX_STRAT_DIM;i++)
    for(j=0;j<n;j++)
      s[j][i]=j;
}

void Shuffle_strata(Punt_strata &s,int n)
{
int i,j,i1,i2,tmp;

  if (n==MAX_STRAT_DIM)
  {
    for(i=0;i<MAX_STRAT_DIM;i++)
    {
      for(j=0;j<World->Nsamp;j++)
      {
        i1=(nrand()-EPSILON)*World->Nsamp;
        i2=(nrand()-EPSILON)*World->Nsamp;
        tmp=s[i1][i];
        s[i1][i]=s[i2][i];
        s[i2][i]=tmp;
      }
    }
  }
  else
  {
    for(j=0;j<World->Nsamp;j++)
    {
      i1=(nrand()-EPSILON)*World->Nsamp;
      i2=(nrand()-EPSILON)*World->Nsamp;
      tmp=s[i1][n];
      s[i1][n]=s[i2][n];
      s[i2][n]=tmp;
    }
  }
}
