#define voxel2x(g,x) ((x) * g->Voxsize[X] + g->Min[X])
#define voxel2y(g,y) ((y) * g->Voxsize[Y] + g->Min[Y])
#define voxel2z(g,z) ((z) * g->Voxsize[Z] + g->Min[Z])
/*
 * And vice-versa.
 */
#define x2voxel(g,x) (((x) - g->Min[X]) / g->Voxsize[X])
#define y2voxel(g,y) (((y) - g->Min[Y]) / g->Voxsize[Y])
#define z2voxel(g,z) (((z) - g->Min[Z]) / g->Voxsize[Z])
