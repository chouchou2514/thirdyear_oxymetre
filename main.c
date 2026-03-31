// Rassil Asma & Prétot Cécilia 07/03/2025

#include <unistd.h>
#include "fichiers.h"
#include "fir.h"
#include "iir.h"
#include "define.h"
#include "mesure.h"
#include "affichage.h"


int main(){
    int etat = 0;
    absorp myAbsorp;		//Structure containing the input values 
    oxy myOxy;				//Structure containig the outpul values 
    viellesvaleurs myIIR = init_iir(); // initialize the iir filter structure 
    minmax myMes = init_mesure(); //initialize measurement structure 
    float lastValue = 0;
    int compteur = 0;
    FILE* myFile = initFichier("log1.dat");		//open the file as input 

    do{
        //Read the file and fill the input structure 
        myAbsorp = lireFichier(myFile, &etat);	//The structure is filled with data from the read file line
        //printf("Acr: %f, Dcr: %f, Acir: %f, Dcir: %f\n", myAbsorp.acr, myAbsorp.dcr, myAbsorp.acir, myAbsorp.dcir);
        if (etat == EOF)
			break;
        //Apply filters to the input structure 
        myAbsorp = FiltreFIR(myAbsorp);
        myAbsorp = FiltreIIR(myAbsorp, &myIIR);

        //Appliquer les mesures de pouls et de spo2
        mesure(myAbsorp, &myMes, &compteur, &lastValue, &myOxy);
        // printf("%d %d \n", myOxy.pouls, myOxy.spo2);

        //Display the results in the provided python interface 
        affichage(myOxy);
		usleep(2000); //break of 10ms
		// sleep(1);
        }

    while (etat !=EOF); 
    finFichier(myFile);	// close the file 
    return EXIT_SUCCESS;
}

