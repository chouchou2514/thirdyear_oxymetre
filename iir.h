// Rassil Asma & Prétot Cécilia 07/03/2025

#include "define.h"



typedef struct{
    float vielleentreeACR;
    float vielleentreeACIR;
    float viellesortieACR;
    float viellesortieACIR;
} viellesvaleurs;               //Structure filled with old input and output values ​​of ACR, ACIR

absorp iirTest(char* filename);
absorp FiltreIIR(absorp myAbsorp, viellesvaleurs* vieux);
viellesvaleurs init_iir(void);
