#define OutOfBounds(p,a,b) (p[X] < a[X] || p[X] > b[X] ||\
                            p[Y] < a[Y] || p[Y] > b[Y] ||\
                            p[Z] < a[Z] || p[Z] > b[Z])
