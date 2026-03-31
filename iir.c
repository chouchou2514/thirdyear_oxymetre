// Rassil Asma & Prétot Cécilia 07/03/2025

#include "iir.h"
#include "define.h"
#include "fichiers.h"





absorp iirTest(char* filename){

	absorp myAbsorp; // myAbsorp.acr, myAbsorp.dcr, myAbsorp.acir, myAbsorp.dcir
	absorp myAbsorpFiltree; //Structure containing the filtred values 
	int etat = 0;
	viellesvaleurs vieux = init_iir();
	
	FILE* pf = fopen(filename, "r");	// open the file in read mode 
	if (pf == NULL) {					// if the file cannot be opened 
		printf("Erreur lors de l'ouverture du fichier \n ");
		return myAbsorp;
	}

	while (etat != EOF) {				
		myAbsorp = lireFichier(pf, &etat);		
		if (etat != EOF) {							
			myAbsorpFiltree = FiltreIIR(myAbsorp, &vieux);	// Apply iir filtering to the signal 

			//printf("ACR filtré IIR: %f, DCR filtré IIR: %f, ACIR filtré IIR: %f, DCIR filtré IIR: %f \n", myAbsorpFiltree.acr, myAbsorpFiltree.dcr, myAbsorpFiltree.acir, myAbsorpFiltree.dcir);	//on print nos 4 valeurs après filtrage
		}
	}

	finFichier(pf); //close  the file 

	return myAbsorpFiltree; //return my structure with filtered values 
	

}

viellesvaleurs init_iir(void)

	{
	viellesvaleurs vieux;
	float vielleentreeACR = 0;
	float vielleentreeACIR = 0;
	float viellesortieACR = 0;
	float viellesortieACIR = 0;
	return vieux; //Initialize the structure containig previous value
	} 


absorp FiltreIIR(absorp myAbsorp, viellesvaleurs* vieux)
{
	absorp myAbsorpFiltree;

	//Choses nécéssaires pour le calcul du filtre IIR
	float entreePrecACR = vieux->vielleentreeACR;	//Previous input value of ACR
	float entreePrecACIR = vieux->vielleentreeACIR;	//Previous input value of ACIR
	float sortiePrecACR = vieux->viellesortieACR;	//Previous output value of ACR
	float sortiePrecACIR = vieux->viellesortieACIR;	//Previous outpout value of ACIR
	float alpha = 0.992; //Alpha coefficient required for IIR filter calculation

	//Calcul du filtre 
	myAbsorpFiltree.acr = myAbsorp.acr - entreePrecACR + (alpha * sortiePrecACR);
	myAbsorpFiltree.acir = myAbsorp.acir - entreePrecACIR + (alpha * sortiePrecACIR);

	//Update the previous filtred values 
	sortiePrecACR = myAbsorpFiltree.acr;
	sortiePrecACIR = myAbsorpFiltree.acir;
	entreePrecACR = myAbsorp.acr;
	entreePrecACIR = myAbsorp.acir;

	vieux->vielleentreeACR = entreePrecACR;
	vieux->vielleentreeACIR = entreePrecACIR;
	vieux->viellesortieACR = sortiePrecACR;
	vieux->viellesortieACIR = sortiePrecACIR;

	// The IIR filter does not process DC values so they remain unchanged 
	myAbsorpFiltree.dcr = myAbsorp.dcr;
	myAbsorpFiltree.dcir = myAbsorp.dcir;

	//Return the strucuture containing the filtred values 
	return myAbsorpFiltree;

}