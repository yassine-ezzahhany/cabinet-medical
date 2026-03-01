#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "prescriptionMedicament.h"
#include "ordonnance.h"
#include "medicament.h"
#include "utile.h"
#include "date.h"

#define BUFFER_SIZE 100
#define filePath "data/prescriptionMedicaments.csv"
#define chaineNull "(null)"

prescriptionMedicament *DLPrescriptionMedicament = NULL;
prescriptionMedicament *FLPrescriptionMedicament = NULL;

int RemplirLDCPrescriptionMedicament()
{
    char *buffer = NULL, *adresseTab = NULL, *chaineDateFin = NULL;
    prescriptionMedicament *nextPrescriptionMedicament;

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
        nextPrescriptionMedicament = calloc(1, sizeof(prescriptionMedicament));
        // Affecter les valeurs :
        // ID Ordonnance:
        nextPrescriptionMedicament->idOrdonnance = chaineToInt(strtok(buffer, ";"));
        // ID Medicament:
        nextPrescriptionMedicament->idMedicament = chaineToInt(strtok(NULL, ";"));
        // Quantite:
        nextPrescriptionMedicament->quantite = chaineToInt(strtok(NULL, ";"));
        // DATE FIN Medicament:
        chaineDateFin = dupliquer(strtok(NULL, ";"));
        // AFFECTER La DATE :
        if (!isIdentiquesChaines(chaineDateFin, "0/0/0"))
        {
            nextPrescriptionMedicament->dateFin = chaineToDate(chaineDateFin);
        }
        else
        {
            nextPrescriptionMedicament->dateFin = initialiserDate();
        }
        free(chaineDateFin);
        chaineDateFin = NULL;
        // ajouter le PrescriptionMedicament:
        if (DLPrescriptionMedicament == NULL)
        {
            nextPrescriptionMedicament->precident = NULL;
            DLPrescriptionMedicament = nextPrescriptionMedicament;
            FLPrescriptionMedicament = nextPrescriptionMedicament;
        }
        else
        {
            nextPrescriptionMedicament->precident = FLPrescriptionMedicament;
            FLPrescriptionMedicament->suivant = nextPrescriptionMedicament;
            FLPrescriptionMedicament = nextPrescriptionMedicament;
        }
    }
    free(buffer);
    buffer = NULL;
    fclose(file);
    if (FLPrescriptionMedicament)
    {
        FLPrescriptionMedicament->suivant = NULL;
    }
    return 1;
}
void afficherPrescriptionMedicament(prescriptionMedicament *ptr)
{
    printf("ID ORDONNANCE : %d\nID MEDICAMENT : %d\nDATE FIN : %d/%d/%d\nQUANTITY : %d\n",
           ptr->idOrdonnance, ptr->idMedicament, ptr->dateFin.jour, ptr->dateFin.mois, ptr->dateFin.annee, ptr->quantite);
}
void afficherListePrescriptionMedicament()
{
    prescriptionMedicament *ptr = NULL;

    printf("\n---------------------------------------------------\n");
    ptr = DLPrescriptionMedicament;
    while (ptr)
    {
        afficherPrescriptionMedicament(ptr);
        ptr = ptr->suivant;
    }
}
void ajouterPrescriptionMedicament()
{
    char *chaineIdOrdonnance = NULL, *chaineIdMedicament = NULL, *chaineDateFin = NULL, *chaineQuantite = NULL;
    unsigned int idOrdonnance, idMedicament, quantite;
    date dateFin;
    prescriptionMedicament *nextPrescriptionMedicament = NULL;

    // Lire ID Ordonnance:
    printf("Donner l'ID de Ordonnance: : ");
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
    // Lire ID Medicament:
    printf("Donner l'ID de Medicament: : ");
    chaineIdMedicament = saisirChaine();
    chaineIdMedicament = trim(chaineIdMedicament);
    if (isPositifInteger(chaineIdMedicament))
    {
        idMedicament = chaineToInt(chaineIdMedicament);
        free(chaineIdMedicament);
        if (!isIdMedicamentExiste(idOrdonnance))
        {
            printf("Id Medicament n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdMedicament);
        return;
    }
    // Lire La date de fin:
    printf("Saisir la date de fin de Medicament : ");
    chaineDateFin = saisirChaine();
    chaineDateFin = trim(chaineDateFin);
    if (isChaineDate(chaineDateFin))
    {
        dateFin = chaineToDate(chaineDateFin);
        free(chaineDateFin);
        if (comparerDates(dateFin, getDateAujourdhui()) <= 0)
        {
            printf("date ilogic");
            return;
        }
    }
    else
    {
        dateFin = initialiserDate();
        free(chaineDateFin);
    }
    // Lire la quantite:
    chaineQuantite = saisirChaine();
    chaineQuantite = trim(chaineQuantite);
    if (isPositifInteger(chaineQuantite))
    {
        quantite = chaineToInt(chaineQuantite);
        free(chaineQuantite);
    }
    else
    {
        printf("donnee incorrect\n");
        free(chaineQuantite);
        return;
    }
    // Ajouter PrescriptionMedicament:

    nextPrescriptionMedicament = calloc(1, sizeof(prescriptionMedicament));
    if (!nextPrescriptionMedicament)
    {
        perror("Erreur d'allocation memoire\n");
        return;
    }
    nextPrescriptionMedicament->idOrdonnance = idOrdonnance;
    nextPrescriptionMedicament->idMedicament = idMedicament;
    nextPrescriptionMedicament->dateFin = dateFin;
    nextPrescriptionMedicament->quantite = quantite;
    nextPrescriptionMedicament->precident = FLPrescriptionMedicament;
    nextPrescriptionMedicament->suivant = NULL;
    if (DLPrescriptionMedicament == NULL)
    {
        FLPrescriptionMedicament = (DLPrescriptionMedicament = nextPrescriptionMedicament);
    }
    else
    {
        FLPrescriptionMedicament->suivant = nextPrescriptionMedicament;
        FLPrescriptionMedicament = nextPrescriptionMedicament;
    }
    printf("Ordonnance Medicament saisie correctement\n");
}
void modifierPrescriptionMedicament()
{
    char *chaineIdOrdonnance = NULL, *chaineIdMedicament = NULL, *chaineDateFin = NULL, *chaineQuantite = NULL;
    unsigned int idOrdonnance, idMedicament, quantite;
    date dateFin;
    prescriptionMedicament *ptr = NULL;

    // Lire ID Ordonnance:
    printf("Donner l'ID de Ordonnance: : ");
    chaineIdOrdonnance = saisirChaine();
    chaineIdOrdonnance = trim(chaineIdOrdonnance);
    if (isPositifInteger(chaineIdOrdonnance))
    {
        idOrdonnance = chaineToInt(chaineIdOrdonnance);
        free(chaineIdOrdonnance);
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdOrdonnance);
        return;
    }
    // Lire ID Medicament:
    printf("Donner l'ID de Medicament: : ");
    chaineIdMedicament = saisirChaine();
    chaineIdMedicament = trim(chaineIdMedicament);
    if (isPositifInteger(chaineIdMedicament))
    {
        idMedicament = chaineToInt(chaineIdMedicament);
        free(chaineIdMedicament);
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdMedicament);
        return;
    }
    // chercher la PrescriptionMedicament:
    ptr = DLPrescriptionMedicament;
    while (ptr)
    {
        if (ptr->idMedicament == idMedicament && ptr->idOrdonnance == idOrdonnance)
        {
            break;
        }
        ptr = ptr->suivant;
    }
    if (ptr == NULL)
    {
        printf(" PrescriptionMedicament n'existe pas\n");
        return;
    }
    // Lire La date de fin:
    printf("Saisir la date de fin de Medicament : ");
    chaineDateFin = saisirChaine();
    chaineDateFin = trim(chaineDateFin);
    if (isChaineDate(chaineDateFin))
    {
        dateFin = chaineToDate(chaineDateFin);
        free(chaineDateFin);
        if (!(comparerDates(dateFin, getDateAujourdhui()) <= 0))
        {
            ptr->dateFin = dateFin;
        }
    }
    else
    {
        free(chaineDateFin);
    }
    // Lire la quantite:
    chaineQuantite = saisirChaine();
    chaineQuantite = trim(chaineQuantite);
    if (isPositifInteger(chaineQuantite))
    {
        quantite = chaineToInt(chaineQuantite);
        ptr->quantite = quantite;
        free(chaineQuantite);
    }
    else
    {
        free(chaineQuantite);
    }
    printf("Prescription Medicament modifie correctement\n");
}
void chercherPrescriptionMedicament()
{
    char *chaineIdOrdonnance = NULL, *chaineIdMedicament = NULL, *chaineDateFin = NULL, *chaineQuantite = NULL;
    unsigned int idOrdonnance = 0, idMedicament = 0, quantite = 0, isValidDateFin = 0;
    date dateFin;
    prescriptionMedicament *ptr = NULL;

    // Lire ID Ordonnance:
    printf("Donner l'ID de Ordonnance: : ");
    chaineIdOrdonnance = saisirChaine();
    chaineIdOrdonnance = trim(chaineIdOrdonnance);
    if (isPositifInteger(chaineIdOrdonnance))
    {
        idOrdonnance = chaineToInt(chaineIdOrdonnance);
    }
    // Lire ID Medicament:
    printf("Donner l'ID de Medicament: : ");
    chaineIdMedicament = saisirChaine();
    chaineIdMedicament = trim(chaineIdMedicament);
    if (isPositifInteger(chaineIdMedicament))
    {
        idMedicament = chaineToInt(chaineIdMedicament);
    }
    // Lire La date de fin:
    printf("Saisir la date de fin de Medicament : ");
    chaineDateFin = saisirChaine();
    chaineDateFin = trim(chaineDateFin);
    if (isChaineDate(chaineDateFin))
    {
        dateFin = chaineToDate(chaineDateFin);
        isValidDateFin = 1;
    }
    // Lire la description:
    chaineQuantite = saisirChaine();
    chaineQuantite = trim(chaineQuantite);
    if (isPositifInteger(chaineQuantite))
    {
        quantite = chaineToInt(chaineQuantite);
    }
    // Afficher Les PrescriptionMedicament :
    ptr = DLPrescriptionMedicament;
    while (ptr)
    {
        if ((!idOrdonnance || ptr->idOrdonnance == idOrdonnance) && (!idMedicament || ptr->idMedicament == idMedicament) && (!isValidDateFin || !comparerDates(dateFin, ptr->dateFin)) && (!quantite || ptr->quantite == quantite))
        {
            afficherPrescriptionMedicament(ptr);
        }
        ptr = ptr->suivant;
    }
    free(chaineIdMedicament);
    free(chaineIdOrdonnance);
    free(chaineDateFin);
    free(chaineQuantite);
    chaineIdOrdonnance = (chaineIdMedicament = (chaineDateFin = (chaineQuantite = NULL)));
}
void afficherPrescriptionOrdonnance(unsigned int idOrdonnance)
{
    prescriptionMedicament *ptr = NULL;

    printf("\n--------------------------------------------------\n");
    ptr = DLPrescriptionMedicament;
    while (ptr)
    {
        if (ptr->idOrdonnance == idOrdonnance)
        {
            afficherPrescriptionMedicament(ptr);
            return;
        }
        ptr = ptr->suivant;
    }
}
void menuPrescriptionMedicament()
{
    int choix = 0;
    char *chaineChoix = NULL;

    while (1)
    {
        // Affichage de Menu:
        printf("\n--------------------------------------------------\n");
        printf("Choix 1 : Afficher tous les Prescriptions - Medicaments\n--------------------------------------------------\n");
        printf("Choix 2 : chercher un Prescription - Medicament\n--------------------------------------------------\n");
        printf("Choix 3 : Ajouter un Prescription-Medicament\n--------------------------------------------------\n");
        printf("Choix 4 : Modifier un Prescription-Medicament \n--------------------------------------------------\n");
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
            afficherListePrescriptionMedicament();
            break;
        }
        case 2:
        {
            chercherPrescriptionMedicament();
            break;
        }
        case 3:
        {
            ajouterPrescriptionMedicament();
            break;
        }
        case 4:
        {
            modifierPrescriptionMedicament();
            break;
        }
        default:
        {
            printf("Choix introuvable\n");
        }
        }
    }
}
int sauvgarderDonneesPrescriptionMedicament()
{
    FILE *file = NULL;
    prescriptionMedicament *ptr = NULL;

    file = fopen(filePath, "w");
    if (file == NULL)
    {
        perror("erreur d'ouverture fichier\n");
        return 0;
    }
    ptr = DLPrescriptionMedicament;
    while (ptr)
    {
        fprintf(file, "%d;%d;%d/%d/%d;%d\n",
                ptr->idOrdonnance, ptr->idMedicament, ptr->dateFin.jour, ptr->dateFin.mois, ptr->dateFin.annee,
                ptr->quantite);
        free(ptr->precident);
        ptr->precident = NULL;
        ptr = ptr->suivant;
    }
    free(FLPrescriptionMedicament);
    DLPrescriptionMedicament = (FLPrescriptionMedicament = NULL);
    return 1;
}