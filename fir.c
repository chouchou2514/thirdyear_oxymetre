// Rassil Asma & Prétot Cécilia 07/03/2025

#include "fir.h"
#include "fichiers.h"
#define FIR_LENGTH 51

float FIR_TAPS[FIR_LENGTH]={
						1.4774946e-019,
						1.6465231e-004,
						3.8503956e-004,
						7.0848037e-004,
						1.1840522e-003,
						1.8598621e-003,
						2.7802151e-003,
						3.9828263e-003,
						5.4962252e-003,
						7.3374938e-003,
						9.5104679e-003,
						1.2004510e-002,
						1.4793934e-002,
						1.7838135e-002,
						2.1082435e-002,
						2.4459630e-002,
						2.7892178e-002,
						3.1294938e-002,
						3.4578348e-002,
						3.7651889e-002,
						4.0427695e-002,
						4.2824111e-002,
						4.4769071e-002,
						4.6203098e-002,
						4.7081811e-002,
						4.7377805e-002,
						4.7081811e-002,
						4.6203098e-002,
						4.4769071e-002,
						4.2824111e-002,
						4.0427695e-002,
						3.7651889e-002,
						3.4578348e-002,
						3.1294938e-002,
						2.7892178e-002,
						2.4459630e-002,
						2.1082435e-002,
						1.7838135e-002,
						1.4793934e-002,
						1.2004510e-002,
						9.5104679e-003,
						7.3374938e-003,
						5.4962252e-003,
						3.9828263e-003,
						2.7802151e-003,
						1.8598621e-003,
						1.1840522e-003,
						7.0848037e-004,
						3.8503956e-004,
						1.6465231e-004,
						1.4774946e-019
};


absorp firTest(char* filename){
	absorp myAbsorp; // myAbsorp.acr, myAbsorp.dcr, myAbsorp.acir, myAbsorp.dcir
	absorp myAbsorpFiltree; //Structure containig the final filtred values 
	int etat = 0;

	FILE* pf = fopen(filename, "r");	// open the file in read mode 
	if (pf == NULL) {					//if the file cannot be opened 
		printf("Erreur lors de l'ouverture du fichier \n ");
		return myAbsorp;
	}

	while (etat != EOF) {							
		myAbsorp = lireFichier(pf, &etat);			 
		if (etat != EOF) {							 
			myAbsorpFiltree = FiltreFIR(myAbsorp);	// Apply FIR filtering to the signal
			//printf("ACR filtré FIR: %f, DCR filtré FIR: %f, ACIR filtré FIR: %f, DCIR filtré FIR: %f \n", myAbsorpFiltree.acr, myAbsorpFiltree.dcr, myAbsorpFiltree.acir, myAbsorpFiltree.dcir);  //on print nos 4 valeurs après filtrage
		}
	}

	finFichier(pf); //close the file 

	return myAbsorpFiltree; // return my structure with the filtred values 

}




float bufferACR[FIR_LENGTH] = {0}; // Circular buffer storing recent ACR  input  values 
float bufferACIR[FIR_LENGTH] = {0}; // Circular buffer storing ACIR input values 
int bufferindex = 0; // index for mananaging the circular buffer 

// FIR filter 
absorp FiltreFIR(absorp myAbsorp) 
{
	absorp myAbsorbFiltree = {0}; // structure to store filtred values 

	//Initialize filtred values 
	float ACRfiltree = 0;
	float ACIRfiltree = 0;
	
	//Add ACR and ACIR values to the corresponding buffer index 
	bufferACR[bufferindex] = myAbsorp.acr; // Overwrite the oldest values with the new ACR input 
	bufferACIR[bufferindex] = myAbsorp.acir;// Overwrite the oldest values with the NEW ACIR input 


	//Loop through the circular buffer index to apply FIR filtering 
	for (int k = 0; k< FIR_LENGTH; k++ ){
			int index = ((bufferindex - k ) + FIR_LENGTH) % FIR_LENGTH;

			ACRfiltree += bufferACR[index] * FIR_TAPS[k];
			ACIRfiltree += bufferACIR[index] * FIR_TAPS[k];
	}

	//Store the filtred values 
	myAbsorbFiltree.acr = ACRfiltree;
	myAbsorbFiltree.acir = ACIRfiltree;
	myAbsorbFiltree.dcr = myAbsorp.dcr;	//DCR remains unchanged 
	myAbsorbFiltree.dcir = myAbsorp.dcir;	//DCIR remains unchanged 


	//update the buffer index 
	bufferindex = (bufferindex+1) % FIR_LENGTH;

	// Return the structure containing filtred ACR and ACIR values , along with DCR, DCIR values 
	return myAbsorbFiltree;
}

