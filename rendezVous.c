#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rendezVous.h"
#include "patient.h"
#include "medecin.h"
#include "utile.h"
#include "date.h"

#define BUFFER_SIZE 100
#define filePath "data/rendezVous.csv"

rendezVous *DLRDV = NULL;
rendezVous *FLRDV = NULL;
unsigned int DernierIdRDV = 0;



int RemplirLDCRendezVous()
{
    char *buffer = NULL, *adresseTab = NULL, *chaineDatePriseRendezVous = NULL, *chaineDateRendezVous = NULL;
    rendezVous *nextRendezVous;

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
        nextRendezVous = calloc(1, sizeof(rendezVous));
        // Affecter les valeurs :
        // ID:
        nextRendezVous->id = chaineToInt(strtok(buffer, ";"));
        // EN MATIN:
        nextRendezVous->EnMatin = chaineToInt(strtok(NULL, ";"));
        // DATE PRISE RENDEZVOUS:
        chaineDatePriseRendezVous = dupliquer(strtok(NULL, ";"));
        // DATE RENDEZ VOUS:
        chaineDateRendezVous = dupliquer(strtok(NULL, ";"));
        // ID PATIENT:
        nextRendezVous->idPatient = chaineToInt(strtok(NULL, ";"));
        // ID MEDECIN:
        nextRendezVous->idMedecin = chaineToInt(strtok(NULL, ";"));
        // AFFECTER LES DATE :
        nextRendezVous->datePriseRendezVous = chaineToDate(chaineDatePriseRendezVous);
        nextRendezVous->dateRendezVous = chaineToDate(chaineDateRendezVous);
        free(chaineDatePriseRendezVous);
        free(chaineDateRendezVous);
        chaineDatePriseRendezVous = (chaineDateRendezVous = NULL);
        // ajouter le rendezVous:
        if (DLRDV == NULL)
        {
            nextRendezVous->precident = NULL;
            DLRDV = nextRendezVous;
            FLRDV = nextRendezVous;
        }
        else
        {
            nextRendezVous->precident = FLRDV;
            FLRDV->suivant = nextRendezVous;
            FLRDV = nextRendezVous;
        }
    }
    free(buffer);
    buffer = NULL;
    fclose(file);
    if (FLRDV)
    {
        FLRDV->suivant = NULL;
        DernierIdRDV = FLRDV->id;
    }
    return 1;
}
void afficherRendezVous(rendezVous *ptr)
{
 printf("ID RENDEZ-VOUS : %d\n", ptr->id);
printf("SEANCE MATIN   : %s\n", ptr->EnMatin?"oui":"non");
printf("DATE DE PRISE  : %d/%d/%d\n", ptr->datePriseRendezVous.jour, ptr->datePriseRendezVous.mois, ptr->datePriseRendezVous.annee);
printf("DATE RENDEZ-VOUS : %d/%d/%d\n", ptr->dateRendezVous.jour, ptr->dateRendezVous.mois, ptr->dateRendezVous.annee);
printf("ID PATIENT     : %d\n", ptr->idPatient);
printf("ID MEDECIN     : %d\n", ptr->idMedecin);

}
void afficherListeRendezVous()
{
    rendezVous *ptr = NULL;

    printf("\n---------------------------------------------------\n");
    ptr = DLRDV;
    while (ptr)
    {
        afficherRendezVous(ptr);
        ptr = ptr->suivant;
    }
}
int getNbRendezVous(date date, unsigned int enMatin, unsigned int idMedecin)
{
    rendezVous *ptr = DLRDV;
    int cpt = 0;

    while (ptr)
    {
        if (ptr->idMedecin == idMedecin && ptr->EnMatin == enMatin && !comparerDates(ptr->dateRendezVous, date))
        {
            cpt++;
        }
        ptr = ptr->suivant;
    }
    return cpt;
}
int ajouterRendezVousListe(unsigned int enMatin, date dateRendezVous, unsigned int idPatient, unsigned int idMedecin)
{
    rendezVous *nextRendezVous = NULL;

    nextRendezVous = calloc(1, sizeof(rendezVous));
    if (!nextRendezVous)
    {
        perror("Erreur d'allocation memoire\n");
        return 0;
    }
    nextRendezVous->id = ++DernierIdRDV;
    nextRendezVous->EnMatin = enMatin;
    nextRendezVous->datePriseRendezVous = getDateAujourdhui();
    nextRendezVous->dateRendezVous = dateRendezVous;
    nextRendezVous->idPatient = idPatient;
    nextRendezVous->idMedecin = idMedecin;
    nextRendezVous->precident = FLRDV;
    nextRendezVous->suivant = NULL;
    if (DLRDV == NULL)
    {
        FLRDV = (DLRDV = nextRendezVous);
    }
    else
    {
        FLRDV->suivant = nextRendezVous;
        FLRDV = nextRendezVous;
    }
    return 1;
}
void reserverRendezVous()
{
    char *chaineIdPatient = NULL, *chaineIdMedecin = NULL, *chaineDate = NULL;
    unsigned int idPatient, idMedecin, nbRendezVous = 0;
    date date;

    // Lire ID PATIENT:
    printf("Donner l'ID de patient : ");
    chaineIdPatient = saisirChaine();
    chaineIdPatient = trim(chaineIdPatient);
    if (isPositifInteger(chaineIdPatient))
    {
        idPatient = chaineToInt(chaineIdPatient);
        if (!isIdPatientExiste(idPatient))
        {
            printf("Id patient n'existe pas\n");
            return;
        }
        free(chaineIdPatient);
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdPatient);
        return;
    }
    // LIRE ID MEDECIN:
    printf("Donner l'ID de medecin : ");
    chaineIdMedecin = saisirChaine();
    chaineIdMedecin = trim(chaineIdMedecin);
    if (isPositifInteger(chaineIdMedecin))
    {
        idMedecin = chaineToInt(chaineIdMedecin);
        if (!isIdMedecinExiste(idPatient))
        {
            printf("Id patient n'existe pas\n");
            return;
        }
        free(chaineIdMedecin);
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdMedecin);
        return;
    }
    // Lire La date:
    printf("Saisir la date de RDV : ");
    chaineDate = saisirChaine();
    chaineDate = trim(chaineDate);
    if (isChaineDate(chaineDate))
    {
        date = chaineToDate(chaineDate);
        free(chaineDate);
        if (comparerDates(date, getDateAujourdhui()) < 0)
        {
            printf("Date saisie incorrect\n");
            return;
        }
    }
    else
    {
        printf("Date saisie incorrect\n");
        free(chaineDate);
        return;
    }
    // Reserve En Matin En Matin:
    nbRendezVous = getNbRendezVous(date, 1, idMedecin);
    if (nbRendezVous < getNbPatientsPeriode(idMedecin))
    {
        // inserer le RDV:
        if (ajouterRendezVousListe(1, date, idPatient, idMedecin))
        {
            printf("Rendez vous Reserve en matin avec succes\n");
            return;
        }
    }
    // Reserver En Soir:
    nbRendezVous = getNbRendezVous(date, 0, idMedecin);
    if (nbRendezVous < getNbPatientsPeriode(idMedecin))
    {
        // inserer le RDV:
        if (ajouterRendezVousListe(0, date, idPatient, idMedecin))
        {
            printf("Rendez vous Reserve l'apres midi avec succes\n");
            return;
        }
    }
    // Le jour est sature:
    printf("Creneau est sature\n");
    return;
}
void reserverRendezVousInstantane()
{
    char *chaineIdPatient = NULL, *chaineIdMedecin = NULL;
    unsigned int idPatient, idMedecin;

    // Lire ID PATIENT:
    printf("Donner l'ID de patient : ");
    chaineIdPatient = saisirChaine();
    chaineIdPatient = trim(chaineIdPatient);
    if (isPositifInteger(chaineIdPatient))
    {
        idPatient = chaineToInt(chaineIdPatient);
        free(chaineIdPatient);
        if (!isIdPatientExiste(idPatient))
        {
            printf("Id patient n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdPatient);
        return;
    }
    // LIRE ID MEDECIN:
    printf("Donner l'ID de medecin : ");
    chaineIdMedecin = saisirChaine();
    chaineIdMedecin = trim(chaineIdMedecin);
    if (isPositifInteger(chaineIdMedecin))
    {
        idMedecin = chaineToInt(chaineIdMedecin);
        free(chaineIdMedecin);
        if (!isIdMedecinExiste(idPatient))
        {
            printf("Id patient n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdMedecin);
        return;
    }
    // Ajouter Le RDV:
    if (ajouterRendezVousListe(1, getDateAujourdhui(), idPatient, idMedecin))
    {
        printf("Rendez vous instantane Reserve avec succes\n");
    }
}
int isIdRendezVousExiste(unsigned int id)
{
    rendezVous *ptr = NULL;

    ptr = DLRDV;
    while (ptr)
    {
        if (ptr->id == id)
        {
            return 1;
        }
        ptr = ptr->suivant;
    }
    return 0;
}
void modifierRendezVous()
{
    char *chaineIdRDV = NULL, *chaineDate = NULL;
    unsigned int idRDV, nbRDV, idMedecin;
    date date;
    rendezVous *ptr = NULL;

    // Lire ID RDV:
    printf("Donner l'ID RDV : ");
    chaineIdRDV = saisirChaine();
    chaineIdRDV = trim(chaineIdRDV);
    if (isPositifInteger(chaineIdRDV))
    {
        idRDV = chaineToInt(chaineIdRDV);
        free(chaineIdRDV);
        if (!isIdRendezVousExiste(idRDV))
        {
            printf("Id RDV n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdRDV);
        return;
    }
    // Lire la nouvelle Date:
    printf("Saisir la nouvelle date  : ");
    chaineDate = saisirChaine();
    chaineDate = trim(chaineDate);
    if (isChaineDate(chaineDate))
    {
        date = chaineToDate(chaineDate);
        free(chaineDate);
        if (comparerDates(date, getDateAujourdhui()) < 0)
        {
            printf("Date saisie incorrect\n");
            return;
        }
    }
    else
    {
        printf("Date saisie incorrect\n");
        free(chaineDate);
        return;
    }
    // Chercher Le ID MEDECIN :
    ptr = DLRDV;
    while (ptr)
    {
        if (ptr->id == idRDV)
        {
            idMedecin = ptr->idMedecin;
            break;
        }
        ptr = ptr->suivant;
    }
    // Reserve En Matin:
    nbRDV = getNbRendezVous(date, 1, idMedecin);
    if (nbRDV < getNbPatientsPeriode(idMedecin))
    {
        // modifier le RDV:
        ptr->dateRendezVous = date;
        ptr->EnMatin = 1;
        printf("Rendez vous modifie en matin avec succes\n");
        return;
    }
    // Reserver En Soir:
    nbRDV = getNbRendezVous(date, 0, idMedecin);
    if (nbRDV < getNbPatientsPeriode(idMedecin))
    {
        // modifier le RDV:
        ptr->dateRendezVous = date;
        ptr->EnMatin = 0;
        printf("Rendez vous modifie en apres midi avec succes\n");
        return;
    }
    // Le jour est sature:
    printf("Creneau Demande est sature\n");
    return;
}
void annulerRendezVous()
{
    char *chaineIdRDV = NULL;
    unsigned int idRDV;
    rendezVous *ptr = NULL;

    // Lire ID RDV:
    printf("Donner l'ID RDV : ");
    chaineIdRDV = saisirChaine();
    chaineIdRDV = trim(chaineIdRDV);
    if (isPositifInteger(chaineIdRDV))
    {
        idRDV = chaineToInt(chaineIdRDV);
        free(chaineIdRDV);
        if (!isIdRendezVousExiste(idRDV))
        {
            printf("Id RDV n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdRDV);
        return;
    }
    // Supprimer le RDV :
    ptr = DLRDV;
    while (ptr)
    {
        if (ptr->id == idRDV)
        {
            // La liste contien un seul client:
            if (DLRDV == FLRDV)
            {
                FLRDV = (DLRDV = NULL);
            }
            else if (ptr == DLRDV)
            {
                DLRDV = ptr->suivant;
                DLRDV->precident = NULL;
            }
            else if (ptr == FLRDV)
            {
                FLRDV = ptr->precident;
                FLRDV->suivant = NULL;
            }
            else
            {
                ptr->precident->suivant = ptr->suivant;
                ptr->suivant->precident = ptr->precident;
            }
            free(ptr);
            printf("RDV supprime avec succes\n");
            return;
        }
        ptr = ptr->suivant;
    }
}
void chercherRDV()
{
    char *chaineIdMedecin = NULL, *chaineDate = NULL, *chaineIdPatient = NULL, *chaineEnMatin = NULL, *chaineDatePrise = NULL;
    unsigned int idMedecin = 0, idPatient = 0, enMatin = 2, isValidDate = 0, isValidDatePrise = 0, cpt = 0;
    date date, datePrise;
    rendezVous *ptr = NULL;

    // LIRE ID MEDECIN:
    printf("Donner l'ID de medecin : ");
    chaineIdMedecin = saisirChaine();
    chaineIdMedecin = trim(chaineIdMedecin);
    if (isPositifInteger(chaineIdMedecin))
    {
        idMedecin = chaineToInt(chaineIdMedecin);
    }
    // LIRE ID PATIENT:
    printf("Donner l'ID de patient : ");
    chaineIdPatient = saisirChaine();
    chaineIdPatient = trim(chaineIdPatient);
    if (isPositifInteger(chaineIdPatient))
    {
        idPatient = chaineToInt(chaineIdPatient);
    }
    // Lire La date de prise:
    printf("Saisir la date de prise de RDV : ");
    chaineDatePrise = saisirChaine();
    chaineDatePrise = trim(chaineDatePrise);
    if (isChaineDate(chaineDatePrise))
    {
        datePrise = chaineToDate(chaineDatePrise);
        isValidDatePrise = 1;
    }
    // Lire La date de RDV:
    printf("Saisir la date de RDV : ");
    chaineDate = saisirChaine();
    chaineDate = trim(chaineDate);
    if (isChaineDate(chaineDate))
    {
        date = chaineToDate(chaineDate);
        isValidDate = 1;
    }
    // Lire la periode :
    printf("Donner la periode de RDV : (1 : Matin | 0 : Apres Midi) ");
    chaineEnMatin = saisirChaine();
    chaineEnMatin = trim(chaineEnMatin);
    if (isPositifInteger(chaineEnMatin))
    {
        enMatin = chaineToInt(chaineEnMatin);
        if (enMatin != 0 && enMatin != 1)
        {
            enMatin = 2;
        }
    }
    // Afficher Les RDV:
    printf("\n------------------------------------------------------\n");
    ptr = DLRDV;
    while (ptr)
    {
        if ((!idMedecin || ptr->idMedecin == idMedecin) && (!idPatient || ptr->idPatient == idPatient) &&
            (enMatin == 2 || ptr->EnMatin == enMatin) && (!isValidDatePrise || !comparerDates(ptr->datePriseRendezVous, datePrise)) && (!isValidDate || !comparerDates(ptr->dateRendezVous, date)))
        {
            cpt++;
            afficherRendezVous(ptr);
        }
        ptr = ptr->suivant;
    }
    printf("Les nombres de RDV affiches : %d\n", cpt);
    free(chaineIdMedecin);
    free(chaineDate);
    free(chaineIdPatient);
    free(chaineEnMatin);
    free(chaineDatePrise);
    chaineIdMedecin = (chaineDate = (chaineIdPatient = (chaineEnMatin = (chaineDatePrise = NULL))));
}
void menuRendezVous()
{
    int choix = 0;
    char *chaineChoix = NULL;

    while (1)
    {
        // Affichage de Menu:
        printf("\n--------------------------------------------------\n");
        printf("Choix 1 : Afficher tous les Rendez Vous\n--------------------------------------------------\n");
        printf("Choix 2 : chercher un Rendez Vous\n--------------------------------------------------\n");
        printf("Choix 3 : Reserver un Rendez Vous\n--------------------------------------------------\n");
        printf("Choix 4 : Reserver un Rendez Vous Instantane\n--------------------------------------------------\n");
        printf("Choix 5 : Modifier un Rendez Vous via son ID\n--------------------------------------------------\n");
        printf("Choix 6 : Annuler un Rendez Vous via son ID\n--------------------------------------------------\n");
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
            afficherListeRendezVous();
            break;
        }
        case 2:
        {
            chercherRDV();
            break;
        }
        case 3:
        {
            reserverRendezVous();
            break;
        }
        case 4:
        {
            reserverRendezVousInstantane();
            break;
        }
        case 5:
        {
            modifierRendezVous();
            break;
        }
        case 6:
        {
            annulerRendezVous();
            break;
        }
        default:
        {
            printf("Choix introuvable\n");
        }
        }
    }
}
int sauvgarderDonneesRDV()
{
    FILE *file = NULL;
    rendezVous *ptr = NULL;

    file = fopen(filePath, "w");
    if (file == NULL)
    {
        perror("erreur d'ouverture fichier\n");
        return 0;
    }
    ptr = DLRDV;
    while (ptr)
    {
        fprintf(file, "%d;%d;%d/%d/%d;%d/%d/%d;%d;%d\n",
                ptr->id, ptr->EnMatin, ptr->datePriseRendezVous.jour, ptr->datePriseRendezVous.mois, ptr->datePriseRendezVous.annee,
                ptr->dateRendezVous.jour, ptr->dateRendezVous.mois, ptr->dateRendezVous.annee, ptr->idPatient, ptr->idMedecin);
        free(ptr->precident);
        ptr->precident = NULL;
        ptr = ptr->suivant;
    }
    free(FLRDV);
    DLRDV = (FLRDV = NULL);
    return 1;
}