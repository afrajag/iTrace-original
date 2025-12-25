#define BM_FILETYPE     19778   // Identifica un file bitmap

typedef struct tagBITMAPINFOHEADER {
        unsigned int   size;          // byte necessari a memorizzare BITMAPINFOHEADER
        unsigned int   width;         // larghezza in pixel per l'immagine
        unsigned int   height;        // altezza        "           "
        unsigned short planes;        // numero di bitplanes (sempre 1)
        unsigned short bitcount;      // bit per pixel: 1/4/8/24
        unsigned int   compression;   // tipo di compressione
        unsigned int   sizeimage;     // dim. in byte dell'immagine
        unsigned int   xpelspermeter; // risoluzione orizzontale
        unsigned int   ypelspermeter; //     "       verticale
        unsigned int   clrused;       // numero di colori effettivamente usati
        unsigned int   clrimportant;  // numero di colori "importanti"
} BITMAPINFOHEADER;

/* Struttura header di un file .BMP */
typedef struct tagBITMAPFILEHEADER {
        unsigned short type;          // tipo di file. DEVE essere 'BM'
        unsigned int   size;          // dimensioni in byte del file
        unsigned short reserved1;     // riservato = 0
        unsigned short reserved2;     // riservato = 0
        unsigned int   offbits;       // offset in byte all'inizio dei dati
} BITMAPFILEHEADER;
