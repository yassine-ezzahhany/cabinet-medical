#ifndef MALADIE_H
#define MALADIE_H

struct maladie
{
    unsigned int id;
    char *nom;
    char *description;
    struct maladie *suivant;
    struct maladie *precident;
};
typedef struct maladie maladie;

int RemplirLDCMaladies();
void afficherListeMaladies();
void ajouterMaladie();
void modifierMaladie();
void afficherMaladie(maladie *);
void chercherMaladie();
int isIdMaladieExiste(unsigned int);
void menuMaladie();
int sauvgarderMaladies();
#endif