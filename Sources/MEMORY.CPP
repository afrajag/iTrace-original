#include "tipi.h"
#include "itrproto.h"
#include "vettori.h"

extern Mondo *World;
extern Osservatore *Oss;
extern Punt_int Hits;
extern unsigned long int *rand_gen;
extern int num_rand;
extern unsigned long int lmalloc,smalloc,tmalloc;

#define cancella(o)  if((o)!=NULL) free(o);

Puntmem Memory=NULL;

void *imalloc(int dim,char *Msg)
{
Puntmem tmp;

  tmp = (Puntmem)malloc(sizeof(Mem));
  tmp->Data = malloc(dim);
  if (tmp->Data==NULL)
    Messaggio(ERR,"(%d byte)%s",dim,Msg);
  tmp->Next = Memory;
  Memory = tmp;

  tmalloc=tmalloc+dim;
  if (dim>lmalloc) lmalloc=dim;
  if (dim<smalloc) smalloc=dim;

  return (Memory->Data);
}

void Addimalloc(void *data)
{
Puntmem tmp;

  tmp = (Puntmem)malloc(sizeof(Mem));
  tmp->Data = data;
  tmp->Next = Memory;
  Memory = tmp;
}


void destroy_grid(Puntgrid &g)
{
int i,j,k;
VoxData *act,*scan;

  if (World->Opt!=GRID)
    return;

  for (i=0; i<g->Nx; i++)
  {
    for (j=0; j<g->Ny; j++)
    {
      for (k=0; k<g->Nz; k++)
      {
        scan=g->Voxel[i][j][k];
        while(scan!=NULL)
        {
          act=scan;
          scan=scan->Next;
          cancella(act);
        }
      }
      free(g->Voxel[i][j]);
    }
    free(g->Voxel[i]);
  }
  free(g->Voxel);
}


void Freeall()
{
Puntmem Scan,tmp;

  cancella(rand_gen);
  num_rand=0;
  destroy_grid(World->Wgrid);

  Scan = Memory;
  while(Scan!=NULL)
  {
    cancella(Scan->Data);
    tmp=Scan->Next;
    cancella(Scan);
    Scan=tmp;
  }
  Memory=NULL;
  Oss=NULL;
  World=NULL;
}


unsigned Memoria_libera()
{
#ifdef __WATCOMC__
union REGS regs;
struct SREGS sregs;
meminfo MemInfo;

  regs.x.eax = 0x00000500;
  memset( &sregs, 0, sizeof(sregs) );
  sregs.es = FP_SEG( &MemInfo );
  regs.x.edi = FP_OFF( &MemInfo );

  int386x( DPMI_INT, &regs, &regs, &sregs );
  return MemInfo.LargestBlockAvail;
#else
 return 0;
#endif
}

