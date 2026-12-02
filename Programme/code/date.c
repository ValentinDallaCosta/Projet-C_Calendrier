#include "date.h"

#include <stdio.h>
#include <stdlib.h>

//aide pour la fonction EstValide
static int EstBissextiles(int annee);

static int EstBissextiles(int annee){
    //Renvoie 1 si l'année est bissextile, 0 sinon
    if (annee % 400 == 0){return 1;}
    if (annee % 4 == 0 && annee % 100 != 0){return 1;}
    return 0;
}

int EstValide(const struct sDate date){
    //Vérifie si la minutes et l'heures sont valides (entre 0 et 59)
    if (date.minute >= 60 || date.heure >= 24){
        return 0;
    }

    //Vérifie si le mois est valide (entre 1 et 12)
    if (date.mois > 12 || date.mois < 1){return 0;}

    //Vérifie si un mois de 31 jours est valide (entre 1 et 31)
    if (date.mois == 1 || date.mois == 3 || date.mois == 5 || date.mois == 7 || date.mois == 9 || date.mois == 10 || date.mois == 12){
        if (date.jour > 31 || date.jour < 1){return 0;}
    }

    //Vérifie si le mois de février est valide (entre 1 et 28 ou 29 en cas d'année bissextile)
    else if (date.mois == 2){
        if (EstBissextiles(date.annee) == 1){
            if (date.jour > 29 || date.jour < 1){return 0;}
        }
        else {
            if (date.jour > 28 || date.jour < 1){return 0;}
        }
    }

    //Vérifie si un mois de 30 jours est valide (entre 1 et 30)
    else {
        if (date.jour > 30 || date.jour < 1){return 0;}
    }
    return 1;
}

int Compare(const struct sDate reference, const struct sDate autreDate){
    //Vérifie si les dates sont valides
    if (EstValide(reference) + EstValide(autreDate) != 2){printf("Erreur de date\n");exit(1);}

    //Comparaison des années
    if (reference.annee > autreDate.annee){return 1;}
    else if (reference.annee < autreDate.annee){return -1;}

    //Comparaison des mois
    if (reference.mois > autreDate.mois){return 1;}
    else if (reference.mois < autreDate.mois){return -1;}

    //Comparaison des jour
    if (reference.jour > autreDate.jour){return 1;}
    else if (reference.jour < autreDate.jour){return -1;}
    
    //Comparaison des heures
    if (reference.heure > autreDate.heure){return 1;}
    else if (reference.heure < autreDate.heure){return -1;}

    //Comparaison des minutes
    if (reference.minute > autreDate.minute){return 1;}
    else if (reference.minute < autreDate.minute){return -1;}

    //Cas où les dates sont égales
    return 0;
}

int Appartient(const struct sDate date, const struct sDate debut, const struct sDate fin){
    //Vérifie si les dates sont valides
    if (EstValide(date) + EstValide(debut) + EstValide(fin) != 3){printf("Erreur de date\n");exit(1);}

    //Compare si la date est après la date de debut et avant la date de fin 
    //ou si la date est égale à l'une des deux
    if ((Compare(date,debut) == 1 && Compare(date,fin) == -1) || Compare(date,debut) == 0 || Compare(date,fin) == 0){return 1;}

    return 0;
}

int Chevauche(const struct sDate debut1, const struct sDate fin1, const struct sDate debut2, const struct sDate fin2){
    //Vérifie si les dates sont valides
    if (EstValide(debut1) + EstValide(debut2) + EstValide(fin1) + EstValide(fin2) != 4){printf("Erreur de date\n");exit(1);}

    return Compare(debut1, fin2) <= 0 && Compare(debut2, fin1) <= 0;
}

void YYYYMMDDTHHMM(char* destination, const struct sDate date){
    //Vérifie si les dates sont valides
    if (EstValide(date) == 0){printf("Erreur de date\n");exit(1);}

    //ajoute les diffférentes valeurs de la date dans la destination
    sprintf(destination, "%04d%02d%02dT%02d%02d", date.annee,date.mois,date.jour,date.heure,date.minute);
}
