#ifndef RESULTATRADIO_H
#define RESULTATRADIO_H

typedef struct ResultatRadio
{
    int IdOrdonnance;
    int IdRadio;
    int EstFait;
    char *Details;
    char *Resultat;
    struct ResultatRadio *next;
    struct ResultatRadio *last;
} ResultatRadio;

int charge_donneeResultatRadio();
int save_resultatRadioInfo();
void clear_resultatRadio();
void ajouterResultatRadio();
void modifierResultatRadio();
void menu_resultatRadio();
void afficherResultatRadioParOrdonnance(int idOrdonnance);
#endif // RESULTATRADIO_H
