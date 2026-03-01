#ifndef MEDICAMENT_H
#define MEDICAMENT_H

typedef struct medicament
{
    int IdMedicament;
    char *designation;
    int momentPrise;    // 0 avant ; 1 apres ; 
    int nombrefoisjour;
    struct medicament *next;
    struct medicament *last;

} medicament;

// medicament *begin;
int charge_donneeMedicament();
void ajouter_medicament();
void afficherMedicaments();
int isIdMedicamentExiste(int Id);
int save_medicament_info();
void clear_medicament_lc();

void menuMedicament();
#endif // MEDICAMENT_H
