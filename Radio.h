#ifndef RADIO_H
#define RADIO_H

typedef struct Radio
{
    int IdRadio;
    char *TypeRadio;
    struct Radio *next;
    struct Radio *last;
} Radio;

int charge_donneeRadio();
void AjouterRadio();
void afficherRadios();
void clean_listeRadio();
int save_Radio_info();
int isIdRadioExist(int Id);
void menu_radio();
#endif // ANALYSE_H
