#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utile.h"
#include "date.h"
#include "ordonnance.h"
#include "prescriptionMedicament.h"
#include "resultatAnalyse.h"
#include "resultatRadio.h"
#include "consultation.h"
#define BUFFER_SIZE 100
#define filePath "data/ordonnances.csv"

ordonnance *DLOrdonnance = NULL;
ordonnance *FLOrdonnance = NULL;
unsigned int DernierIdOrdonnance = 0;

int RemplirLDCOrdonnance()
{
    char *buffer = NULL, *adresseTab = NULL, *chaineDateordonnance = NULL;
    ordonnance *nextOrdonnance;

    FILE *file = fopen(filePath, "r");
    if (file == NULL)
    {
        perror("erreur d'ouverture fichier\n");
        return 0;
    }

    buffer = calloc(BUFFER_SIZE, sizeof(char));
    while (fgets(buffer, BUFFER_SIZE, file))
    {
        adresseTab = strchr(buffer, '\n');
        if (adresseTab)
        {
            *adresseTab = '\0';
        }
        nextOrdonnance = calloc(1, sizeof(ordonnance));
        // Affecter les valeurs :
        // ID:
        nextOrdonnance->id = chaineToInt(strtok(buffer, ";"));
        // DATE RENDEZ VOUS:
        chaineDateordonnance = dupliquer(strtok(NULL, ";"));
        // ID Consultation:
        nextOrdonnance->idConsultation = chaineToInt(strtok(NULL, ";"));
        // AFFECTER LES DATE :
        nextOrdonnance->dateOrdonnance = chaineToDate(chaineDateordonnance);
        free(chaineDateordonnance);
        chaineDateordonnance = NULL;
        // ajouter le ordonnance:
        if (DLOrdonnance == NULL)
        {
            nextOrdonnance->precident = NULL;
            DLOrdonnance = nextOrdonnance;
            FLOrdonnance = nextOrdonnance;
        }
        else
        {
            nextOrdonnance->precident = FLOrdonnance;
            FLOrdonnance->suivant = nextOrdonnance;
            FLOrdonnance = nextOrdonnance;
        }
    }
    free(buffer);
    buffer = NULL;
    fclose(file);
    if (FLOrdonnance)
    {
        FLOrdonnance->suivant = NULL;
        DernierIdOrdonnance = FLOrdonnance->id;
    }
    return 1;
}
void ajouterOrdonnance()
{
    char *chaineIdConsultation = NULL, *chaineDate = NULL;
    unsigned int idConsultation;
    date date;
    ordonnance *nextOrdonnance = NULL;

    // Lire La date:
    printf("Saisir la date d'Ordonnance : ");
    chaineDate = saisirChaine();
    chaineDate = trim(chaineDate);
    if (isChaineDate(chaineDate))
    {
        date = chaineToDate(chaineDate);
        free(chaineDate);
    }
    else
    {
        printf("Date saisie incorrect\n");
        free(chaineDate);
        return;
    }
    // Lire ID Consultation:
    printf("Donner l'ID de Consultation: : ");
    chaineIdConsultation = saisirChaine();
    chaineIdConsultation = trim(chaineIdConsultation);
    if (isPositifInteger(chaineIdConsultation))
    {
        idConsultation = chaineToInt(chaineIdConsultation);
        if(!isIdConsultationExiste(idConsultation))
        {
            printf("Id Consultation n'existe pas\n");
            return;
        }
        free(chaineIdConsultation);
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdConsultation);
        return;
    }
    // Ajouter l'Ordonnance:

    nextOrdonnance = calloc(1, sizeof(ordonnance));
    if (!nextOrdonnance)
    {
        perror("Erreur d'allocation memoire\n");
        return;
    }
    nextOrdonnance->id = ++DernierIdOrdonnance;
    nextOrdonnance->dateOrdonnance = date;
    nextOrdonnance->idConsultation = idConsultation;
    nextOrdonnance->precident = FLOrdonnance;
    nextOrdonnance->suivant = NULL;
    if (DLOrdonnance == NULL)
    {
        FLOrdonnance = (DLOrdonnance = nextOrdonnance);
    }
    else
    {
        FLOrdonnance->suivant = nextOrdonnance;
        FLOrdonnance = nextOrdonnance;
    }
    printf("Ordonnance saisie correctement\n");
    return;
}
int isIdOrdonnanceExiste(unsigned int idOrdonnance)
{
    ordonnance *ptr = NULL;

    ptr = DLOrdonnance;
    while (ptr)
    {
        if (ptr->id == idOrdonnance)
        {
            return 1;
        }
        ptr = ptr->suivant;
    }
    return 0;
}
void modifierOrdonnance()
{
    char *chaineIdOrdonnance = NULL, *chaineDate = NULL, *chaineIdConsultation = NULL;
    unsigned int idOrdonnance, idConsultation;
    date date;
    ordonnance *ptr = NULL;

    // Lire ID Ordonnance:
    printf("Donner l'ID Ordonnance : ");
    chaineIdOrdonnance = saisirChaine();
    chaineIdOrdonnance = trim(chaineIdOrdonnance);
    if (isPositifInteger(chaineIdOrdonnance))
    {
        idOrdonnance = chaineToInt(chaineIdOrdonnance);
        free(chaineIdOrdonnance);
        if (!isIdOrdonnanceExiste(idOrdonnance))
        {
            printf("Id Ordonnance n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdOrdonnance);
        return;
    }
    // Chercher l'@ memoire d'ordonnance:
    ptr = DLOrdonnance;
    while (ptr)
    {
        if (ptr->id == idOrdonnance)
        {
            break;
        }
        ptr = ptr->suivant;
    }
    // Lire la nouvelle Date:
    printf("Saisir la nouvelle date  : ");
    chaineDate = saisirChaine();
    chaineDate = trim(chaineDate);
    if (isChaineDate(chaineDate))
    {
        date = chaineToDate(chaineDate);
        free(chaineDate);
        ptr->dateOrdonnance = date;
    }
    else
    {
        printf("Date saisie incorrect\n");
        free(chaineDate);
    }
    // Lire ID Consultation:
    printf("Donner l'ID Consultation: ");
    chaineIdConsultation = saisirChaine();
    chaineIdConsultation = trim(chaineIdConsultation);
    if (isPositifInteger(chaineIdConsultation))
    {
        idConsultation = chaineToInt(chaineIdConsultation);
        free(chaineIdConsultation);
        if(!isIdConsultationExiste(idConsultation))
        {
            printf("Id Ordonnance n'existe pas\n");
            return;
        }
        ptr->idConsultation = idConsultation;
    }
}
void afficherOrdonnance(ordonnance *ptr)
{
    printf("ID : %d\nDATE D'ORDONNANCE : %d/%d/%d\nID CONSULTATION :  %d\n", ptr->id, ptr->dateOrdonnance.jour, ptr->dateOrdonnance.mois, ptr->dateOrdonnance.annee,
           ptr->idConsultation);
}
void afficherListeOrdonnance()
{
    ordonnance *ptr = NULL;

    printf("-----------------------------------------------------\n");
    ptr = DLOrdonnance;
    while (ptr)
    {
        afficherOrdonnance(ptr);
        ptr = ptr->suivant;
    }
}
void chercherOrdonnance()
{
    ordonnance *ptr = NULL;
    char *chaineIdConsultation = NULL, *chaineIdOrdonnance = NULL, *chaineDateOrdonnance = NULL;
    unsigned int idConsultation = 0, idOrdonnance = 0, isValidDate = 0;
    date date;

    // Lire ID Consultation:
    printf("Donner l'ID Consultation: ");
    chaineIdConsultation = saisirChaine();
    chaineIdConsultation = trim(chaineIdConsultation);
    if (isPositifInteger(chaineIdConsultation))
    {
        idConsultation = chaineToInt(chaineIdConsultation);
    }
    // Lire ID Ordonnance:
    printf("Donner l'ID Ordonnance: ");
    chaineIdOrdonnance = saisirChaine();
    chaineIdOrdonnance = trim(chaineIdOrdonnance);
    if (isPositifInteger(chaineIdOrdonnance))
    {
        idOrdonnance = chaineToInt(chaineIdOrdonnance);
    }
    // Lire La date :
    printf("Saisir la date d'ordonnance: ");
    chaineDateOrdonnance = saisirChaine();
    chaineDateOrdonnance = trim(chaineDateOrdonnance);
    if (isChaineDate(chaineDateOrdonnance))
    {
        date = chaineToDate(chaineDateOrdonnance);
        isValidDate = 1;
    }

    // Afficher les ordonnances:
    printf("-----------------------------------------------------\n");
    ptr = DLOrdonnance;
    while (ptr)
    {
        if ((!idOrdonnance || ptr->id == idOrdonnance) && (!isValidDate || !comparerDates(date, ptr->dateOrdonnance)) && (!idConsultation || ptr->idConsultation == idConsultation))
        {
            afficherOrdonnance(ptr);
        }
        ptr = ptr->suivant;
    }
    free(chaineDateOrdonnance);
    free(chaineIdConsultation);
    free(chaineIdOrdonnance);
    chaineDateOrdonnance = (chaineIdConsultation = (chaineIdOrdonnance = NULL));
}
void afficherDetailsOrdonnance()
{
    char *chaineIdOrdonnance = NULL;
    unsigned int idOrdonnance = 0;

    printf("donner ID Ordonnance : ");
    chaineIdOrdonnance = saisirChaine();
    chaineIdOrdonnance = trim(chaineIdOrdonnance);
    if (isPositifInteger(chaineIdOrdonnance))
    {
        idOrdonnance = chaineToInt(chaineIdOrdonnance);
        free(chaineIdOrdonnance);
        if (!isIdOrdonnanceExiste(idOrdonnance))
        {
            printf("Id ordonnance n'existe pas\n");
            return;
        }
        // Les appels:
        printf("-----------------------------------------------------\n");
        afficherPrescriptionOrdonnance(idOrdonnance);
        afficherResultatAnalyseParOrdonnance(idOrdonnance);
        afficherResultatRadioParOrdonnance(idOrdonnance);
    }
    else
    {
        printf("donnee saisie incorrect\n");
        return;
    }
}
void menuOrdonnance()
{
    int choix = 0;
    char *chaineChoix = NULL;

    while (1)
    {
        // Affichage de Menu:
        printf("\n--------------------------------------------------\n");
        printf("Choix 1 : Afficher tous les Ordonnances\n--------------------------------------------------\n");
        printf("Choix 2 : chercher une ordonnance\n--------------------------------------------------\n");
        printf("Choix 3 : Ajouter une ordonnance\n--------------------------------------------------\n");
        printf("Choix 4 : Modifier une ordonnance via sa ID\n--------------------------------------------------\n");
        printf("Choix 5 : Afficher details ordonnance via sa ID\n--------------------------------------------------\n");
        printf("Choix 0 : changer le menu\n--------------------------------------------------\n\n");
        // Traitement des choix :
        printf("-----------------------------------------\n");
    A:
        printf("Veuillez saisir votre choix : ");
        chaineChoix = saisirChaine();
        chaineChoix = trim(chaineChoix);
        if (isPositifInteger(chaineChoix))
        {
            choix = chaineToInt(chaineChoix);
        }
        else
        {
            printf("reponse incorrect\n");
            goto A;
        }
        switch (choix)
        {
        case 0:
        {
            printf("Changement de Menu\n");
            printf("-----------------------------------------\n");
            return;
        }
        case 1:
        {
            afficherListeOrdonnance();
            break;
        }
        case 2:
        {
            chercherOrdonnance();
            break;
        }
        case 3:
        {
            ajouterOrdonnance();
            break;
        }
        case 4:
        {
            modifierOrdonnance();
            break;
        }
        case 5:
        {
            afficherDetailsOrdonnance();
            break;
        }

        default:
        {
            printf("Choix introuvable\n");
        }
        }
    }
}
int sauvgarderDonneesOrdonnance()
{
    FILE *file = NULL;
    ordonnance *ptr = NULL;

    file = fopen(filePath, "w");
    if (file == NULL)
    {
        perror("erreur d'ouverture fichier\n");
        return 0;
    }
    ptr = DLOrdonnance;
    while (ptr)
    {
        fprintf(file, "%d;%d/%d/%d;%d\n",
                ptr->id, ptr->dateOrdonnance.jour, ptr->dateOrdonnance.mois, ptr->dateOrdonnance.annee, ptr->idConsultation);
        free(ptr->precident);
        ptr->precident = NULL;
        ptr = ptr->suivant;
    }
    free(FLOrdonnance);
    DLOrdonnance = (FLOrdonnance = NULL);
    return 1;
}