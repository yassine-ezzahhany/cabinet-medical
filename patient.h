#ifndef PATIENT_H
#define PATIENT_H

struct patient
{
    unsigned int id;
    char *nom;
    char *prenom;
    char *telephone;
    char *email;
    char *cin;
    struct patient *suivant;
    struct patient *precident;
};
typedef struct patient patient;

int RemplirLDCPatients();
void afficherListePatients();
void ajouterPatient();
void modifierPatient();
void afficherPatient(patient *);
void chercherPatient();
int isIdPatientExiste(unsigned int);
void menuPatient();
int sauvgarderPatients();
#endif