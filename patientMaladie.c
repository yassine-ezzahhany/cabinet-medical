#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "patientMaladie.h"
#include "patient.h"
#include "maladie.h"
#include "utile.h"
#include "date.h"

#define BUFFER_SIZE 100
#define filePath "data/patientMaladies.csv"
#define chaineNull "(null)"

PatientMaladie *DLPatientMaladie = NULL;
PatientMaladie *FLPatientMaladie = NULL;

int RemplirLDCPatientMaladie()
{
    char *buffer = NULL, *adresseTab = NULL, *chaineDateDebut = NULL, *chaineDateFin = NULL;
    PatientMaladie *nextPatientMaladie;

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
        nextPatientMaladie = calloc(1, sizeof(PatientMaladie));
        // Affecter les valeurs :
        // ID Patient:
        nextPatientMaladie->idPatient = chaineToInt(strtok(buffer, ";"));
        // EN Maladie:
        nextPatientMaladie->idMaladie = chaineToInt(strtok(NULL, ";"));

        // DATE Debut Maladie:
        chaineDateDebut = dupliquer(strtok(NULL, ";"));
        // DATE FIN MALADIE:
        chaineDateFin = dupliquer(strtok(NULL, ";"));
         // Description:
        nextPatientMaladie->description = dupliquer(strtok(NULL, ";"));
        if (isIdentiquesChaines(nextPatientMaladie->description,chaineNull))
        {
            free(nextPatientMaladie->description);
            nextPatientMaladie->description = NULL;
        }

        // AFFECTER LES DATE :
        nextPatientMaladie->dateDebut = chaineToDate(chaineDateDebut);
        if (!isIdentiquesChaines(chaineDateFin, "0/0/0"))
        {
            nextPatientMaladie->dateFin = chaineToDate(chaineDateFin);
        }
        else
        {
            nextPatientMaladie->dateFin = initialiserDate();
        }
        free(chaineDateDebut);
        free(chaineDateFin);
        chaineDateDebut = (chaineDateFin = NULL);
        // ajouter le PatientMaladie:
        if (DLPatientMaladie == NULL)
        {
            nextPatientMaladie->precident = NULL;
            DLPatientMaladie = nextPatientMaladie;
            FLPatientMaladie = nextPatientMaladie;
        }
        else
        {
            nextPatientMaladie->precident = FLPatientMaladie;
            FLPatientMaladie->suivant = nextPatientMaladie;
            FLPatientMaladie = nextPatientMaladie;
        }
    }
    free(buffer);
    buffer = NULL;
    fclose(file);
    if (FLPatientMaladie)
    {
        FLPatientMaladie->suivant = NULL;
    }
    return 1;
}
void afficherPatientMaladie(PatientMaladie *ptr)
{
    printf("ID PATIENT : %d\nID MALADIE : %d\nDATE DEBUT : %d/%d/%d\nDATE FIN : %d/%d/%d\nDESCRIPTION : %s\n",
           ptr->idPatient, ptr->idMaladie, ptr->dateDebut.jour, ptr->dateDebut.mois, ptr->dateDebut.annee,
           ptr->dateFin.jour, ptr->dateFin.mois, ptr->dateFin.annee, ptr->description);
           printf("-------------------------\n");
}
void afficherMaladiesPatient()
{
    PatientMaladie *ptr = NULL;
    char *chaineId = NULL;
    int id;

    printf("Donnez l'Id de patient : ");
    chaineId = trim(saisirChaine());
    if(isPositifInteger(chaineId))
    {
        id = chaineToInt(chaineId);
        if(!isIdPatientExiste(id))
        {
            printf("Patient n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("Information saisie incorrecte \n");
        return;
    }
    printf("-----------------------------------------------------\n");
    ptr = DLPatientMaladie;
    while (ptr)
    {
        if(ptr->idPatient == id)
        {
            afficherPatientMaladie(ptr);
        }
        ptr = ptr->suivant;
    }
}
void ajouterPatientMaladie()
{
    char *chaineIdPatient = NULL, *chaineIdMaladie = NULL, *chaineDateDebut = NULL, *chaineDateFin = NULL, *description = NULL;
    unsigned int idPatient, idMaladie;
    date dateDebut, dateFin;
    PatientMaladie *nextPatientMaladie = NULL;

    // Lire ID patient:
    printf("Donner l'ID de Patient: : ");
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
    // Lire ID maladie:
    printf("Donner l'ID de maladie: : ");
    chaineIdMaladie = saisirChaine();
    chaineIdMaladie = trim(chaineIdMaladie);
    if (isPositifInteger(chaineIdMaladie))
    {
        idMaladie = chaineToInt(chaineIdMaladie);
        free(chaineIdMaladie);
        if (!isIdMaladieExiste(idPatient))
        {
            printf("Id maladie n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdMaladie);
        return;
    }
    // Lire La date de debut:
    printf("Saisir la date de debut de maladie : ");
    chaineDateDebut = saisirChaine();
    chaineDateDebut = trim(chaineDateDebut);
    if (isChaineDate(chaineDateDebut))
    {
        dateDebut = chaineToDate(chaineDateDebut);
        free(chaineDateDebut);
        if (comparerDates(dateDebut, getDateAujourdhui()) > 0)
        {
            printf("date ilogic\n");
            return;
        }
    }
    else
    {
        printf("Date saisie incorrect\n");
        free(chaineDateDebut);
        return;
    }
    // Lire La date de fin:
    printf("Saisir la date de fin de maladie : ");
    chaineDateFin = saisirChaine();
    chaineDateFin = trim(chaineDateFin);
    if (isChaineDate(chaineDateFin))
    {
        dateFin = chaineToDate(chaineDateFin);
        free(chaineDateFin);
        if (comparerDates(dateFin, dateDebut) < 0)
        {
            dateFin = initialiserDate();
        }
    }
    else
    {
        dateFin = initialiserDate();
        free(chaineDateFin);
    }
    // Lire la description:
    printf("donnez une description : ");
    description = saisirChaine();
    description = trim(description);
    if (!isName(description))
    {
        free(description);
        description = NULL;
    }
    // Ajouter patientMaladie:

    nextPatientMaladie = calloc(1, sizeof(PatientMaladie));
    if (!nextPatientMaladie)
    {
        perror("Erreur d'allocation memoire\n");
        return;
    }
    nextPatientMaladie->idPatient = idPatient;
    nextPatientMaladie->idMaladie = idMaladie;
    nextPatientMaladie->dateDebut = dateDebut;
    nextPatientMaladie->dateFin = dateFin;
    nextPatientMaladie->description = description;
    nextPatientMaladie->precident = FLPatientMaladie;
    nextPatientMaladie->suivant = NULL;
    if (DLPatientMaladie == NULL)
    {
        FLPatientMaladie = (DLPatientMaladie = nextPatientMaladie);
    }
    else
    {
        FLPatientMaladie->suivant = nextPatientMaladie;
        FLPatientMaladie = nextPatientMaladie;
    }
    printf("Patient Maladie saisie correctement\n");
}
void modifierPatientMaladie()
{
    char *chaineIdPatient = NULL, *chaineIdMaladie = NULL, *chaineDateDebut = NULL, *chaineDateFin = NULL, *description = NULL;
    unsigned int idPatient, idMaladie;
    date dateDebut, dateFin;
    PatientMaladie *ptr = NULL;

    // Lire ID patient:
    printf("Donner l'ID de Patient: : ");
    chaineIdPatient = saisirChaine();
    chaineIdPatient = trim(chaineIdPatient);
    if (isPositifInteger(chaineIdPatient))
    {
        idPatient = chaineToInt(chaineIdPatient);
        free(chaineIdPatient);
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdPatient);
        return;
    }
    // Lire ID maladie:
    printf("Donner l'ID de maladie: : ");
    chaineIdMaladie = saisirChaine();
    chaineIdMaladie = trim(chaineIdMaladie);
    if (isPositifInteger(chaineIdMaladie))
    {
        idMaladie = chaineToInt(chaineIdMaladie);
        free(chaineIdMaladie);
    }
    else
    {
        printf("donnee saisie incorrect\n");
        free(chaineIdMaladie);
        return;
    }
    // chercher la patientMaladie:
    ptr = DLPatientMaladie;
    while (ptr)
    {
        if (ptr->idMaladie == idMaladie && ptr->idPatient == idPatient)
        {
            break;
        }
        ptr = ptr->suivant;
    }
    if (ptr == NULL)
    {
        printf("PatientMaladie n'existe pas\n");
        return;
    }
    // Lire La date de debut:
    printf("Saisir la date de debut de maladie : ");
    chaineDateDebut = saisirChaine();
    chaineDateDebut = trim(chaineDateDebut);
    if (isChaineDate(chaineDateDebut))
    {
        dateDebut = chaineToDate(chaineDateDebut);
        free(chaineDateDebut);
        if (!(comparerDates(dateDebut, getDateAujourdhui()) > 0))
        {
            ptr->dateDebut = dateDebut;
        }
    }
    else
    {
        free(chaineDateDebut);
    }
    // Lire La date de fin:
    printf("Saisir la date de fin de maladie : ");
    chaineDateFin = saisirChaine();
    chaineDateFin = trim(chaineDateFin);
    if (isChaineDate(chaineDateFin))
    {
        dateFin = chaineToDate(chaineDateFin);
        free(chaineDateFin);
        if (!(comparerDates(dateFin, dateDebut) < 0))
        {
            ptr->dateFin = dateFin;
        }
    }
    else
    {
        free(chaineDateFin);
    }
    // Lire la description:
    printf("saisir la description : ");
    description = saisirChaine();
    description = trim(description);
    if (!isName(description))
    {
        free(description);
        description = NULL;
    }
    else
    {
        ptr->description = description;
    }
    printf("Patient Maladie modifie correctement\n");
}
void chercherPatientMaladie()
{
    char *chaineIdPatient = NULL, *chaineIdMaladie = NULL, *chaineDateDebut = NULL, *chaineDateFin = NULL, *description = NULL;
    unsigned int idPatient = 0, idMaladie = 0, isValidDateDebut = 0, isValidDateFin = 0;
    date dateDebut, dateFin;
    PatientMaladie *ptr = NULL;

    // Lire ID patient:
    printf("Donner l'ID de Patient: : ");
    chaineIdPatient = saisirChaine();
    chaineIdPatient = trim(chaineIdPatient);
    if (isPositifInteger(chaineIdPatient))
    {
        idPatient = chaineToInt(chaineIdPatient);
    }
    // Lire ID maladie:
    printf("Donner l'ID de maladie: : ");
    chaineIdMaladie = saisirChaine();
    chaineIdMaladie = trim(chaineIdMaladie);
    if (isPositifInteger(chaineIdMaladie))
    {
        idMaladie = chaineToInt(chaineIdMaladie);
    }
    // Lire La date de debut:
    printf("Saisir la date de debut de maladie : ");
    chaineDateDebut = saisirChaine();
    chaineDateDebut = trim(chaineDateDebut);
    if (isChaineDate(chaineDateDebut))
    {
        dateDebut = chaineToDate(chaineDateDebut);
        isValidDateDebut = 1;
    }
    // Lire La date de fin:
    printf("Saisir la date de fin de maladie : ");
    chaineDateFin = saisirChaine();
    chaineDateFin = trim(chaineDateFin);
    if (isChaineDate(chaineDateFin))
    {
        dateFin = chaineToDate(chaineDateFin);
        isValidDateFin = 1;
    }
    // Lire la description:
    description = saisirChaine();
    description = trim(description);
    if (!isName(description))
    {
        description = NULL;
    }
    // Afficher Les patientMaladie :
    ptr = DLPatientMaladie;
    while (ptr)
    {
        printf("---------------------------------------\n");
        if ((!idPatient || ptr->idPatient == idPatient) && (!idMaladie || ptr->idMaladie == idMaladie) && (!isValidDateDebut || !comparerDates(dateDebut, ptr->dateDebut)) && (!isValidDateFin || !comparerDates(dateFin, ptr->dateFin)) && (!description || isIdentiquesChaines(description, ptr->description)))
        {
            afficherPatientMaladie(ptr);
        }
        ptr = ptr->suivant;
    }
    free(chaineIdMaladie);
    free(chaineIdPatient);
    free(chaineDateDebut);
    free(chaineDateFin);
    free(description);
    chaineIdPatient = (chaineIdMaladie = (chaineDateDebut = (chaineDateFin = (description = NULL))));
}
void menuPatientMaladie()
{
    int choix = 0;
    char *chaineChoix = NULL;

    while (1)
    {
        // Affichage de Menu:
        printf("\n--------------------------------------------------\n");
        printf("Choix 1 : Afficher tous les Maladies d'un patient\n--------------------------------------------------\n");
        printf("Choix 2 : chercher un Patient - Maladie\n--------------------------------------------------\n");
        printf("Choix 3 : Ajouter un Patient-Maladie\n--------------------------------------------------\n");
        printf("Choix 4 : Modifier un Patient-Maladie \n--------------------------------------------------\n");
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
            afficherMaladiesPatient();
            break;
        }
        case 2:
        {
            chercherPatientMaladie();
            break;
        }
        case 3:
        {
            ajouterPatientMaladie();
            break;
        }
        case 4:
        {
            modifierPatientMaladie();
            break;
        }
        default:
        {
            printf("Choix introuvable\n");
        }
        }
    }
}
int sauvgarderDonneesPatientMaladie()
{
    FILE *file = NULL;
    PatientMaladie *ptr = NULL;

    file = fopen(filePath, "w");
    if (file == NULL)
    {
        perror("erreur d'ouverture fichier\n");
        return 0;
    }
    ptr = DLPatientMaladie;
    while (ptr)
    {

        fprintf(file, "%d;%d;%d/%d/%d;%d/%d/%d;%s\n",
                ptr->idPatient, ptr->idMaladie, ptr->dateDebut.jour, ptr->dateDebut.mois, ptr->dateDebut.annee,
                ptr->dateFin.jour, ptr->dateFin.mois, ptr->dateFin.annee, ptr->description);
        free(ptr->precident);
        ptr->precident = NULL;
        ptr = ptr->suivant;
    }
    free(FLPatientMaladie);
    DLPatientMaladie = (FLPatientMaladie = NULL);
    return 1;
}