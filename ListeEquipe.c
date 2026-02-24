/***************************************************************************************************
   @file ListeEquipe.c 
   Ce fichier contient toutes les fonction lié à la structure Liste
   @authors Mathias SALDANHA, Sidiné Coulibaly, Sulaiman Chaudhry
   @date 01/04/2023
   @copyright Copyright (c) Année 2023
***************************************************************************************************/
#include "prototype.h"

/***************************************************************************************************
    @brief Initialise une liste en la mettant à NULL
    @param liste un pointeur vers un pointeur de la liste à initialiser
    La fonction "initListe" initialise une liste en la mettant à NULL. Elle prend en paramètre
    un pointeur vers un pointeur de la liste à initialiser.
***************************************************************************************************/
void initListe(Liste *liste){
    *liste=NULL;
}

/***************************************************************************************************

    @brief Alloue de la mémoire pour une nouvelle cellule et initialise les valeurs de la liste
    @param liste un pointeur vers un pointeur de la liste à initialiser
    La fonction "allocListe" alloue de la mémoire pour une nouvelle cellule et initialise les valeurs de la liste.
    Elle prend en paramètre un pointeur vers un pointeur de la liste à initialiser.
    Si l'allocation échoue, un message d'erreur est affiché et la fonction retourne immédiatement.

****************************************************************************************************/
void allocListe(Liste *liste){
    (*liste)=(Liste)malloc(sizeof(struct cel));
    if((*liste)==NULL){
        printf("Erreur Allocation memoire !!!\n");
        return;
    }

    (*liste)->suivant=NULL;

}

/***************************************************************************************************

    @brief Supprime une cellule de la liste et libère la mémoire allouée pour cette cellule
    @param liste un pointeur vers un pointeur de la liste contenant la cellule à supprimer
    La fonction "suppListe" supprime une cellule de la liste et libère la mémoire allouée pour cette cellule.
    Elle prend en paramètre un pointeur vers un pointeur de la liste contenant la cellule à supprimer.
    Les valeurs de la cellule sont également initialisées pour éviter les fuites de mémoire.

****************************************************************************************************/
void suppListe(Liste *liste){
    suppString(&(*liste)->equipe);
    if((*liste)->score!=NULL){
        suppString(&(*liste)->score);
    }
    (*liste)->eliminer=0;
    (*liste)->tours=0;
    (*liste)->numero=0;
    free((*liste));
    (*liste)->suivant=NULL;
}

/***************************************************************************************************

    @brief Supprime toutes les cellules de la liste de la structure Bracket et initialise les valeurs de la structure
    @param bracket un pointeur vers la structure Bracket contenant la liste à supprimer
    La fonction "suppBracket" supprime toutes les cellules de la liste de la structure Bracket et initialise les valeurs de la structure.
    Elle prend en paramètre un pointeur vers la structure Bracket contenant la liste à supprimer.
    Si la liste est vide ou ne contient qu'une seule cellule, la fonction supprime simplement la cellule et initialise la liste à NULL.
    Sinon, la fonction parcourt la liste et supprime toutes les cellules une par une.
    Les valeurs de la structure Bracket sont également initialisées pour éviter les fuites de mémoire.

****************************************************************************************************/
void suppBracket(Bracket *bracket){
    if(estVideListe(bracket->listequipe)){
        return;
    }
    if(estVideListe(bracket->listequipe->suivant)){
        suppListe(&bracket->listequipe);
        initListe(&bracket->listequipe);
        return;
    }
    Liste tete=bracket->listequipe;
    Liste tmp=bracket->listequipe;
    while (!estVideListe(tmp))
    {
        tete=tmp;
        tmp=tmp->suivant;
        suppListe(&tete);
    }

    bracket->listequipe=NULL;
    bracket->nbequipe=0;
    
}

/****************************************************************************************************

    @brief Vérifie si une liste est vide
    @param liste une liste à vérifier
    La fonction "estVideListe" vérifie si une liste est vide.
    Elle prend en paramètre une liste et retourne 1 si la liste est vide (NULL), sinon elle retourne 0.

****************************************************************************************************/
int estVideListe(Liste liste){
    return liste==NULL;
}

/****************************************************************************************************

    @brief Affiche les éléments d'une liste
    @param liste une liste à afficher
    La fonction "afficheListe" affiche les éléments d'une liste.
    Elle prend en paramètre une liste et affiche chaque élément de la liste en parcourant la liste.
    Si la liste est vide, la fonction affiche un message indiquant que la liste est vide.

****************************************************************************************************/
void afficheListe(Liste liste){
    if(estVideListe(liste)){
        printf("\t La liste est vide !!\n");
        return;
    }
    Liste tmp=liste;
    printf("\n");
    while (!estVideListe(tmp)){
        printf("\t%d.[%s][EstEliminer : %d][Tours : %d][Score : %s]\n", tmp->numero,tmp->equipe, tmp->eliminer, tmp->tours, tmp->score);
        tmp=tmp->suivant;
    }
    printf("\n");
}

/****************************************************************************************************

    @brief Ajoute un élément en fin de liste
    @param liste un pointeur vers un pointeur de la liste à laquelle ajouter l'élément
    @param numero le numéro à assigner à la cellule de la liste
    @param equipe un pointeur vers l'élément à ajouter à la liste
    La fonction "emfile" ajoute un élément en fin de liste.
    Elle prend en paramètre un pointeur vers un pointeur de la liste à laquelle ajouter l'élément, le numéro à assigner à la cellule de la liste et un pointeur vers l'élément à ajouter à la liste.
    Si la liste est vide, la fonction crée une nouvelle cellule pour contenir l'élément et l'ajoute comme tête de liste.
    Sinon, la fonction parcourt la liste jusqu'à la dernière cellule, crée une nouvelle cellule pour contenir l'élément et l'ajoute en fin de liste.

****************************************************************************************************/
void emfile(Liste *liste, int numero , TElement *equipe){
    Liste new;
    initListe(&new);
    allocListe(&new);
    new->equipe=equipe;
    new->numero=numero;
    new->eliminer=0;
    new->tours=0;
    if(estVideListe(*liste)){
        (*liste)=new;
        (*liste)->suivant=NULL;
        return;
    }

    Liste tmp=(*liste);
    while (!estVideListe(tmp->suivant))
    {
        tmp=tmp->suivant;
    }
    tmp->suivant=new;
    
}

/****************************************************************************************************

    @brief Retire le premier élément de la liste
    @param liste un pointeur vers un pointeur de la liste dont retirer le premier élément
    La fonction "defile" retire le premier élément de la liste.
    Elle prend en paramètre un pointeur vers un pointeur de la liste dont retirer le premier élément.
    Si la liste est vide, la fonction affiche un message d'erreur et retourne.
    Sinon, la fonction retire la tête de la liste en mettant à jour le pointeur de la tête et en supprimant la cellule de l'ancienne tête.

****************************************************************************************************/
void defile(Liste *liste){
    if(estVideListe(*liste)){
        printf("La file est vide encule\n");
        return;
    }

    Liste tmp=(*liste);
    (*liste)=(*liste)->suivant;
    suppListe(&tmp);
}

/****************************************************************************************************

    @brief Vérifie si le nombre d'équipes est une puissance de 2
    @param bracket le bracket contenant la liste des équipes
    @return int la différence entre la puissance de 2 la plus proche et le nombre d'équipes
    La fonction "estPuissancede2" prend en paramètre un bracket contenant la liste des équipes.
    Elle vérifie si le nombre d'équipes est une puissance de 2.
    Si le nombre d'équipes est une puissance de 2, la fonction retourne 0.
    Sinon, la fonction calcule la différence entre la puissance de 2 la plus proche et le nombre d'équipes.
    Elle retourne cette différence.

****************************************************************************************************/
int estPuissancede2(Bracket bracket){
    int puissance = 2;
    int difference = 0;
    int condition = 0;
    while (!condition){
        if(puissance<bracket.nbequipe){
            puissance = puissance*2;
        }else{
            difference=puissance-bracket.nbequipe;
            condition=1;
        }
    }

    return difference;
    
}

/****************************************************************************************************

    @brief Vérifie si le nombre d'équipes dans le bracket est une puissance de 2,
    si ce n'est pas le cas, ajoute des équipes artificielles pour atteindre la puissance de 2 suivante.
    @param bracket Le bracket à vérifier et à mettre à jour si nécessaire.

****************************************************************************************************/
void verifieNbequipeBracket(Bracket *bracket){
    int n=1;
    int taille = 1;
    int difference = estPuissancede2(*bracket);
    int numero = bracket->nbequipe+1;
    bracket->nbequipe=bracket->nbequipe+difference;
    while (difference)
    {
        char *mot=(char *) malloc(sizeof(char *)*(11+taille ));
        sprintf(mot, "EquipeBot-%d", n);
        emfile(&bracket->listequipe, numero,tableauString(mot));
        n++;
        numero++;
        if(n>=puissance(10, taille)){
            taille++;
        }
        difference--;

        free(mot);
    }
}
/****************************************************************************************************

    @brief Calculates the power of a given number with a given exponent.

    @param nombre The base number.

    @param exposant The exponent.

    @return int The result of the operation (nombre^exposant).
****************************************************************************************************/
int puissance(int nombre, int exposant){
    int n=0;
    int resultat=1;
    while (n!=exposant)
    {
        resultat=resultat*nombre;
        n++;
    }

    return resultat;
    
}

/****************************************************************************************************
 * @brief Vérifie si une équipe est éliminée
 * 
 * @param liste Pointeur vers la liste contenant l'équipe à vérifier
 * @return int 1 si l'équipe est éliminée, 0 sinon

****************************************************************************************************/
int estElimine(Liste liste){
    return liste->eliminer!=0;
}

/****************************************************************************************************
 * @brief Calcule le nombre de tours nécessaires pour terminer le tournoi
 * 
 * @param bracket Un pointeur vers la structure Bracket contenant les informations sur le tournoi
 * @return int Le nombre de tours nécessaires pour terminer le tournoi
****************************************************************************************************/
int nbTours(Bracket bracket){
    int i=bracket.nbequipe;
    int compt=0;
    while (i!=1)
    {
        i=i/2;
        compt++;
    }

    return compt;
    
}

/****************************************************************************************************

    @brief Génère une bracket aléatoire en ajoutant des équipes fictives jusqu'à atteindre une puissance de 2 supérieure ou égale au nombre d'équipes donné.
    @param bracket Pointeur vers la bracket à générer.

****************************************************************************************************/
void genereRandomBracket(Bracket *bracket){
    int n=1;
    int taille = 1;
    int difference = estPuissancede2(*bracket)+bracket->nbequipe;
    bracket->nbequipe=difference;
    while (difference)
    {
        char *mot=(char *) malloc(sizeof(char *)*(11+taille ));
        sprintf(mot, "EquipeBot-%d", n);
        emfile(&bracket->listequipe, n,tableauString(mot));
        n++;
        if(n>=puissance(10, taille)){
            taille++;
        }
        difference--;

        free(mot);
    }
}

/****************************************************************************************************

    \brief Trouve le vainqueur du tournoi

    Parcourt la liste des équipes du tournoi pour trouver l'équipe gagnante,

    c'est-à-dire celle qui n'a pas été éliminée.

    \param bracket Le bracket du tournoi

    \return La liste de l'équipe gagnante

****************************************************************************************************/
Liste vainqueurTournoi(Bracket bracket){
    Liste tmp = bracket.listequipe;
    int condition = 1;
    while (!estVideListe(tmp) && condition)
    {
        if (tmp->eliminer==0)
        {
            condition = 0;
        }else{
            tmp=tmp->suivant;
        }
        
    }
    
    return tmp;
}

/****************************************************************************************************
 * @brief Libère la mémoire allouée pour une chaîne de caractères
 *
 * Cette fonction permet de libérer la mémoire allouée pour une chaîne de caractères en utilisant la fonction standard `free`.
 *
 * @param string un pointeur sur la chaîne de caractères à libérer
****************************************************************************************************/
void suppString(char **string){
    free(*string);
    *string=NULL;
}

/****************************************************************************************************

    @brief Fonction qui renvoie le nom de l'équipe correspondant au numéro donné dans une liste chaînée de type Bracket.
    @param i le numéro de l'équipe dont on veut le nom.
    @param bracket la liste chaînée de type Bracket dans laquelle se trouve l'équipe recherchée.
    @return char* le nom de l'équipe si elle existe, NULL sinon.

****************************************************************************************************/
char* nomEquipeListe(int i, Bracket bracket){
    char *null;
    int condition =0;
    Liste tmp=bracket.listequipe;
    if (i>bracket.nbequipe)
    {
        printf("Erreur l'élément introuvable !!!\n");
        return null;
    }
    while (!estVideListe(tmp) && !condition)
    {
        if(tmp->numero==i){
            condition=1;
        }else{
            tmp=tmp->suivant;
        }
    }

    return tmp->equipe;
    
}

/****************************************************************************************************

    @brief Modifie le bracket avec une liste d'équipe provenant d'un autre processus identifié par un PID.

    @param bracket Un pointeur vers la structure de Bracket.

    @param liste Un pointeur vers la liste d'équipe provenant de l'autre processus.
****************************************************************************************************/
void modifiBracketAutrePid(Bracket *bracket, Liste *liste){
    if(estVideListe(bracket->listequipe) || estVideListe(*liste)){
        return;
    }
    int i = (*liste)->numero;
    Liste tmp = bracket->listequipe;
    if((tmp)->numero==i){
        (*liste)->suivant= (tmp)->suivant;
        bracket->listequipe=*liste;
        suppListe(&tmp);
        tmp=NULL;
        return;
    }

    Liste tete = bracket->listequipe;
    int condition = 1;
    while (condition && !estVideListe(tmp))
    {
        usleep(rand()%100000);
        if((tmp)->numero==i){
            (*liste)->suivant= (tmp)->suivant;
            tete->suivant=(*liste);
            suppListe(&tmp);
            tmp=NULL;
            condition = 0;

        }else{
            printf("\t%d\n",(tmp)->numero);
            tete=tmp;
            tmp=(tmp)->suivant;
        }
    }
    

}