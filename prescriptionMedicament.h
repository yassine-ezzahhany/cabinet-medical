#ifndef PRESCRIPTIONMEDICAMENT_H
#define PRESCRIPTIONMEDICAMENT_H
#include "date.h"

struct prescriptionMedicament
{
    unsigned int idOrdonnance;
    unsigned int idMedicament;
    date dateFin;
    unsigned int quantite;
    struct prescriptionMedicament *suivant;
    struct prescriptionMedicament *precident;
};
typedef struct prescriptionMedicament prescriptionMedicament;

int RemplirLDCPrescriptionMedicament();
void afficherPrescriptionMedicament(prescriptionMedicament *);
void afficherListePrescriptionMedicament();

void ajouterPrescriptionMedicament();
void modifierPrescriptionMedicament();
void chercherPrescriptionMedicament();
void afficherPrescriptionOrdonnance(unsigned int);
void menuPrescriptionMedicament();
int sauvgarderDonneesPrescriptionMedicament();

#endif