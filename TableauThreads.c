/****************************************************************************************************
 * @file TableauThreads.c 
   Ce fichier contient toutes les fonctions lié au threads 
   @authors Mathias SALDANHA, Sidiné Coulibaly, Sulaiman Chaudhry
   @date 01/04/2023
   @copyright Copyright (c) Année 2023
****************************************************************************************************/
#include "prototype.h"

/****************************************************************************************************

    @brief Allocate memory for an array of pthread_t structures.
    @param tabthread Pointer to a pointer to pthread_t array to be allocated.
    @param taille Size of the array to be allocated.
****************************************************************************************************/
void allocTableauThread(pthread_t **tabthread, int taille){
    *tabthread = (pthread_t*)malloc(sizeof(pthread_t*)*taille);
    if(*tabthread==NULL){
        printf("Erreur allocation mémoire\n");
        exit(0);
    }
}

void allocTableauThreadMutex(pthread_mutex_t **tabthread, int taille){
    *tabthread = (pthread_mutex_t*)malloc(sizeof(pthread_mutex_t)*taille);
    if(*tabthread==NULL){
        printf("Erreur allocation mémoire\n");
        exit(0);
    }
}

void initTableauThreadsMutex(pthread_mutex_t **tabthread, int taille){
    for (int i = 0; i < taille; i++){
        pthread_mutex_init(&((*tabthread)[i]), NULL);
    }  
}

void destroyTableauTMutex(pthread_mutex_t **tabthread, int taille){
    for (int i = 0; i < taille; i++){
        pthread_mutex_destroy(&((*tabthread)[i]));
    }  
}
/****************************************************************************************************

    @brief Affiche les identifiants des threads dans un tableau.
    @param tabthreads Le tableau contenant les identifiants des threads.
    @param taille La taille du tableau.

****************************************************************************************************/
void afficheTableau(pthread_t *tabthreads, int taille){
    for(int i=0; i<taille; i++){
        printf("\t%ld", tabthreads[i]);
    }
    printf("\n");
}

/****************************************************************************************************
 * @brief Active les threads pour chaque tour du tournoi et pour l'écriture des résultats finaux.
 * 
 * @param tabthreads Un pointeur vers le tableau de threads à activer.
 * @param arg Les arguments communs à tous les threads.
****************************************************************************************************/
void activeThreads(pthread_t *tabthreads, ThreadArgs arg){
    int taille = arg.tours;
    for(int i=0; i<taille+1; i++){
        if(i==taille){
            arg.tours=taille;
            pthread_create(&tabthreads[i],NULL, ecritureFinal, &arg);
            pthread_join(tabthreads[i], NULL);
        }else{
            arg.tours=i;
            pthread_create(&tabthreads[i],NULL, tournoisBracket, &arg);
            pthread_join(tabthreads[i], NULL);
        }
    }
}

/****************************************************************************************************

    @brief Attend la fin de tous les threads dans le tableau donné.
    Cette fonction prend en paramètre un tableau de threads et un objet ThreadArgs qui contient la taille du tableau.
    Elle parcourt le tableau et attend la fin de chaque thread avec la fonction pthread_join.
    @param tabthreads Un pointeur vers le tableau de threads à attendre.
    @param arg L'objet ThreadArgs contenant la taille du tableau de threads.

****************************************************************************************************/
void joinThreads(pthread_t *tabthreads, ThreadArgs arg){
    int taille = arg.tours;
    for(int i=0; i<taille+1; i++){
        printf("Thread %d\n", i);
        pthread_join(tabthreads[i], NULL);
    }
    
}

/****************************************************************************************************

    @brief Alloue un nouvel espace mémoire pour la structure ThreadArgs
    @param args Pointeur vers un pointeur de la structure ThreadArgs
    @return void
    
****************************************************************************************************/
void allocThreadsArg(ThreadArgs *args){
    args=malloc(sizeof(ThreadArgs));
    if(args==NULL){
        printf("Erreur allocation mémoire\n");
        exit(0);
    }
}

/****************************************************************************************************

    @brief Affiche les informations d'un ThreadArgs.
    @param args Le ThreadArgs à afficher.

****************************************************************************************************/
void afficheThreadsArg(ThreadArgs args){
    printf("taille =%d\n", args.tours);
    afficheListe(args.bracket->listequipe);
}