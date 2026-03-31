// Rassil Asma & Prétot Cécilia 07/03/2025

#include "affichage.h"
#include <unistd.h>




void affichage(oxy myOxy){

    if(access (".verrouData", F_OK) != -1){  // if .verrouData exist, we shouldn't write 
        return;
    }
    else {  //if .verrouData doesn't exist, we should create it and write 
        FILE *verrou = fopen(".verrouData", "w");   //we create the file .verrouData to lock data.txt
        FILE *fichier = fopen("data.txt", "w");     //We create the file  data.txt to write in
        fprintf(fichier, "%d\n%d", myOxy.spo2, myOxy.pouls);    // we write the values in the file 
        fclose(verrou);     //close the file  .verrouData
        fclose(fichier);    //we close the file data.txt
        remove(".verrouData");  //remove .verrouData
        return;
    
    }

}   

