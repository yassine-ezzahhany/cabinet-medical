#ifndef ORDONNANCE_H
#define ORDONNANCE_H
#include "date.h"

struct ordonnance
{
    unsigned int id;
    date dateOrdonnance;
    unsigned int idConsultation;
    struct ordonnance *suivant;
    struct ordonnance *precident;
};
typedef struct ordonnance ordonnance;

int RemplirLDCOrdonnance();
void ajouterOrdonnance();
int isIdOrdonnanceExiste(unsigned int);
void modifierOrdonnance();
void afficherOrdonnance(ordonnance *);
void afficherListeOrdonnance();
void chercherOrdonnance();
void afficherDetailsOrdonnance();
void menuOrdonnance();
int sauvgarderDonneesOrdonnance();

#endif