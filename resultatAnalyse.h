#ifndef RESULTATANALYSE_H
#define RESULTATANALYSE_H

#include "analyse.h"
#include "ordonnance.h"
#include "utile.h"

typedef struct ResultatAnalyse
{
    int IdOrdonnance;
    int IdAnalyse;
    int EstFait;
    char *Details;
    char *Resultat;
    struct ResultatAnalyse *next;
    struct ResultatAnalyse *last;
} ResultatAnalyse;

int charge_donneeResultatAnalyse();
int save_resultatAnalyseInfo();
void clear_resultatAnalyse();
void ajouterResultatAnalyse();
void modifierResultatAnalyse();
void menu_resultatAnalyse();
void afficherResultatAnalyseParOrdonnance(int idOrdonnance);
#endif