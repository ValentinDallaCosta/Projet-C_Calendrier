#include "evenement.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//Définition de la structure sEvenement avec un titre et une date de debut et de fin
struct sEvenement{char *titre;struct sDate debut;struct sDate fin;};

tEvenement CreerEvenement(const char *titre, struct sDate debut, struct sDate fin)
{
    //Vérifie si les dates sont valides
    if ((EstValide(debut) + EstValide(fin) != 2) || Compare(debut, fin) > 0)
    {
        printf("Mauvaise entrée de date");
        return NULL;
    }

    //Alloue l'espace mémoire de l'évènement
    tEvenement evenement;
    evenement = malloc(sizeof(struct sEvenement));
    //traite l'erreur de malloc
    if (evenement == NULL){perror("Erreur de malloc"); return NULL;}

    //Copie du titre :
    char *title;
    title = malloc((strlen(titre)+1)*sizeof(char));
    if (title == NULL) {perror("Erreur malloc\n"); free(evenement);return NULL;}
    strcpy(title, titre);
    //Implementation de l'évenement, titre, debut et fin 
    evenement->titre = title;
    evenement->debut = debut;
    evenement->fin = fin;
    return evenement;
}

char* Titre(tEvenement evenement){
    //accède au titre et le revoie
    return evenement->titre;
}

struct sDate Debut(tEvenement evenement){
    if (evenement == NULL) {
        perror("Événement invalide");
        struct sDate dateVide = {0}; // Retourne une date vide en cas d'erreur
        return dateVide;
    }
    //accède à la date de debut et la revoie
    struct sDate debut;
    debut = evenement->debut;
    return debut;
}

struct sDate Fin(tEvenement evenement){
    if (evenement == NULL) {
        perror("Événement invalide");
        struct sDate dateVide = {0}; // Retourne une date vide en cas d'erreur
        return dateVide;
    }
    //accède à la date de fin et la revoie
    struct sDate fin;
    fin = evenement->fin;
    return fin;
}

void DetruitEvenement(tEvenement* pEvenement){
    //Traite le cas où le calendrier est déjà libéré
    if (*pEvenement == NULL){printf("Evenement deja libéré");}

    //Sinon on libère le titre puis l'évènement associé
    else {
        free((*pEvenement)->titre);
        free(*pEvenement);
        *pEvenement = NULL;
    }
}

void AfficheEvenement(tEvenement evenement){
    //Alloue un espace pour y mettre la date de debut sous forme YYYYMMDDTHHMM
    char *aff;
    aff = malloc(TAILLE_CHAINE_DATE*sizeof(char));
    if (aff == NULL) {perror("Erreur malloc\n");exit(1);}
    YYYYMMDDTHHMM(aff,Debut(evenement));

    //Alloue un espace pour y mettre la date de fin sous forme YYYYMMDDTHHMM
    char *aff1;
    aff1 = malloc(TAILLE_CHAINE_DATE*sizeof(char));
    if (aff1 == NULL) {perror("Erreur malloc\n");exit(1);}
    YYYYMMDDTHHMM(aff1,Fin(evenement));

    //Afiche l'évènement sous la forme voulue
    printf("%s du %s au %s\n",Titre(evenement),aff,aff1);

    //Libère les espaces qu'on a utilisé pour affichage
    free(aff);
    free(aff1);
}
