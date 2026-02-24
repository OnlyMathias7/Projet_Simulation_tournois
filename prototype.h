/****************************************************************************************************
 * @file prototype.h
 * @authors Mathias SALDANHA, Sidiné Coulibaly, Sulaiman Chaudhry
 * @date 01/04/2023
****************************************************************************************************/

#ifndef __PROJET__
#define __PROJET__
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <pthread.h>

//Structure
typedef char TElement;
/**
    @brief La structure qui représente une cellule d'une liste chaînée de type générique.

*/
typedef struct cel{
    int numero;
    int eliminer; //< Ce Nombre faut le numero de l'equipe qui l'a éliminé, cette variable est initialiser à 0 afin de pouvoir mettre le numéro de l'equipe qui la éliminer
    int tours;    ///< Nombre de tours pour lesquels l'équipe a participé au tournoi.
    TElement *score;
    TElement *equipe;
    struct cel *suivant;
}*Liste;
/**

    @brief La structure qui représente un tournoi de type bracket.

*/
typedef struct {
    Liste listequipe;
    int nbequipe;
}Bracket;

/**
 * 
 *  @brief La structure qui représente les arguments pour un thread qui exécute un tour du tournoi.
*/
typedef struct {
    int tours;
    Bracket *bracket;
    pthread_mutex_t *tableau;
} ThreadArgs;


/*--------------------------------------*/
//Prototype Fonction:


//Fonction Liste : (Fonction fichier : ListeEquipe.c)
void initListe(Liste *liste);
void allocListe(Liste *liste);
void suppListe(Liste *liste);
int estVideListe(Liste liste);
void emfile(Liste *liste, int numero , TElement *equipe);
void defile(Liste *liste);
void afficheListe(Liste liste);
int estPuissancede2(Bracket bracket);
void verifieNbequipeBracket(Bracket *bracket);
int puissance(int nombre, int exposant);
void genereRandomBracket(Bracket *bracket);
int estElimine(Liste liste);
int nbTours(Bracket bracket);
Liste vainqueurTournoi(Bracket bracket);
void suppString(char **string);
char* nomEquipeListe(int i, Bracket bracket);
void suppBracket(Bracket *bracket);
void modifiBracketAutrePid(Bracket *bracket, Liste *liste);                                                   

//Lecture && Ecriture Fichier : (Fonction fichier : LectureEcritureFichier.c)
TElement* tableauString(TElement* tab);
int readFile(char* filename, Bracket *bracket);                                 //Besoin des fonctions du fichier : ListeEquipe.c
void aucunFichierTxt(Bracket *bracket);
int writeResult(TElement *filename, Bracket bracket);                           //Besoin des fonctions du fichier : ListeEquipe.c


//Simulation : (Fonction fichier : SimulationTurnoisshared_mem->head = new_item;.c)                         //Besoin des fonctions du fichier : ListeEquipe.c
void beginsimulation(Bracket *bracket);
int estFiniTours(int numTours, Bracket bracket);
int matchdisponibleTours(int tours , Bracket bracket);
void match(int tours, Bracket *bracket);
void* tournoisBracket(void* arg);
int getRandomScore();
void* ecritureFinal(void* arg);

//TableauThreads
void allocTableauThread(pthread_t **tabthread, int taille);
void allocTableauThreadMutex(pthread_mutex_t **tabthread, int taille);
void afficheTableau(pthread_t *tabthreads, int taille);
void activeThreads(pthread_t *tabthreads, ThreadArgs arg);
void joinThreads(pthread_t *tabthreads, ThreadArgs arg);
void allocThreadsArg(ThreadArgs *args);
void destroyTableauTMutex(pthread_mutex_t **tabthread, int taille);
void afficheThreadsArg(ThreadArgs args);
void initTableauThreadsMutex(pthread_mutex_t **tabthread, int taille);

#endif