#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utile.h"
#include "patient.h"

#define BUFFER_SIZE 100
#define filePath "data/patients.csv"
#define chaineNull "(null)"

patient *DLPatient = NULL;
patient *FLPatient = NULL;
static int DernierIdPatient = 0;

int RemplirLDCPatients()
{
    char *buffer = NULL, *adresseTab = NULL;
    patient *nextPatient;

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
        nextPatient = calloc(1, sizeof(patient));
        // Affecter les valeurs :
        // ID:
        nextPatient->id = chaineToInt(strtok(buffer, ";"));
        // NOM:
        nextPatient->nom = dupliquer(strtok(NULL, ";"));
        // PRENOM:
        nextPatient->prenom = dupliquer(strtok(NULL, ";"));
        // TELEPHONE:
        nextPatient->telephone = dupliquer(strtok(NULL, ";"));
        if (isIdentiquesChaines(nextPatient->telephone, "(null)"))
        {
            free(nextPatient->telephone);
            nextPatient->telephone = NULL;
        }
        // EMAIL:
        nextPatient->email = dupliquer(strtok(NULL, ";"));
        if (isIdentiquesChaines(nextPatient->email, "(null)"))
        {
            free(nextPatient->email);
            nextPatient->email = NULL;
        }
        // CIN:
        nextPatient->cin = dupliquer(strtok(NULL, ";"));
        if (isIdentiquesChaines(nextPatient->cin, "(null)"))
        {
            free(nextPatient->cin);
            nextPatient->cin = NULL;
        }
        // ajouter le patient:
        if (DLPatient == NULL)
        {
            nextPatient->precident = NULL;
            DLPatient = nextPatient;
            FLPatient = nextPatient;
        }
        else
        {
            nextPatient->precident = FLPatient;
            FLPatient->suivant = nextPatient;
            FLPatient = nextPatient;
        }
    }
    free(buffer);
    buffer = NULL;
    fclose(file);
    if (FLPatient)
    {
        FLPatient->suivant = NULL;
        DernierIdPatient = FLPatient->id;
    }
    return 1;
}
void afficherListePatients()
{
    printf("-----------------------------------------------------\n");

    patient *ptr = DLPatient;
    while (ptr)
    {
        afficherPatient(ptr);
        ptr = ptr->suivant;
    }
}
void ajouterPatient()
{
    char *nom = NULL, *prenom = NULL, *telephone = NULL, *email = NULL, *cin = NULL;
    patient *nouveauPatient = NULL;

    // Nom et Prenom:
    printf("saisir le nom : ");
    nom = saisirChaine();
    nom = trim(nom);
    printf("saisir le prenom : ");
    prenom = saisirChaine();
    prenom = trim(prenom);
    if (!isName(nom) || !isName(prenom))
    {
        printf("Informations saisies incorrect\n");
        free(nom);
        free(prenom);
        nom = (prenom = NULL);
        return;
    }
    // Telephone:
    printf("saisir le telephone : ");
    telephone = saisirChaine();
    telephone = trim(telephone);
    if (!isTelephone(telephone))
    {
        free(telephone);
        telephone = NULL;
    }
    // Email:
    printf("saisir l'email : ");
    email = saisirChaine();
    email = trim(email);
    if (!isEmail(email))
    {
        free(email);
        email = NULL;
    }
    // CIN :
    printf("saisir le Num CIN : ");
    cin = trim(saisirChaine());
    if (!isCin(cin))
    {
        free(cin);
        cin = NULL;
    }
    // Ajouter le nouveau patient au liste:
    nouveauPatient = calloc(1, sizeof(patient));
    if (!nouveauPatient)
    {
        printf("Erreur d'allocation memoire\n");
        return;
    }
    nouveauPatient->id = ++DernierIdPatient;
    nouveauPatient->nom = nom;
    nouveauPatient->prenom = prenom;
    nouveauPatient->telephone = telephone;
    nouveauPatient->email = email;
    nouveauPatient->cin = cin;

    nouveauPatient->precident = FLPatient;
    nouveauPatient->suivant = NULL;
    if (DLPatient == NULL)
    {
        FLPatient = (DLPatient = nouveauPatient);
    }
    else
    {
        FLPatient->suivant = nouveauPatient;
        FLPatient = nouveauPatient;
    }

    return;
}
void modifierPatient()
{
    char *strid = NULL, *nom = NULL, *prenom = NULL, *telephone = NULL, *email = NULL, *cin = NULL;
    unsigned int id;
    patient *ptr = NULL;

    // Lire le ID:
    printf("Donner l'ID de patient a modifier : ");
    strid = trim(saisirChaine());
    if (isPositifInteger(strid))
    {
        id = chaineToInt(strid);
        free(strid);
        strid = NULL;
        if (!isIdPatientExiste(id))
        {
            printf("Patient n'existe pas\n");
            return;
        }
    }
    else
    {
        printf("Id saisie incorrect\n");
        free(strid);
        strid = NULL;
        return;
    }
    // Chercher l'@ memoire de patient :
    ptr = DLPatient;
    while (ptr)
    {
        if (ptr->id == id)
        {
            break;
        }
        ptr = ptr->suivant;
    }
    // Nom
    printf("saisir le nom : ");
    nom = saisirChaine();
    nom = trim(nom);
    if (!isName(nom))
    {
        free(nom);
        nom = NULL;
    }
    else
    {
        free(ptr->nom);
        ptr->nom = nom;
    }
    // Prenom:
    printf("saisir le prenom : ");
    prenom = saisirChaine();
    prenom = trim(prenom);
    if (!isName(prenom))
    {
        free(prenom);
        prenom = NULL;
    }
    else
    {
        free(ptr->prenom);
        ptr->prenom = prenom;
    }
    // Telephone:
    printf("saisir le telephone : ");
    telephone = saisirChaine();
    telephone = trim(telephone);
    if (!isTelephone(telephone))
    {
        free(telephone);
        telephone = NULL;
    }
    else
    {
        free(ptr->telephone);
        ptr->telephone = telephone;

    }
    // Email:
    printf("saisir l'email : ");
    email = saisirChaine();
    email = trim(email);
    if (!isEmail(email))
    {
        free(email);
        email = NULL;
    }
    else
    {
        free(ptr->email);
        ptr->email = email;
    }
    // CIN :
    printf("saisir le Num CIN : ");
    cin = trim(saisirChaine());
    if (!isCin(cin))
    {
        free(cin);
        cin = NULL;
    }
    else
    {
        free(ptr->cin);
        ptr->cin = cin;
    }
    return;
}
void afficherPatient(patient *ptr)
{
    printf("ID : %d\nNOM : %s\nPRENOM : %s\nTELEPHONE : %s\nEMAIL : %s\nCIN : %s\n", ptr->id, ptr->nom?ptr->nom:"", ptr->prenom?ptr->prenom:"", ptr->telephone?ptr->telephone:"", ptr->email?ptr->email:"", ptr->cin?ptr->cin:"");
          printf("-----------------------------------------------------\n");

}
void chercherPatient()
{
    char *strid = NULL, *nom = NULL, *prenom = NULL, *telephone = NULL, *email = NULL, *cin = NULL;
    unsigned int id;
    patient *ptr = NULL;

    // Lire le ID:
    printf("Donner l'ID : ");
    strid = saisirChaine();
    strid = trim(strid);
    if (isPositifInteger(strid))
    {
        id = chaineToInt(strid);
        free(strid);
        strid = NULL;
    }
    else
    {
        free(strid);
        strid = NULL;
        id = 0;
    }
    // Nom
    printf("saisir le nom : ");
    nom = saisirChaine();
    nom = trim(nom);
    if (!nom || strlen(nom) == 0)
    {
        free(nom);
        nom = NULL;
    }
    // Prenom:
    printf("saisir le prenom : ");
    prenom = saisirChaine();
    prenom = trim(prenom);
    if (!prenom || strlen(prenom) == 0)
    {
        free(prenom);
        prenom = NULL;
    }
    // Telephone:
    printf("saisir le telephone : ");
    telephone = saisirChaine();
    telephone = trim(telephone);
    if (!telephone || strlen(telephone) == 0)
    {
        free(telephone);
        telephone = NULL;
    }
    // Email:
    printf("saisir l'email : ");
    email = saisirChaine();
    email = trim(email);
    if (!email || strlen(email) == 0)
    {
        free(email);
        email = NULL;
    }
    // CIN :
    printf("saisir le Num CIN : ");
    cin = saisirChaine();
    cin = trim(cin);
    if (!cin || strlen(cin) == 0)
    {
        free(cin);
        cin = NULL;
    }
    // Chercher le ou les patients :
    ptr = DLPatient;
printf("-----------------------------------------------------\n");
    while (ptr)
    {
        if ((!id || ptr->id == id) && (!nom || trouverOccurence(ptr->nom, nom)) && (!prenom || trouverOccurence(ptr->prenom, prenom)) &&
            (!telephone || trouverOccurence(ptr->telephone, telephone)) && (!email || trouverOccurence(ptr->email, email)) && (!cin || trouverOccurence(ptr->cin, cin)))
        {
            afficherPatient(ptr);
        }
        ptr = ptr->suivant;
    }
    free(nom);
    free(prenom);
    free(telephone);
    free(email);
    free(cin);
    nom = (prenom = (telephone = (email = (cin = NULL))));
}
int isIdPatientExiste(unsigned int id)
{
    patient *ptr = NULL;

    ptr = DLPatient;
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
void menuPatient()
{
    int choix = 0;
    char *chaineChoix = NULL;

    while (1)
    {
        // Affichage de Menu:
        printf("\n--------------------------------------------------\n");
        printf("Choix 1 : Afficher tous les patients\n--------------------------------------------------\n");
        printf("Choix 2 : chercher un patient\n--------------------------------------------------\n");
        printf("Choix 3 : Ajouter un patient\n--------------------------------------------------\n");
        printf("Choix 4 : Modifier un patient via son ID\n--------------------------------------------------\n");
        printf("Choix 0 : changer le menu\n--------------------------------------------------\n\n");
        printf("-----------------------------------------\n");
        // Traitement des choix :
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
            afficherListePatients();
            break;
        }
        case 2:
        {
            chercherPatient();
            break;
        }
        case 3:
        {
            ajouterPatient();
            break;
        }
        case 4:
        {
            modifierPatient();
            break;
        }
        default:
        {
            printf("Choix introuvable\n");
        }
        }
    }
}
int sauvgarderPatients()
{
    FILE *file = NULL;
    patient *ptr = NULL;

    file = fopen(filePath, "w");
    if (file == NULL)
    {
        perror("erreur d'ouverture fichier\n");
        return 0;
    }
    fprintf(file, "");
    ptr = DLPatient;
    while (ptr)
    {
        if (!ptr->telephone)
        {
            strcpy(ptr->telephone, chaineNull);
        }
        if (!ptr->email)
        {
            strcpy(ptr->email, chaineNull);
        }
        if (!ptr->cin)
        {
            strcpy(ptr->cin, chaineNull);
        }

        fprintf(file, "%d;%s;%s;%s;%s;%s\n", ptr->id, ptr->nom, ptr->prenom, ptr->telephone, ptr->email, ptr->cin);


        // if(ptr->nom) free(ptr->nom);
        // if(ptr->prenom) free(ptr->prenom);
        // if(ptr->telephone)free(ptr->telephone);
        // if(ptr->email) free(ptr->email);
        // if(ptr->cin)free(ptr->cin);
        // if(ptr->precident)free(ptr->precident);
        ptr->precident = NULL;

        ptr->nom = (ptr->prenom = (ptr->telephone = (ptr->email = (ptr->cin = NULL))));
        ptr = ptr->suivant;

    }

    DLPatient = (FLPatient = NULL);
    printf("donnees patients sauvgardees avec succes\n");
    return 1;
}