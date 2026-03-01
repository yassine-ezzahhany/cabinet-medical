#ifndef PATIENTMALADIE_H
#define PATIENTMALADIE_H
#include "date.h"

struct PatientMaladie
{
    unsigned int idPatient;
    unsigned int idMaladie;
    char *description;
    date dateDebut;
    date dateFin;
    struct PatientMaladie *suivant;
    struct PatientMaladie *precident;
};
typedef struct PatientMaladie PatientMaladie;

int RemplirLDCPatientMaladie();
void afficherPatientMaladie(PatientMaladie *);
void afficherMaladiesPatient();

void ajouterPatientMaladie();
void modifierPatientMaladie();
void chercherPatientMaladie();
void menuPatientMaladie();
int sauvgarderDonneesPatientMaladie();

#endif