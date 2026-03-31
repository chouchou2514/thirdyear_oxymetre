

#include "mesure.h"
#include "define.h"
#include "iir.h"
#include "fichiers.h"
#include "fir.h"
#include <stdio.h>

// #define FREQUENCE_ECHANTILLONNAGE 500 // Sampling frequency of 500 Hz (one sample every 2ms)

// Measurement test function 
oxy mesureTest(char* filename) { 
    absorp myAbsorpFiltree; // Structure to store the filtered signal values 
    oxy myOxy = {0};        // Structure to store the filtered measurement results
    int etat = 0;           // Variable to track file reading status (0: in progress, EOF: end of file)
    FILE* pf = fopen(filename, "r"); // Open the file in read mode
    if (pf == NULL) { // If file opening fails  
        printf("Error opening the file\n");
        return myOxy; // Return null values in case of error
    }

    minmax myMinmax = init_mesure(); // Initialize min/max values 

    int compteur = 0; // Sample counter for BPM calculation
    float lastValue = 1; // Last ACR value to detect zero crossings
    
    // Read data until the end of the file is reached
    while (etat != EOF) {
        myAbsorpFiltree = lireFichier(pf, &etat); // Read a line of data
        if (etat != EOF) { // Check if reading is still valid (not end of file)
            mesure(myAbsorpFiltree, &myMinmax, &compteur, &lastValue, &myOxy); // Perform measurements
            // printf("%d %d\n", myOxy.pouls, myOxy.spo2);
        }
    }

    finFichier(pf); // Close the file
    return myOxy; // Return the measured results
}

// Function to calculate SpO2 and BPM from the filtered signals
void mesure(absorp myAbsorpFiltree, minmax *myMinmax, int *compteur, float *lastValue, oxy* myOxy) {
    float ptpACR, ptpACIR; // Variables for storing peak-to-peak values
    
    // SpO2 calculation
    PtP(myAbsorpFiltree, &ptpACR, &ptpACIR, myMinmax); // Compute peak-to-peak amplitudes  
    float RsIR = calculerRsIR(myAbsorpFiltree, &ptpACR, &ptpACIR); // Compute the ratio
    myOxy->spo2 = calculerSpO2(RsIR); // Estimate saturation and store the result in myOxy structure

    // BPM calculation
    int isNegToPos = moinsVersPlus(myAbsorpFiltree, lastValue); // Detect zero crossing (negative to positive) --> returns 1 (True) or 0 (False)
    if (isNegToPos) { // If a zero crossing is detected (+ → -)
        int bpm = (int)(60 / (2 * (*compteur) * 0.001)); // BPM calculation (two zero crossings per cycle)
        myOxy->pouls = bpm; // Update heart rate in the myOxy structure
        (*compteur) = 0; // Reset the counter
    }

    *lastValue = myAbsorpFiltree.acr; // Update the last ACR value
    (*compteur)++; // Increment the sample counter
    
    // printf("%d %d\n", myOxy.pouls, myOxy.spo2);
    return;
}

// Function to initialize measurement structure with extreme values
minmax init_mesure(void) {
    minmax myMinmax;
    myMinmax.maxACR = -10000;
    myMinmax.maxACIR = -10000;
    myMinmax.minACR = 10000;
    myMinmax.minACIR = 10000;
    return myMinmax;
}

// Compute ACR and ACIR peak-to-peak values
float PtP(absorp myAbsorpFiltree, float* ptpACR, float* ptpACIR, minmax* Myminmax) {
    // Arbitrary initial min/max values
    float maxACR = Myminmax->maxACR;
    float minACR = Myminmax->minACR;
    float maxACIR = Myminmax->maxACIR;
    float minACIR = Myminmax->minACIR;

    // Update min/max values when applicable
    if (myAbsorpFiltree.acr > maxACR) { // If the current ACR value is greater than the temporary max
        maxACR = myAbsorpFiltree.acr; // Update the max value 
    }
    if (myAbsorpFiltree.acr < minACR) {
        minACR = myAbsorpFiltree.acr;
    }

    if (myAbsorpFiltree.acir > maxACIR) {
        maxACIR = myAbsorpFiltree.acir;
    }
    if (myAbsorpFiltree.acir < minACIR) {
        minACIR = myAbsorpFiltree.acir;
    }

    // Update the min/max structure
    Myminmax->maxACR = maxACR;
    Myminmax->minACR = minACR;
    Myminmax->maxACIR = maxACIR;
    Myminmax->minACIR = minACIR;

    // Compute peak-to-peak ACR and ACIR values
    (*ptpACR) = maxACR - minACR;
    (*ptpACIR) = maxACIR - minACIR;
}

// Compute the ratio
float calculerRsIR(absorp myAbsorpFiltree, float* ptpACR, float* ptpACIR) {
    // if(myAbsorpFiltree.dcr == 0 || myAbsorpFiltree.dcir == 0) { // To review
    //     return -1; // Avoid division by zero
    // }

    float RsIR = (((*ptpACR) / myAbsorpFiltree.dcr) / ((*ptpACIR) / myAbsorpFiltree.dcir));
    return RsIR;
}

// Find SpO2 value from the ratio RsIR using precomputed coefficients
/**
 * @brief Approximate SpO2 from the RsIR ratio
 * @param RsIR: Ratio between infrared and red signals
 * @return Estimated SpO2 value, or -1 if out of range
 */
int calculerSpO2(float RsIR) {
    oxy myOxy; // Final structure where pulse and SpO2 values will be stored

    // Define constants for SpO2
    float RsIR_min = 0.4; // Rs: Minimum ratio of saturation curve
    float RsIR_max = 3.4; // Rs: Maximum ratio of saturation curve

    if (RsIR < RsIR_min || RsIR > RsIR_max) {
        return -1; // Value out of range            
    } else {
        if (RsIR < 1) {
            // First section (0.4 < RsIR < 1)
            myOxy.spo2 = ((-25 * RsIR) + 110);
        } else {
            // Second section (1 < RsIR < 3.4)
            myOxy.spo2 = ((-33.33 * RsIR) + 116.662);
        }
        return myOxy.spo2;
    }
}

//########################################################

// Detect a zero crossing from negative to positive
int moinsVersPlus(absorp echantillonActuel /*Filtered sample*/, float* lastValue) {
    return ((*lastValue < 0) && (echantillonActuel.acr > 0));
}

