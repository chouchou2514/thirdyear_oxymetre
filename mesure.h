// Rassil Asma & Prétot Cécilia 07/03/2025

#ifndef MESURE_H
#define MESURE_H

#include "define.h"

typedef struct {
    float maxACR;
    float maxACIR;
    float minACR;
    float minACIR;
} minmax;               //Structure filled with maximum and minimum values ​​of ACR, ACIR




// Prototypes des fonctions
void mesure(absorp myAbsorpFiltree, minmax *myMinmax, int *compteur, float *lastValue, oxy* myOxy);
oxy mesureTest(char* filename);
minmax init_mesure(void);
// state init_periode(void);
float PtP(absorp myAbsorpFiltree, float* ptpACR, float* ptpACIR, minmax* Myminmax);

float calculerRsIR( absorp myAbsorpFiltree, float* ptpACR, float* ptpACIR);
int calculerSpO2(float RsIR);
int moinsVersPlus(absorp echantillonActuel, float* lastValue);


#endif // MESURE_H
