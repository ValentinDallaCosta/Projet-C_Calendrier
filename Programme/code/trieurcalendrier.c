#include "trieurcalendrier.h"

#include <stdio.h>
#include <stdlib.h>

static int NombreEvenements(tCalendrier calendrier)
{
    int nombre = 0;
    while (calendrier != NULL) {
        nombre++;
        calendrier = SuiteDuCalendrier(calendrier);
    }
    return nombre;
}

static int CompareEvenements(const void *premier, const void *second)
{
    const tEvenement evenement1 = *(const tEvenement *)premier;
    const tEvenement evenement2 = *(const tEvenement *)second;
    return Compare(Debut(evenement1), Debut(evenement2));
}

void TriCalendrier(tCalendrier calendrier)
{
    if (calendrier == NULL) {
        return;
    }

    int nombre = NombreEvenements(calendrier);
    tEvenement *evenements = malloc((size_t)nombre * sizeof(*evenements));
    if (evenements == NULL) {
        perror("Erreur malloc");
        exit(1);
    }

    tCalendrier courant = calendrier;
    for (int i = 0; i < nombre; i++) {
        evenements[i] = PremierEvenement(courant);
        courant = SuiteDuCalendrier(courant);
    }

    qsort(evenements, (size_t)nombre, sizeof(*evenements), CompareEvenements);

    courant = calendrier;
    for (int i = 0; i < nombre; i++) {
        courant->pEvenement = evenements[i];
        courant = SuiteDuCalendrier(courant);
    }

    free(evenements);
}
