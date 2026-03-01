#ifndef RENDEZVOUS_H
#define RENDEZVOUS_H
#include "date.h"

struct rendezVous
{
    unsigned int id;
    unsigned int EnMatin;
    date datePriseRendezVous;
    date dateRendezVous;
    unsigned int idPatient;
    unsigned int idMedecin;
    struct rendezVous *suivant;
    struct rendezVous *precident;
};
typedef struct rendezVous rendezVous;

int RemplirLDCRendezVous();
void afficherRendezVous(rendezVous *);
void afficherListeRendezVous();
int getNbRendezVous(date, unsigned int, unsigned int);
int ajouterRendezVousListe(unsigned int, date, unsigned int, unsigned int);
void reserverRendezVous();
void reserverRendezVousInstantane();
int isIdRendezVousExiste(unsigned int);
void modifierRendezVous();
void annulerRendezVous();
void chercherRDV();
void menuRendezVous();
int sauvgarderDonneesRDV();

#endif