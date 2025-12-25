#define  max(a,b) ( (a>=b) ? a : b )
#define  min(a,b) ( (a<=b) ? a : b )

long filelength(FILE *f);

#ifdef _linux_
  void sound(int);
  void nosound(void);
  void delay(int);
  int kbhit(void);
  char* strupr(char*);
#endif

#ifdef _MSC_VER
  void sound(int);
  void nosound(void);
  void delay(int);
  int kbhit(void);
  char* strupr(char*);
  int access(char *path,int mode);
#endif

// ambient

void Radambient(Tipocolore acol,Raggio *Ray,Intersezione Intersez,Vettore Normale,DBL intens);
void setambient();

//prototipi di atmosph.cpp

void Arcobaleno(Raggio Ray,Intersezione Int,Tipocolore Colore);
void Mist(Raggio Ray,Intersezione Int,Tipocolore Colore);
void Fog(Intersezione Int,Tipocolore Col);
void Scatter(Raggio Ray,Intersezione Int,Tipocolore Colore);

//prototipi di bezier.cpp

void Init_Bezier_patch(Tipoprimitiva &Prim);
void Parse_Bezier_patch(Tipoprimitiva &Prim);

//prototipi di blob.cpp

void Init_blob(Tipoprimitiva &Prim);
void Parse_blob(Tipoprimitiva &Prim);
void Assegna_bounding_blob(Tipoprimitiva Prim);
byte Intersezioni_blob(Raggio Ray,Tipoprimitiva Obj_blob,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
boolean Dentro_blob(Vettore Pos,Tipoprimitiva Prim);
void Normale_blob(Vettore Pos,Tipoprimitiva Prim,Vettore Normale);

//prototipi di bmp.cpp

void Load_BMP(Image &Immagine);

//prototipi di bounds.cpp

void Trasforma_bounding(Tipoprimitiva Prim);
int BoundsIntersect(Raggio ray,Vettore Min,Vettore Max ,DBL mindist,DBL &maxdist);

//prototipi di boxes.cpp

void Init_box(Tipoprimitiva &Prim);
void Parse_box(Tipoprimitiva &Prim);
byte Intersezioni_box(Raggio Ray,Tipoprimitiva Obj_box,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_box(Tipoprimitiva Prim);
boolean Dentro_box(Vettore Pos,Tipoprimitiva Prim);
void Normale_box(Vettore Pos,Tipoprimitiva obj,Vettore Normale);

// prototipi di bump.cpp

DBL Ripples_bump(Vettore Pos,Tipobump Bump,Vettore Normal);
DBL Waves_bump(Vettore Pos,Tipobump Bump,Vettore Normal);
DBL Bumps_bump(Vettore Pos,Tipobump Bump,Vettore Normal);
DBL Dents_bump(Vettore Pos,Tipobump Bump,Vettore Normal);
DBL Wrinkles_bump(Vettore Pos,Tipobump Bump,Vettore Normal);
DBL Pattern_bump(Vettore Pos,Tipobump Bump,Vettore Normal);

// prototipi di camera.cpp

void InitJitter();
void Initialize_camera();
void focus_blur_ray(Raggio &Ray,int Samples);
void UnitCirclePoint(Vettore Pnt,int Sample);
int Create_ray(int x,int y,Raggio &Ray);

// prototipi di clip.cpp

byte Intersezioni_Clip(Raggio Ray,Tipoprimitiva Obj,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);

// prototipi di colori.cpp

/*
void Palette_init();
void Scegli_colore(byte &Color,byte Red,byte Green,byte Blue);
void What_color(byte &Color,byte Red,byte Green,byte Blue);
void Hsv_to_rgb(DBL Hue,DBL Sat,DBL Val,byte &Red,byte &Green,byte &Blue);
void Rgb_to_hsv(byte Red,byte Green,byte Blue,DBL &Hue,DBL &Sat,DBL &Val);
*/

// prototipi di coni.cpp

void Init_cono(Tipoprimitiva &Prim);
void Parse_cono(Tipoprimitiva &Prim);
byte Intersezioni_cono(Raggio Ray,Tipoprimitiva Obj_cono,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_cono(Tipoprimitiva Prim);
boolean Dentro_cono(Vettore Pos,Tipoprimitiva Prim);
void Normale_cono(Vettore Pos,Tipoprimitiva obj,Vettore Normale);

// prototipi di cook.cpp

void Cook_shader(Tipocolore Colore,Shader_struct *S);

// prototipi di csg.cpp

byte Intersezioni_intersezione(Raggio Ray,Tipoprimitiva Obj_CSG,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
byte Intersezioni_fusione(Raggio Ray,Tipoprimitiva Obj_CSG,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
byte Intersezioni_unione(Raggio Ray,Tipoprimitiva Obj_CSG,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_CSG(Tipoprimitiva Prim);
boolean Dentro_oggetto(Vettore Pos,Tipoprimitiva Sub_prim,Tipoprimitiva Prim);
boolean Dentro_CSG(Vettore Pos,Tipoprimitiva Sub_prim,Tipoprimitiva Prim);

//prototipi di destroy.cpp

void *imalloc(int dim,char *Msg);
void Addimalloc(void *data);
void Freeall();
unsigned Memoria_libera();

// prototipi di dischi.cpp

void Init_disco(Tipoprimitiva &Prim);
void Parse_disco(Tipoprimitiva &Prim);
byte Intersezioni_disco(Raggio Ray,Tipoprimitiva Obj_disco,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_disco(Tipoprimitiva Prim);
void Normale_disco(Vettore Pos,Tipoprimitiva obj,Vettore Normale);

// prototipi di expr.cpp

int Calcola(char espr[],DBL &Valore, Vettore4d Vec,char *s,int &i);

//prototipi di extrusio.cpp

void Init_lin_extrusion(Tipoprimitiva &Prim);
void Parse_lin_extrusion(Tipoprimitiva &Prim);


// prototipi di grid.cpp

void AllocaGrid(Puntgrid &Actgrid);
boolean De_union(Tipoprimitiva &Prim);
void Separa_liste(Tipoprimitiva &Prim);
void DimGrid(Grid *Actgrid);
void AllocaVoxel(Grid *Actgrid);
void InitGrid(Grid *Actgrid);
void Ricerca_intersezione_Grid(Raggio Ray);


// prototipi di hf.cpp

void Calc_Norm_hf(Tipoprimitiva Prim);
void Init_hf(Tipoprimitiva &Prim);
void Parse_hf(Tipoprimitiva &Prim);
byte Intersezioni_hf(Raggio Ray,Tipoprimitiva hf,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_hf(Tipoprimitiva Prim);
boolean Dentro_hf(Vettore Pos,Tipoprimitiva Prim);
void Normale_hf(Vettore Pos,Tipoprimitiva Prim,Vettore Normale);


// prototipi di init.cpp

void Initconst();

//  prototipi di i-trace!.cpp

void reset_var();
void accumulate_var();

// prototipi di main.cpp

void WriteRST(int Frame,int Sub_frame,int Linea);
void Mainloop(int argc,char *argv[]);
void Mainloop_animato(int argc,char *argv[]);
void Command_line(int argc,char *argv[]);
void Parse_cml(char *Opzione);

// prototipi di mapping.cpp

void Load_image(Image &Immagine);
int Image_map_planare_text(Vettore Pos,Image &Ima,Tipocolore Col_sup,int index);
int Image_map_sferica_text(Vettore Pos,Image &Ima,Tipocolore Col_sup,int index);
int Image_map_cilindrica_text(Vettore Pos,Image &Ima,Tipocolore Col_sup,int index);
void Image_map_bump(Vettore Pos,Image &Ima,Vettore Normale);

// prototipi di map.cpp

void Insert_map(Tipomap &map,DBL ind,mapval val,int tipo);
void Init_colormap();
void Correct_patt_val(DBL &val,Puntpattstruct Patt);
void Computecolor(Tipocolore Col_sup,Puntmap Map,int num,DBL Value);
void Init_slopemap();
DBL Computeslope(Puntmap Map,int num,DBL Value);
void Init_patternmap();
void Init_normalmap();
void Search_in_map(DBL Value,Puntmap Map,int num,Puntmap &prev,Puntmap &cur);

// prototipi di material.cpp

void Initialize_noise ();
void Inittexturetable();
void Initrtable();
int Rv(Vettore v);
int Crc16(register char *Buf, register int Count);
DBL Noise(DBL x, DBL y,DBL z);
void Dnoise(Vettore Result,DBL x,DBL y,DBL z);
DBL Turbulence (DBL x,DBL y,DBL z,DBL Omega,DBL Lambda,int Octaves);
void Dturbulence (Vettore Result,DBL x,DBL y,DBL z,DBL Omega,DBL Lambda,int Octaves);
DBL Cycloidal (DBL Value);
DBL Triangle_wave (DBL Value);
int Check_obj_opacity(Tipoprimitiva Prim);

// prototipi di messaggi.cpp

void Messaggio(int tipo,char *format, ...);
void Statistiche();
void Statistiche_globali();
void Aggiorna_statistiche();
void Titolo();
void Usage();


// prototipi di nurbs.cpp

void Init_nurbs(Tipoprimitiva &Prim);
void Parse_nurbs(Tipoprimitiva &Prim);
void Addimalloc_nurb(NurbSurface_prim *n);
void AllocNurb( NurbSurface_prim * n, DBL * ukv, DBL * vkv );
void FreeNurb( NurbSurface_prim * n );
void Nurbs_to_tri( NurbSurface_prim * n, DBL tolerance, boolean dirflag, long level,Tipoprimitiva &lista );
void GetNormal( NurbSurface_prim * n, long indV, long indU );

// prototipi di parse.cpp

Tipotoken Get_token();
void Unget_token();
DBL Parse_float();
int Parse_string_or_color(Tipocolore Col_vect,char *s);
char *Parse_string();
void Parse_vector2d(Vettore Vector);
void Parse_vector(Vettore Vector);
void Parse_vector4d(Vettore4d v);
int Parse_colore(Tipocolore Col_vect);
void Parse_knots(DBL *kv,int n);
void Parse_transform(Punttrasf Tra);
void Parse_matrix(Trasformazione &Tra);
int Cerca_path(char *nome);
void Init_world();
void Init_camera(Puntoss &O);
void Parse_oggetto(Tipoprimitiva &Prim);
void Parse_CSG(Tipoprimitiva &Prim,Tipooperazione Op);
void Parse_camera(Puntoss &O);
void Parse_luce(Tipofonte &Luci);
void Parse_obj_modifier(Tipoprimitiva &Prim);
void Parse_file();
void Parse_file_ini();
void Barra(long int Act,long int Tot);
int Check_define(char *s);
int Exist_define(char *Nome,int &num);

// prototipi di parsemat.cpp

void Add_trasf_to_Prim(Tipoprimitiva &Prim,Trasformazione Tmp);

void Alloc_pattern(Puntpattern &Patt);
void Init_pattern(Puntpattern &Patt);
void Copy_pattern(Puntpattern &dest,Puntpattern src);
int Parse_colormap(Puntmap &Cmap);
int Parse_pattern_map(Puntmap &Cmap);
void Parse_pattern(Puntpattern &OPatt);

void Alloc_normal(Puntbump &Bump);
void Init_normal(Puntbump &Bump);
void Copy_normal(Puntbump &dest,Puntbump src);
int Parse_slopemap(Puntmap &Cmap);
int Parse_normal_map(Puntmap &Cmap);
void Parse_normal(Puntbump &OBump);

void Alloc_finish(Puntfinish &Fin);
void Init_finish(Puntfinish &Fin);

void Alloc_material(Punttile &Text);
void Link_mat_to_Prim(Tipoprimitiva &Prim,Punttile Text,boolean Def);
void Copy_tile(Punttile dest,Punttile src);
void Parse_tile(Punttile &Text);
void Parse_material(Punttile &Text);
void Parse_pattern(Puntpattern &OPatt);
void Parse_finish(Puntfinish &Fin);


// prototipi di path.cpp

void Trace_light(Raggio Ray,Tipofonte Punt_luc);
void Shade_Path(Intersezione Intersez,Raggio Ray,Tipocolore Colore);

// prototipi di pattern.cpp

DBL Agate_patt(Vettore Pos,Puntpattstruct Patt);
DBL Bozo_patt(Vettore Pos,Puntpattstruct Patt);
DBL Brick_patt(Vettore Pos,Puntpattstruct Patt);
DBL Brick2_patt(Vettore Pos,Puntpattstruct Patt);
DBL Checker_patt(Vettore Pos,Puntpattstruct Patt);
DBL Circles_patt(Vettore Pos,Puntpattstruct Patt);
DBL Gradient_patt(Vettore Pos,Puntpattstruct Patt);
DBL Granito_patt(Vettore Pos,Puntpattstruct Patt);
DBL Hexagon_patt(Vettore Pos,Puntpattstruct Patt);
DBL Leopard_patt(Vettore Pos,Puntpattstruct Patt);
DBL Mandel_patt(Vettore Pos,Puntpattstruct Patt);
DBL Marble_patt(Vettore Pos,Puntpattstruct Patt);
DBL Onion_patt(Vettore Pos,Puntpattstruct Patt);
DBL Painted_patt(Vettore Pos,Puntpattstruct Patt);
DBL Radial_patt(Vettore Pos,Puntpattstruct Patt);
DBL Spotted_patt(Vettore Pos,Puntpattstruct Patt);
DBL Wood_patt(Vettore Pos,Puntpattstruct Patt);

DBL Ripples_patt(Vettore Pos,Puntpattstruct Patt);
DBL Waves_patt(Vettore Pos,Puntpattstruct Patt);
DBL Dents_patt(Vettore Pos,Puntpattstruct Patt);
DBL Wrinkles_patt(Vettore Pos,Puntpattstruct Patt);

// prototipi di phong.cpp

void Phong_shader(Tipocolore Colore,Shader_struct *S);


// prototipi di piani.cpp

void Init_piano(Tipoprimitiva &Prim);
void Parse_piano(Tipoprimitiva &Prim);
byte Intersezioni_piano(Raggio Ray,Tipoprimitiva Obj_piano,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_piano(Tipoprimitiva Prim);
boolean Dentro_piano(Vettore Pos,Tipoprimitiva Prim);
void Normale_piano(Vettore Pos,Tipoprimitiva obj,Vettore Normale);

// prototipi di poly.cpp

void Init_poligono(Tipoprimitiva &Prim);
void Parse_poligono(Tipoprimitiva &Prim);
byte Intersezioni_poligono(Raggio Ray,Tipoprimitiva Obj_pol,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_poligono(Tipoprimitiva Prim);
void Normale_poligono(Vettore Pos,Tipoprimitiva obj,Vettore Normale);

// prototipi di quadric.cpp

void Init_quadrica(Tipoprimitiva &Prim);
void Parse_quadrica(Tipoprimitiva &Prim);
byte Intersezioni_quadrica(Raggio Ray,Tipoprimitiva Obj_quad,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_quadrica(Tipoprimitiva Prim);
boolean Dentro_quadrica(Vettore Pos,Tipoprimitiva Prim);
void Normale_quadrica(Vettore Pos,Tipoprimitiva Prim,Vettore Normale);

// prototipi di reflect.cpp

void Create_reflection_dir(Vettore Vistadir,Vettore Normale,Vettore Direzione);
void Trova_assi(Vettore Asse,Vettore Asseu,Vettore Assev);
void Distribuisci(Vettore Direzione,DBL value);
void Do_reflection(Tipocolore Colore,Raggio Ray,Intersezione Intersez,Vettore Normale);

// prototipi di refract.cpp

void Refresh_ior(Intersezione Intersez);
void Seleziona_ior(DBL &Actual_ior,DBL &Next_ior,Intersezione Intersez);
DBL Do_refraction(Tipocolore Colore,Raggio Ray,Intersezione Intersez,Vettore Normale);

// prototipi di roots.cpp

int buildsturm(int ord,Poly *sseq);
int numroots(int np,Poly *sseq,int *atneg,int *atpos);
int numchanges(int np,Poly *sseq,DBL a);
void sbisect(int np,Poly *sseq,DBL min,DBL max,int atmin,int atmax,DBL *roots);
DBL evalpoly (int ord,DBL *coef,DBL x);
int modrf(int ord,DBL *coef,DBL a,DBL b,DBL *val);
int SolveQuadric(DBL c[3],DBL s[2]);
int SolveCubic(DBL c[4],DBL s[3]);
int SolveQuartic(DBL c[5],DBL s[4],boolean Sturmflag);
int Solvepoly(int order,DBL *c,DBL *s);


// prototipi di sampling.cpp

void multisamp(DBL t[],int n,DBL r);
void Init_strata(Punt_strata &s,int n);
void Shuffle_strata(Punt_strata &s,int n);


// prototipi di sfere.cpp

void Init_sfera(Tipoprimitiva &Prim);
void Parse_sfera(Tipoprimitiva &Prim);
byte Intersezioni_sfera(Raggio Ray,Tipoprimitiva Obj_sfera,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_sfera(Tipoprimitiva Prim);
boolean Dentro_sfera(Vettore Pos,Tipoprimitiva Prim);
void Normale_sfera(Vettore Pos,Tipoprimitiva Prim,Vettore Normale);

// prototipi di shade.cpp

DBL Spot_intens(Tipofonte Luc,Vettore Luc_ray);
void Assegna_text(Intersezione Intersez,Puntpattern Scanpattern,Tipocolore Col_sup,Tipocolore Filter_for_refr);
void Assegna_bump(Intersezione &Intersez,Puntbump Scanbump,Vettore Normale);
void Sceglitext(Intersezione &Intersez);
void Check_shadow_BF(Tipocolore Filtro,Tipoprimitiva &Cache_prim,Raggio Temp_ray,DBL Dist_luce);
void Check_shadow_Grid(Tipocolore Filtro,Tipoprimitiva &Cache_prim,Raggio Temp_ray,DBL Dist_luce);
void Shade_Ray(Intersezione Intersez,Raggio Ray,Tipocolore Colore);

//prototipi di surf_rev.cpp

void Init_surf_rev(Tipoprimitiva &Prim);
void Parse_surf_rev(Tipoprimitiva &Prim);

// prototipi di tga.cpp

void Load_TGA(Image &Immagine);

// prototipi di token.cpp

void Init_tabella();

// prototipi di tori.cpp

void Init_toro(Tipoprimitiva &Prim);
void Parse_toro(Tipoprimitiva &Prim);
void Assegna_bounding_toro(Tipoprimitiva Prim);
byte Intersezioni_toro(Raggio Ray,Tipoprimitiva Obj_toro,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
boolean Dentro_toro(Vettore Pos,Tipoprimitiva Prim);
void Normale_toro(Vettore Pos,Tipoprimitiva Prim,Vettore Normale);

// prototipi di trace.cpp

int Trace_anti_alias_adaptive();
int Trace_motion_blur(int argc,char *argv[]);
int Trace_distribuito();
int Trace();
int Trace_path();

// prototipi di tracray.cpp

void Elabora_intersez(Raggio Ray,Intersezione *Intersez,Tipocolore Col);
void Ricerca_intersezione_BF(Raggio Ray);
DBL Raytrace(Raggio &Ray,Tipocolore Colore);

//prototipi di trasf.cpp

void Trasf_init(Punttrasf &Trasf);
void Mat_tra(Mat3x3 Matd,Mat3x3 Mats);
void Mat_ident(Matrix &Matd);
void Mat_prd(Matrix &Matd,Matrix Mat1,Matrix Mat2);
void Mat_inv(Matrix &Matd,Matrix Mat);
void Componi_trasf(Trasformazione &Ris,Trasformazione &T1,Trasformazione &T2);
void Copia_trasf(Trasformazione &Td,Trasformazione &Ts);
void Trasforma_punto(Vettore Vetd,Matrix &Trasf,Vettore Vet);
void Trasforma_vettore(Vettore Vet,Matrix &Trasf);
void Trasforma_normale(Vettore Norm,Matrix &Trasf);
DBL Trasforma_raggio(Raggio &Ray,Matrix &Trasf);
void Componi_traslazione(Trasformazione &Trasf,Vettore Vet);
void Componi_scala(Trasformazione &Trasf,Vettore Vet);
void Componi_rotazione(Trasformazione &Trasf,Vettore Vet);
void Componi_rotazione_su_asse(Trasformazione &Trasf,Vettore Vet,DBL ang);
void Componi_matrix(Trasformazione &Trasf);

//prototipi di tree.cpp

int treepos3(Tipocolore Treepos,Vettore Pos);
void insert_in_tree(Punttree Tree,Tipocolore Col,Vettore Pos,Vettore Inc_dir);
void val_from_tree(Punttree Tree,Tipocolore Col,Tipocolore Treepos);
void Init_tree(Punttree &Tree);

// prototipi di triangle.cpp

void Init_triangolo(Tipoprimitiva &Prim);
void Parse_triangolo(Tipoprimitiva &Prim);
void Init_triangolo_phong(Tipoprimitiva &Prim);
void Parse_triangolo_phong(Tipoprimitiva &Prim);
byte Intersezioni_triangolo(Raggio Ray,Tipoprimitiva Obj_tri,Punt_int Hits,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_triangolo(Tipoprimitiva Prim);
void Normale_triangolo(Vettore Pos,Tipoprimitiva Prim,Vettore Normale);

// prototipi di tubi.cpp

void Init_tubo(Tipoprimitiva &Prim);
void Parse_tubo(Tipoprimitiva &Prim);
byte Intersezioni_tubo(Raggio Ray,Tipoprimitiva Obj_tubo,Punt_int Int,DBL Mindist,DBL Maxdist,boolean Tutte);
void Assegna_bounding_tubo(Tipoprimitiva Prim);
boolean Dentro_tubo(Vettore Pos,Tipoprimitiva Prim);
void Normale_tubo(Vettore Pos,Tipoprimitiva Prim,Vettore Normale);

// prototipi di vettori.cpp

void Trova_rotazione(Vettore Axis,Vettore Vet);
void Ordina(DBL &S1,DBL &S2);
void Scambia(DBL &S1,DBL &S2);
void HLS_to_RGB(Vettore4d sorg,Vettore4d dest);

// prototipi di Warps.cpp

void Warp_alloc(Puntwarp &Warpd);
void Warp_init(Puntwarp &Warpd,int Tipo);
void Copy_warp(Puntwarp &Warpd,Puntwarp &Warps);
void Copy_all_warp(Puntwarp &Warpd,Puntwarp &Warps);
void Componi_warp(Puntwarp &Warpd,Puntwarp &Warps);
void Warp_punto(Vettore Vetd,Puntwarp Warps ,Vettore Vets);

//EOF
