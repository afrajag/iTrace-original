# IBM Makefile per I-TRACE! 0.8 lambda (C) 1995 EYE Soft
# Watcom Version 10.0a.

CMODEL  =f
#LIB     =C:\LANGUAGE\WATCOM\LIB386
CC      =wpp386
OBJ     =obj
SOR     =cpp
#MACHINE_OBJ    = ibm.$(OBJ)

LINKER  =wlink

# Use Watcom suggested "performance" options.
CFLAGS  =/m$(CMODEL) /j /ei /fh /d2
#CFLAGS  =/m$(CMODEL) /j /ei /fh /oneatx /5r -fp5
.cpp.obj :
          $(CC) $(CFLAGS) $*.cpp
#-oxamt $*.cpp

F1 = i-trace.$(OBJ) atmosph.$(OBJ) bounds.$(OBJ) boxes.$(OBJ) bump.$(OBJ)
F2 = coni.$(OBJ) csg.$(OBJ) dischi.$(OBJ) expr.$(OBJ) grid.$(OBJ)
F3 = init.$(OBJ) main.$(OBJ) mapping.$(OBJ) pattern.$(OBJ) messaggi.$(OBJ)
F4 = parse.$(OBJ) piani.$(OBJ) quadric.$(OBJ) roots.$(OBJ) map.$(OBJ)
F5 = sfere.$(OBJ) shade.$(OBJ) material.$(OBJ) token.$(OBJ) tori.$(OBJ)
F6 = tracray.$(OBJ) trasf.$(OBJ) triangle.$(OBJ) tubi.$(OBJ) vettori.$(OBJ)
F7 = trace.$(OBJ) reflect.$(OBJ) refract.$(OBJ) parsemat.$(OBJ) camera.$(OBJ)
F8 = memory.$(OBJ) poly.$(OBJ) nurbs.$(OBJ) surf_rev.$(OBJ) path.$(OBJ) clip.$(OBJ)
F9 = hf.$(OBJ) ambient.$(OBJ) ambcomp.$(OBJ) extrusio.$(OBJ) tga.$(OBJ) blob.$(OBJ)
F10 = cook.$(OBJ) phong.$(OBJ) bezier.$(OBJ) warps.$(OBJ)
F11 = sampling.$(OBJ) tree.$(OBJ) bmp.$(OBJ)
#$(MACHINE_OBJ)

ITROBJS = $(F11) $(F1) $(F2) $(F3) $(F4) $(F5) $(F6) $(F7) $(F8) $(F9) $(F10)

# I-TRACE! Specific Dependencies
#
i-trace.exe : $(ITROBJS)
               $(LINKER) @debug.lnk

#
# Specific module/header dependencies for I-TRACE! :
#

i-trace.$(OBJ) : i-trace.$(SOR) tipi.h itrproto.h vettori.h tga.h

atmosph.$(OBJ) : atmosph.$(SOR) tipi.h itrproto.h vettori.h

bounds.$(OBJ) : bounds.$(SOR) tipi.h itrproto.h vettori.h grid.h bounds.h

boxes.$(OBJ) : boxes.$(SOR) tipi.h itrproto.h vettori.h

bump.$(OBJ) : bump.$(SOR) tipi.h itrproto.h vettori.h material.h

coni.$(OBJ) : coni.$(SOR) tipi.h itrproto.h vettori.h

csg.$(OBJ) : csg.$(SOR) tipi.h itrproto.h vettori.h

dischi.$(OBJ) : dischi.$(SOR) tipi.h itrproto.h vettori.h

expr.$(OBJ) : expr.$(SOR) tipi.h itrproto.h

grid.$(OBJ) : grid.$(SOR) tipi.h itrproto.h vettori.h grid.h bounds.h

init.$(OBJ) : init.$(SOR) tipi.h itrproto.h vettori.h

main.$(OBJ) : main.$(SOR) tipi.h itrproto.h vettori.h tga.h

mapping.$(OBJ) : mapping.$(SOR) tipi.h itrproto.h vettori.h

pattern.$(OBJ) : pattern.$(SOR) tipi.h itrproto.h vettori.h material.h

messaggi.$(OBJ) : messaggi.$(SOR) tipi.h itrproto.h vettori.h

parse.$(OBJ) : parse.$(SOR) tipi.h itrproto.h vettori.h material.h

piani.$(OBJ) : piani.$(SOR) tipi.h itrproto.h vettori.h

quadric.$(OBJ) : quadric.$(SOR) tipi.h itrproto.h vettori.h

roots.$(OBJ) : roots.$(SOR) tipi.h itrproto.h

sfere.$(OBJ) : sfere.$(SOR) tipi.h itrproto.h vettori.h

shade.$(OBJ) : shade.$(SOR) tipi.h itrproto.h vettori.h grid.h bounds.h

material.$(OBJ) : material.$(SOR) tipi.h itrproto.h vettori.h material.h

token.$(OBJ) : token.$(SOR) tipi.h itrproto.h vettori.h

tori.$(OBJ) : tori.$(SOR) tipi.h itrproto.h vettori.h

tracray.$(OBJ) : tracray.$(SOR) tipi.h itrproto.h vettori.h

trasf.$(OBJ) : trasf.$(SOR) tipi.h itrproto.h vettori.h

triangle.$(OBJ) : triangle.$(SOR) tipi.h itrproto.h vettori.h

tubi.$(OBJ) : tubi.$(SOR) tipi.h itrproto.h vettori.h

vettori.$(OBJ) : vettori.$(SOR) tipi.h itrproto.h vettori.h

trace.$(OBJ) : trace.$(SOR) tipi.h itrproto.h vettori.h tga.h

reflect.$(OBJ) : reflect.$(SOR) tipi.h itrproto.h vettori.h material.h

refract.$(OBJ) : refract.$(SOR) tipi.h itrproto.h vettori.h material.h

memory.$(OBJ) : memory.$(SOR) tipi.h itrproto.h vettori.h

poly.$(OBJ) : poly.$(SOR) tipi.h itrproto.h vettori.h

nurbs.$(OBJ) : nurbs.$(SOR) tipi.h itrproto.h vettori.h

surf_rev.$(OBJ) : surf_rev.$(SOR) tipi.h itrproto.h vettori.h

path.$(OBJ) : path.$(SOR) tipi.h itrproto.h vettori.h

extrusio.$(OBJ) : extrusio.$(SOR) tipi.h itrproto.h vettori.h

clip.$(OBJ) : clip.$(SOR) tipi.h itrproto.h vettori.h

tga.$(OBJ) : tga.$(SOR) tipi.h itrproto.h vettori.h tga.h

ambient.$(OBJ) : ambient.$(SOR) ambient.h tipi.h itrproto.h vettori.h

ambcomp.$(OBJ) : ambcomp.$(SOR) ambient.h tipi.h itrproto.h vettori.h

hf.$(OBJ) : hf.$(SOR) tipi.h itrproto.h vettori.h

blob.$(OBJ) : blob.$(SOR) tipi.h itrproto.h vettori.h

cook.$(OBJ) : cook.$(SOR) tipi.h itrproto.h vettori.h

phong.$(OBJ) : phong.$(SOR) tipi.h itrproto.h vettori.h

bezier.$(OBJ) : bezier.$(SOR) tipi.h itrproto.h vettori.h

warps.$(OBJ) : warps.$(SOR) tipi.h itrproto.h vettori.h

camera.$(OBJ) : camera.$(SOR) tipi.h itrproto.h vettori.h

map.$(OBJ) : map.$(SOR) tipi.h itrproto.h vettori.h

parsemat.$(OBJ) : parsemat.$(SOR) tipi.h itrproto.h vettori.h material.h

tree.$(OBJ) : tree.$(SOR) tipi.h itrproto.h vettori.h

sampling.$(OBJ) : sampling.$(SOR) tipi.h itrproto.h vettori.h

bmp.$(OBJ) : bmp.$(SOR) tipi.h itrproto.h vettori.h bmp.h
