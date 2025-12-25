typedef struct TGAHeader
{
  unsigned char idlen,cmap,tipo;
  unsigned char cmapstart_lo,cmapstart_hi,cmaplen_lo,cmaplen_hi;
  unsigned char cmapdepth;
  unsigned char xorg_lo,xorg_hi,yorg_lo,yorg_hi;
  unsigned char larg_lo,larg_hi,alt_lo,alt_hi;
  unsigned char bpp,desc;
}TGAHeader;

