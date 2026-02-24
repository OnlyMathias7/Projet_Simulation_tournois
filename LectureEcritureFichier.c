/****************************************************************************************************
 * @file LectureEcriture.c 
   Ce fichier contient toutes les fonctions pour la lecture et ecriture de fichier.txt 
   @authors Mathias SALDANHA, Sidiné Coulibaly, Sulaiman Chaudhry
   @date 01/04/2023
   @copyright Copyright (c) Année 2023
****************************************************************************************************/
#include "prototype.h"
const int TIME1 = 500000;

/****************************************************************************************************

    @brief Copie une chaîne de caractères dans un tableau alloué dynamiquement.
    @param tab Chaîne de caractères à copier.
    @return TElement* Tableau de caractères alloué dynamiquement contenant une copie de la chaîne de caractères.
****************************************************************************************************/
TElement* tableauString(TElement *tab){
    TElement *tab2;
    tab2=(char *) malloc( strlen(tab)+1 );
    strcpy(tab2, tab);
    return tab2;
}

/****************************************************************************************************

    @brief Lit le contenu d'un fichier et stocke les équipes dans une liste chainée.
    @param filename le nom du fichier à lire.
    @param bracket le pointeur vers le bracket à remplir.
    @return int 1 si la lecture du fichier est réussie, 0 sinon.
****************************************************************************************************/
int readFile(char* filename, Bracket *bracket){
    FILE *fp;
    int nbEquipe;
    char debut[30];
    int compt=0;
    TElement equipe[40];
    int n=1;

	if ((fp = fopen(filename, "r")) == NULL) return 0;  
    
    fscanf(fp, "Nombre d'équipe : %d", &nbEquipe);
    bracket->nbequipe=nbEquipe;
    fseek(fp, 1, SEEK_CUR);

    while (compt!=nbEquipe){
        fscanf(fp, "%s", equipe);
        emfile(&bracket->listequipe, n,tableauString(equipe));
        compt++;
        n++;
        fseek(fp, 1, SEEK_CUR);
    }
	
	fclose(fp);


	return 1;
}

/****************************************************************************************************

    @brief Affiche un message pour informer l'utilisateur qu'aucun fichier texte n'a été trouvé et lui demande de saisir le nombre d'équipes pour générer une bracket aléatoire.
    @param bracket Le pointeur vers la bracket qui sera générée.
****************************************************************************************************/
void aucunFichierTxt(Bracket *bracket){
    int nbEquipe;
    printf("\n\tNous n'avons pas trouver de fichier texte veuillez entrer le nombre d'equipe que vous souhaitez.(un nombre qui est une puissance 2)\n");
    printf("\tUne Bracket sera générer avec des noms d'equipes quelconques.\n");
    printf("\n\tEntrer le nombre d'equipe : ");
    scanf("%d", &nbEquipe);
    bracket->nbequipe=nbEquipe;
    genereRandomBracket(bracket);
}

/***************************************************************************************************

    @brief Écrit les résultats du tournoi dans un fichier texte.
    @param filename le nom du fichier où écrire les résultats.
    @param bracket la structure Bracket contenant les informations sur le tournoi.
    @return int retourne 1 si l'écriture dans le fichier a été effectuée avec succès, 0 sinon.
****************************************************************************************************/
int writeResult(TElement *filename, Bracket bracket){
    FILE * fichier = fopen(filename, "w");
    fprintf(fichier, "Simulation Tournois Foot :\n\n");
    int i=0;
    int tourtotal = nbTours(bracket);
    Liste tmp = bracket.listequipe;
    while (i<tourtotal)
    {
        while (estFiniTours(i, bracket)) {usleep(random()%TIME1*2);}
        fprintf(fichier, "Tours %d :\n\n", i+1);
        while (!estVideListe(tmp))
        {
            if(tmp->tours==i+1 && estElimine(tmp)){
                fprintf(fichier, "%s%s%s\n", tmp->equipe, tmp->score, nomEquipeListe(tmp->eliminer, bracket));
            }
            tmp=tmp->suivant;
        }
        fprintf(fichier, "\n");
        tmp=bracket.listequipe;
        i++;
    }
    fprintf(fichier, "Le Vainqueur est %s !!!!!!!!!!!!!!\n", vainqueurTournoi(bracket)->equipe);
    tmp=NULL;
    fclose(fichier);
    return 1;
}