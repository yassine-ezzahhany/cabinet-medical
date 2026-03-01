#ifndef ANALYSE_H
#define ANALYSE_H

typedef struct Analyse
{
    int IdAnalyse;
    char *TypeAnalyse;
    struct Analyse *next;
    struct Analyse *last;
} Analyse;

int charge_donneeAnalyse();
void AjouterAnalyse();
void afficherAnalyses();
void clean_listeAnalyse();
int save_Analyse_info();
int isIdAnalyseExist(int Id);
void menu_analyse();
#endif // ANALYSE_H
