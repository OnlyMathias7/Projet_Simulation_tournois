/****************************************************************************************************
 * @file Main.c 
   Ce fichier contient la fonction main du projet 
   @authors Mathias SALDANHA, Sidiné Coulibaly, Sulaiman Chaudhry
   @date 01/04/2023
   @copyright Copyright (c) Année 2023
****************************************************************************************************/
#include "prototype.h"


int main(){

    
    char filename[20];
    Bracket bracket;
    initListe(&bracket.listequipe);

    printf("\n Entrer le nom du fichier : ");
    scanf("%s", filename);
	if (readFile(filename, &bracket) == 0) aucunFichierTxt(&bracket);

    afficheListe(bracket.listequipe);
    verifieNbequipeBracket(&bracket);
    afficheListe(bracket.listequipe);
    printf("%d\n", bracket.nbequipe);


    beginsimulation(&bracket);  
    return 0;
}