#include "calendrier.h"
#include "trieurcalendrier.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int assertions;

#define CHECK(condition) \
    do { \
        assertions++; \
        if (!(condition)) { \
            fprintf(stderr, "Échec ligne %d : %s\n", __LINE__, #condition); \
            exit(EXIT_FAILURE); \
        } \
    } while (0)

static struct sDate date(unsigned int annee, unsigned char mois,
                         unsigned char jour, unsigned char heure,
                         unsigned char minute)
{
    struct sDate resultat = {annee, mois, jour, heure, minute};
    return resultat;
}

static tEvenement creer_evenement(const char *titre, struct sDate debut,
                                  struct sDate fin)
{
    tEvenement evenement = CreerEvenement(titre, debut, fin);
    CHECK(evenement != NULL);
    return evenement;
}

static int nombre_evenements(tCalendrier calendrier)
{
    int nombre = 0;
    while (calendrier != NULL) {
        nombre++;
        calendrier = SuiteDuCalendrier(calendrier);
    }
    return nombre;
}

static void tester_dates(void)
{
    CHECK(EstValide(date(2024, 2, 29, 23, 59)));
    CHECK(!EstValide(date(2023, 2, 29, 12, 0)));
    CHECK(!EstValide(date(2024, 4, 31, 12, 0)));
    CHECK(!EstValide(date(2024, 0, 10, 12, 0)));
    CHECK(!EstValide(date(2024, 13, 10, 12, 0)));
    CHECK(!EstValide(date(2024, 1, 0, 12, 0)));
    CHECK(!EstValide(date(2024, 1, 10, 24, 0)));
    CHECK(!EstValide(date(2024, 1, 10, 12, 60)));

    CHECK(Compare(date(2024, 1, 1, 10, 0), date(2024, 1, 1, 10, 0)) == 0);
    CHECK(Compare(date(2023, 12, 31, 23, 59), date(2024, 1, 1, 0, 0)) < 0);
    CHECK(Compare(date(2024, 1, 1, 10, 1), date(2024, 1, 1, 10, 0)) > 0);

    struct sDate debut = date(2024, 2, 1, 8, 0);
    struct sDate fin = date(2024, 2, 1, 10, 0);
    CHECK(Appartient(debut, debut, fin));
    CHECK(Appartient(date(2024, 2, 1, 9, 0), debut, fin));
    CHECK(Appartient(fin, debut, fin));
    CHECK(!Appartient(date(2024, 2, 1, 10, 1), debut, fin));

    CHECK(Chevauche(debut, fin, date(2024, 2, 1, 9, 0),
                    date(2024, 2, 1, 11, 0)));
    CHECK(Chevauche(debut, fin, date(2024, 2, 1, 8, 30),
                    date(2024, 2, 1, 9, 0)));
    CHECK(!Chevauche(debut, fin, date(2024, 2, 1, 10, 1),
                     date(2024, 2, 1, 11, 0)));
    CHECK(Chevauche(debut, fin, debut, fin));

    char representation[TAILLE_CHAINE_DATE];
    YYYYMMDDTHHMM(representation, date(2024, 10, 28, 15, 34));
    CHECK(strcmp(representation, "20241028T1534") == 0);
    puts("Dates : OK");
}

static void tester_evenements(void)
{
    char titre[] = "reunion";
    struct sDate debut = date(2024, 3, 4, 9, 0);
    struct sDate fin = date(2024, 3, 4, 10, 0);
    tEvenement evenement = creer_evenement(titre, debut, fin);

    titre[0] = 'X';
    CHECK(strcmp(Titre(evenement), "reunion") == 0);
    CHECK(Compare(Debut(evenement), debut) == 0);
    CHECK(Compare(Fin(evenement), fin) == 0);

    DetruitEvenement(&evenement);
    CHECK(evenement == NULL);
    puts("Événements : OK");
}

static void tester_calendrier_et_tri(void)
{
    tCalendrier calendrier = NULL;
    tEvenement tardif = creer_evenement("tardif",
        date(2024, 5, 3, 9, 0), date(2024, 5, 3, 10, 0));
    tEvenement tot = creer_evenement("tot",
        date(2024, 5, 1, 9, 0), date(2024, 5, 1, 10, 0));
    tEvenement milieu = creer_evenement("milieu",
        date(2024, 5, 2, 9, 0), date(2024, 5, 2, 10, 0));
    tEvenement doublon = creer_evenement("tot",
        date(2024, 5, 4, 9, 0), date(2024, 5, 4, 10, 0));
    tEvenement chevauchement = creer_evenement("chevauchement",
        date(2024, 5, 3, 10, 0), date(2024, 5, 3, 11, 0));

    CHECK(AjouterEvenement(&calendrier, tardif) == 0);
    CHECK(AjouterEvenement(&calendrier, tot) == 0);
    CHECK(AjouterEvenement(&calendrier, milieu) == 0);
    CHECK(nombre_evenements(calendrier) == 3);
    CHECK(strcmp(Titre(PremierEvenement(calendrier)), "tardif") == 0);
    CHECK(SuiteDuCalendrier(calendrier) != NULL);
    CHECK(AjouterEvenement(&calendrier, doublon) == -1);
    CHECK(AjouterEvenement(&calendrier, chevauchement) == -1);
    DetruitEvenement(&doublon);
    DetruitEvenement(&chevauchement);

    TriCalendrier(calendrier);
    tCalendrier courant = calendrier;
    CHECK(strcmp(Titre(PremierEvenement(courant)), "tot") == 0);
    courant = SuiteDuCalendrier(courant);
    CHECK(strcmp(Titre(PremierEvenement(courant)), "milieu") == 0);
    courant = SuiteDuCalendrier(courant);
    CHECK(strcmp(Titre(PremierEvenement(courant)), "tardif") == 0);

    CHECK(SupprimeEvenementsPeriode(&calendrier,
        date(2024, 5, 1, 8, 0), date(2024, 5, 2, 10, 0)) == 2);
    CHECK(nombre_evenements(calendrier) == 1);
    CHECK(strcmp(Titre(PremierEvenement(calendrier)), "tardif") == 0);
    CHECK(SupprimeEvenementsPeriode(&calendrier,
        date(2024, 5, 3, 9, 0), date(2024, 5, 3, 10, 0)) == 1);
    CHECK(calendrier == NULL);

    TriCalendrier(calendrier);
    puts("Calendrier et tri : OK");
}

static void tester_export(void)
{
    const char *chemin = "test-export.ics";
    tCalendrier calendrier = NULL;
    tEvenement evenement = creer_evenement("revue",
        date(2024, 6, 12, 14, 30), date(2024, 6, 12, 15, 30));
    CHECK(AjouterEvenement(&calendrier, evenement) == 0);
    CHECK(ExportCalendrier(calendrier, chemin) == 0);

    FILE *fichier = fopen(chemin, "r");
    CHECK(fichier != NULL);
    char contenu[512];
    size_t longueur = fread(contenu, 1, sizeof(contenu) - 1, fichier);
    contenu[longueur] = '\0';
    CHECK(fclose(fichier) == 0);
    CHECK(strstr(contenu, "BEGIN:VCALENDAR") != NULL);
    CHECK(strstr(contenu, "SUMMARY:revue") != NULL);
    CHECK(strstr(contenu, "DTSTART:20240612T143000") != NULL);
    CHECK(strstr(contenu, "DTEND:20240612T153000") != NULL);
    CHECK(strstr(contenu, "END:VCALENDAR") != NULL);
    CHECK(remove(chemin) == 0);

    DetruitCalendrier(&calendrier);
    puts("Export : OK");
}

int main(void)
{
    tester_dates();
    tester_evenements();
    tester_calendrier_et_tri();
    tester_export();
    printf("%d vérifications réussies.\n", assertions);
    return EXIT_SUCCESS;
}
