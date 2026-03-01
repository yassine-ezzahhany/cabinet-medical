#ifndef MEDECIN_H
#define MEDECIN_H

typedef struct medecin
{
    int IdMedecin;
    char *Nom;
    char *Prenom;
    char *Email;
    char *Telephone;
    char *Adresse;
    char *Cin;
    int NombrePatientPeriode;
    float PrixConsultation;
    struct medecin *next;
    struct medecin *last;
} medecin;

// Function prototypes
int charge_donneeMedecin();
void AjouterMedecin();
int save_Medecin_info();
void afficherMedecins();
void afficherMedecin(int id);
void UpdateMedecin(int id);
void clean_listeMedecin();
int getNbPatientsPeriode(int id);
int isIdMedecinExiste(int id);
void menuMedecin();
#endif // MEDECIN_H
