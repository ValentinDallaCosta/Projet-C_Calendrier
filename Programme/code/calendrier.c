#include "calendrier.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int AjouterEvenement(tCalendrier* pCalendrier, tEvenement evenement){
    tCalendrier courant = *pCalendrier;

    //Traite le cas où le calendrier est vide et donc le pointeur calendrier pointe vers l'ajout
    if (*pCalendrier == NULL){
        tCalendrier ajout;
        ajout = malloc(sizeof(struct sCalendrier));
        if (ajout == NULL){perror("Erreur malloc"); exit(1);}
        ajout -> pEvenement = evenement;
        ajout -> pSuivant = NULL;
        
        *pCalendrier = ajout;
    }

    //Sinon on va parcourir le tableau pour ajouter notre calendrier à la fin
    else {
        //parcours du calendrier
        while (courant -> pSuivant  != NULL){
            //Vérification pour savoir si un évènement n'a pas deja le meme nom ou n'est pas sur la même periode
            if (strcmp(Titre(PremierEvenement(courant)), Titre(evenement)) == 0){return -1;}
            if (Chevauche(Debut(PremierEvenement(courant)),Fin(PremierEvenement(courant)),Debut(evenement),Fin(evenement)) == 1){return -1;}
            courant = SuiteDuCalendrier(courant);
        }
        
        //Vérification pour savoir si un évènement n'a pas deja le meme nom ou n'est pas sur la même periode
        if (strcmp(Titre(PremierEvenement(courant)), Titre(evenement)) == 0){return -1;}
        if (Chevauche(Debut(PremierEvenement(courant)),Fin(PremierEvenement(courant)),Debut(evenement),Fin(evenement)) == 1){return -1;}
        tCalendrier ajout;
        ajout = malloc(sizeof(struct sCalendrier));
        if (ajout == NULL){perror("Erreur malloc"); exit(1);}

        //Ajout a la fin du calendrier
        ajout -> pEvenement = evenement;
        ajout -> pSuivant = NULL;

        courant -> pSuivant = ajout;
    }

    return 0;
}

tEvenement PremierEvenement(tCalendrier calendrier){
    return calendrier->pEvenement;
}

tCalendrier SuiteDuCalendrier(tCalendrier calendrier){
    return calendrier -> pSuivant;
}

void DetruitCalendrier(tCalendrier* pCalendrier){
    //cas ou le calendrier est deja vide
    if (*pCalendrier == NULL){printf("Calendrier deja libéré");}

    else {
        tCalendrier courant = *pCalendrier;
        tCalendrier suivant;
        //parcours le calendrier et libère un à un les evenements
        while (courant != NULL){
            suivant = courant->pSuivant;;
            DetruitEvenement(&(courant->pEvenement));
            courant->pEvenement = NULL;
            free(courant);
            courant = suivant;
        }

        //force le calendrier a NULL
        *pCalendrier = NULL;
    }
}

void AfficheCalendrier(tCalendrier calendrier){
    tCalendrier courant = calendrier;
    //parcours le calendrier et affiche un à un les evenements
    while (courant != NULL){
        AfficheEvenement(PremierEvenement(courant));
        courant = SuiteDuCalendrier(courant);
    }
}

int SupprimeEvenementsPeriode(tCalendrier* pCalendrier, struct sDate debut, struct sDate fin){
    tCalendrier courant = *pCalendrier;
    tCalendrier precedent = NULL;
    int compteur = 0;
    int nbevenement = 0;
    tCalendrier asupprimer;

    while (courant != NULL){
        nbevenement ++;
        //parcours le calendrier et verifie si l'evenement chevauche avec la fonction associée
        if (Chevauche(Debut(PremierEvenement(courant)),Fin(PremierEvenement(courant)),debut,fin) == 1){
            //si c'est le cas on supprime l'evenement et change son pointeur 
            asupprimer = courant;
            if (precedent == NULL){*pCalendrier = SuiteDuCalendrier(courant);}
            
            else {precedent -> pSuivant = SuiteDuCalendrier(courant);}
            
            courant = SuiteDuCalendrier(courant);
            //puis on detruit l'evenement
            DetruitEvenement(&(asupprimer-> pEvenement));
            free(asupprimer);
            compteur ++;
        }
        else {
            precedent = courant;
            courant = SuiteDuCalendrier(courant);
            }
        
    }

    //force le calendrier a NULL si on a supprimé tout les evenements
    if (nbevenement == compteur){*pCalendrier = NULL;}
    
    return compteur;
}
    
int ExportCalendrier(tCalendrier calendrier, const char* fichier){
    FILE *f;
    f = fopen(fichier, "wt");

    if (f == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return -1;
    }

    fprintf(f, "BEGIN:VCALENDAR\nVERSION:2.0\n"); 

    //on parcourt le calendrier et ecrit dans le ficher les phrases voulues
    tCalendrier courant = calendrier;
    while (courant != NULL){
        char *aff;
        aff = malloc(TAILLE_CHAINE_DATE*sizeof(char));
        if (aff == NULL) {perror("Erreur malloc\n");exit(1);}
        YYYYMMDDTHHMM(aff,Debut(PremierEvenement(courant)));
        char *aff1;
        aff1 = malloc(TAILLE_CHAINE_DATE*sizeof(char));
        if (aff1 == NULL) {perror("Erreur malloc\n");exit(1);}
        YYYYMMDDTHHMM(aff1,Fin(PremierEvenement(courant)));
        fprintf(f,"BEGIN:VEVENT\nSUMMARY:%s\nDTSTART:%s00\nDTEND:%s00\nEND:VEVENT\n",Titre(PremierEvenement(courant)), aff, aff1); 
        free(aff);
        free(aff1);
        courant = SuiteDuCalendrier(courant);
    }
    fprintf(f, "END:VCALENDAR\n");

    fclose(f);
    return 0;
}