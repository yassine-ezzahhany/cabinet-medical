#ifndef CONSULTATION_H
#define CONSULTATION_H

#include "date.h"
#include "medecin.h"

typedef struct Consultation
{
    int Id;
    date Date;
    char *Motif;
    char *Description;
    int estControle;
    int IdConsultation; // Dans le cas de contrôle, cette variable stocke l'ID de la consultation à laquelle elle fait référence.
    int IdPatient;
    int IdMedecin;
   
    struct Consultation *next;
    struct Consultation *last;
} Consultation;

int charge_donneeConsultation();
void AjouterConsultation();

void AfficherListeConsultation();
void afficherConsultationParDate();
void afficherConsultationParPatient();
void afficherConsultationParMedecin();

void modifierConsultation();
int save_Consultation_info();
void clean_listeConsultation();
int isIdConsultationExiste(int id);
void menu_consultation();
#endif // CONSULTATION_H
