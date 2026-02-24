/****************************************************************************************************
 * @file Simulation.c 
   Ce fichier contient toutes les fonctions lié à la simulation du tournoi 
   @authors Mathias SALDANHA, Sidiné Coulibaly, Sulaiman Chaudhry
   @date 01/04/2023
   @copyright Copyright (c) Année 2023
****************************************************************************************************/
#include "prototype.h"

const int TIME = 500000;

/****************************************************************************************************
 * @brief Lance la simulation du tournoi en utilisant des threads pour exécuter chaque tour.
 * 
 * @param bracket Pointeur vers la structure Bracket représentant le tournoi à simuler.
****************************************************************************************************/
void beginsimulation(Bracket *bracket){

    int totaltours=nbTours(*bracket);
    pthread_t *tab;
    pthread_mutex_t *tabmutex;
    allocTableauThread(&tab, totaltours+1);
    afficheTableau(tab, totaltours+1);
    allocTableauThreadMutex(&tabmutex, totaltours-1);
    initTableauThreadsMutex(&tabmutex, totaltours-1);
    ThreadArgs arg;
    allocThreadsArg(&arg);
    arg.bracket=bracket;
    arg.tours=totaltours;
    arg.tableau=tabmutex;
    afficheThreadsArg(arg);
    activeThreads(tab, arg);
    arg.tours=totaltours;
    //joinThreads(tab, arg);
    destroyTableauTMutex(&tabmutex, totaltours-1);
    
}


/****************************************************************************************************
 * Vérifie si le tour spécifié est terminé en vérifiant si toutes les équipes
 * qui n'ont pas été éliminées ont joué ce tour ou un tour précédent.
 * 
 * @param numTours Le numéro du tour à vérifier.
 * @param bracket La structure Bracket contenant la liste des équipes.
 * @return Retourne 1 si le tour est terminé, 0 sinon.
****************************************************************************************************/
int estFiniTours(int numTours, Bracket bracket){
    int estfini=0;
    Liste tmp = bracket.listequipe;
    int condition = 1;
    while (!estVideListe(tmp) && condition)
    {
        if((!estElimine(tmp) && tmp->tours<=numTours)){
            estfini=1;
            condition=0;
        }
        tmp=tmp->suivant;
    }
    
    return estfini;

}

/****************************************************************************************************
 * Vérifie si il y a un match disponible pour le tour donné en paramètre
 *
 * @param tours : numéro du tour pour lequel on veut vérifier la disponibilité d'un match
 * @param bracket : pointeur vers la structure Bracket qui contient la liste des équipes et leurs informations de jeu
 *
 * @return 1 si il y a un match disponible pour le tour donné, 0 sinon
****************************************************************************************************/
int matchdisponibleTours(int tours , Bracket bracket){
    int matchdispo=1;
    Liste tmp = bracket.listequipe;
    int condition = 1;
    int compt=0;
    while (!estVideListe(tmp) && condition)
    {
        if((!estElimine(tmp) && tmp->tours==tours)){
            matchdispo=0;
            compt++;
            if(compt==2){
                condition=0;
            } 
        }
        tmp=tmp->suivant;
    }
    
    return matchdispo;
}

//Préconditions : matchdisponibleTours=>True
/****************************************************************************************************
 * @brief Effectue un match entre deux équipes du même tour.
 * 
 * @param tours le numéro du tour en cours.
 * @param bracket le bracket du tournoi.
****************************************************************************************************/
void match(int tours, Bracket *bracket){
    char *mot;
    Liste *equipe1;
    Liste *equipe2;
    Liste *tmp = &bracket->listequipe;
    int compt=0;
    int score1;
    int score2;
    int score3=0;
    int score4=0;
    //On cherche 2 equipe disponible
    while (!estVideListe(*tmp)&& compt!=2){
        if(!estElimine(*tmp) && (*tmp)->tours==tours){
            compt++;
            if(compt==1){
                equipe1=tmp;
            }
            if(compt==2){
                equipe2=tmp;
            }
        }
        tmp = &((*tmp)->suivant);
    }
    
    score1 = getRandomScore();
    score2 = getRandomScore();
    if(score1>score2){
        (*equipe2)->eliminer=(*equipe1)->numero;
        (*equipe2)->tours++;
        (*equipe1)->tours++;
        mot=(char *) malloc(sizeof(char *)*(6));
        sprintf(mot, " %d-%d ", score2, score1);
        (*equipe2)->score=tableauString(mot);
        printf("Tour : %d\n", tours+1);
        printf("%s %d-%d %s\n", (*equipe1)->equipe, score1, score2, (*equipe2)->equipe);
        printf("Vainqueur %s\n", (*equipe1)->equipe);
    }
    if(score1<score2){
        (*equipe1)->eliminer=(*equipe2)->numero;
        (*equipe1)->tours++;
        (*equipe2)->tours++;
        mot=(char *) malloc(sizeof(char *)*(6));
        sprintf(mot, " %d-%d ", score1, score2);
        (*equipe1)->score=tableauString(mot);
        printf("Tour : %d\n", tours+1);
        printf("%s %d-%d %s\n", (*equipe1)->equipe, score1, score2, (*equipe2)->equipe);
        printf("Vainqueur %s\n",(*equipe2)->equipe);
    }     
    if(score1==score2){
        while (score3==score4)
        {
            score3 = rand()%5;
            score4 = rand()%5;
        }
        printf("Tour : %d\n", tours+1);
        printf("%s %d-%d %s\n", (*equipe1)->equipe, score1, score2, (*equipe2)->equipe);
        if(score3<score4)
        {
            (*equipe1)->eliminer=(*equipe2)->numero;
            (*equipe1)->tours++;
            (*equipe2)->tours++;
            mot=(char *) malloc(sizeof(char *)*(18));
            sprintf(mot, " %d-%d pénalty %d-%d ", score1, score2, score3, score4);
            (*equipe1)->score=tableauString(mot);
            printf("Score pénalty %d-%d\n", score3, score4);
            printf("Vainqueur %s\n", (*equipe2)->equipe);
        }else{
            (*equipe2)->eliminer=(*equipe1)->numero;
            (*equipe2)->tours++;
            (*equipe1)->tours++;
            mot=(char *) malloc(sizeof(char *)*(18));
            sprintf(mot, " %d-%d pénalty %d-%d ", score1, score2, score4, score3);
            (*equipe2)->score=tableauString(mot);
            printf("Score pénalty %d-%d\n", score3, score4);
            printf("Vainqueur %s\n", (*equipe1)->equipe);
        }
        
        
    }
    suppString(&mot);
    printf("\n");

    
}

/****************************************************************************************************

    @brief Fonction qui simule un tournoi de type bracket.
    @param arg un pointeur vers la structure ThreadArgs contenant les paramètres de la fonction
    @return void*
****************************************************************************************************/
void* tournoisBracket(void* arg){
    ThreadArgs *args = (ThreadArgs*) arg;
    int tours=args->tours;
    Bracket *bracket=args->bracket;
    int totaltour = nbTours(*bracket);
    int condition = 0;

    while (estFiniTours(tours,*bracket))
        {
            while (!matchdisponibleTours(tours, *bracket))
            {
                if(tours==0 || tours==totaltour){
                    if(tours==0){
                        pthread_mutex_unlock(&(args->tableau[0]));
                    }
                    if(tours==totaltour){
                        pthread_mutex_unlock(&(args->tableau[tours-1]));
                    }
                }else{
                    pthread_mutex_unlock(&(args->tableau[tours-1]));
                    pthread_mutex_unlock(&(args->tableau[tours]));
                }
                if(condition){
                    printf("\tTours %d commence\n", tours+1);
                    condition=1;
                }
                usleep(random()%TIME);
                match(tours, bracket);
                if(tours==0 || tours==totaltour){
                    if(tours==0){
                        pthread_mutex_lock(&(args->tableau[0]));
                    }
                    if(tours==totaltour){
                        pthread_mutex_lock(&(args->tableau[tours-1]));
                    }
                }else{
                    pthread_mutex_lock(&(args->tableau[tours-1]));
                    pthread_mutex_lock(&(args->tableau[tours]));
                }
            }
            usleep(random()%TIME);
        }
        printf("\tTours %d est fini!!!\n", tours+1);
        pthread_exit(NULL);
        return NULL;
}

/****************************************************************************************************

    @brief Generates a random score between 1 and 7 (inclusive).
    @return int Random score between 1 and 7 (inclusive).
****************************************************************************************************/
int getRandomScore(){
    struct timeval tv;
    gettimeofday(&tv, NULL);
    unsigned int seed = tv.tv_sec * 1000000 + tv.tv_usec;
    seed = (1103515245 * seed + 12345) % RAND_MAX;
    return 1 + (int)((float)seed / RAND_MAX * (rand()%7));
}

/****************************************************************************************************

    @brief Cette fonction est exécutée par un thread et a pour but d'écrire les résultats finaux du tournoi dans un fichier texte.
    @param arg un pointeur vers une structure ThreadArgs contenant les arguments nécessaires pour exécuter la fonction.
    @return void* Cette fonction ne retourne rien.
****************************************************************************************************/
void* ecritureFinal(void* arg){
    ThreadArgs *args = (ThreadArgs*) arg;
    int i = writeResult("resultat.txt", *(args->bracket));
}