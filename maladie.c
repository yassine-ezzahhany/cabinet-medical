#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utile.h"
#include "maladie.h"

#define BUFFER_SIZE 100
#define filePath "data/maladies.csv"
#define chaineNull "(null)"

maladie *DLMaladie = NULL;
maladie *FLMaladie = NULL;
static int DernierIdMaladie = 0;

int RemplirLDCMaladies()
{
    char *buffer = NULL, *adresseTab = NULL;
    maladie *nextMaladie;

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
        nextMaladie = calloc(1, sizeof(maladie));
        // Affecter les valeurs :
        // ID:
        nextMaladie->id = chaineToInt(strtok(buffer, ";"));
        // NOM:
        nextMaladie->nom = dupliquer(strtok(NULL, ";"));
        // DESCRIPTION:
        nextMaladie->description = dupliquer(strtok(NULL, ";"));
        if (isIdentiquesChaines(nextMaladie->description, chaineNull))
        {
            free(nextMaladie->description);
            nextMaladie->description = NULL;
        }
        // ajouter le Maladie:
        if (DLMaladie == NULL)
        {
            nextMaladie->precident = NULL;
            DLMaladie = nextMaladie;
            FLMaladie = nextMaladie;
        }
        else
        {
            nextMaladie->precident = FLMaladie;
            FLMaladie->suivant = nextMaladie;
            FLMaladie = nextMaladie;
        }
    }
    free(buffer);
    buffer = NULL;
    fclose(file);
    if (FLMaladie)
    {
        FLMaladie->suivant = NULL;
        DernierIdMaladie = FLMaladie->id;
    }
    return 1;
}
void afficherListeMaladies()
{
    printf("-----------------------------------------------------\n");
    maladie *ptr = DLMaladie;
    while (ptr)
    {
        afficherMaladie(ptr);
        ptr = ptr->suivant;
    }

}
void ajouterMaladie()
{
    char *nom = NULL, *description = NULL;
    maladie *nouveauMaladie = NULL;

    // Nom et Prenom:
    printf("saisir le nom : ");
    nom = trim(saisirChaine());
    if (!isName(nom))
    {
        printf("Informations saisies incorrect\n");
        free(nom);
        nom = NULL;
        return;
    }
    // description:
    printf("saisir la description : ");
    description = trim(saisirChaine());
    if (!isName(description))
    {
        free(description);
        description = NULL;
    }
    // Ajouter le nouveau Maladie au liste:
    nouveauMaladie = calloc(1, sizeof(maladie));
    if (!nouveauMaladie)
    {
        printf("Erreur d'allocation memoire\n");
        return;
    }
    nouveauMaladie->id = ++DernierIdMaladie;
    nouveauMaladie->nom = nom;
    nouveauMaladie->description = description;

    nouveauMaladie->precident = FLMaladie;
    nouveauMaladie->suivant = NULL;
    if (DLMaladie == NULL)
    {
        FLMaladie = (DLMaladie = nouveauMaladie);
    }
    else
    {
        FLMaladie->suivant = nouveauMaladie;
        FLMaladie = nouveauMaladie;
    }

    printf("Maladie ajoute avec succes\n");
}
void modifierMaladie()
{
    char *strid = NULL, *nom = NULL, *description = NULL;
    unsigned int id;
    maladie *ptr = NULL;

    // Lire le ID:
    printf("Donner l'ID de Maladie a modifier : ");
    strid = trim(saisirChaine());
    if (isPositifInteger(strid))
    {
        id = chaineToInt(strid);
        free(strid);
        strid = NULL;
        if (!isIdMaladieExiste(id))
        {
            printf("Maladie n'existe pas\n");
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
    // Chercher l'@ memoire de Maladie :
    ptr = DLMaladie;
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
    nom = trim(saisirChaine());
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
    // description:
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
        free(ptr->description);
        ptr->description = description;
    }
}
void afficherMaladie(maladie *ptr)
{
    printf("ID : %d\nNOM : %s\nDESCRIPTION : %s\n", ptr->id, ptr->nom, ptr->description);
    printf("-----------------------------------------------------\n");
}
void chercherMaladie()
{
    char *strid = NULL, *nom = NULL, *description = NULL;
    unsigned int id;
    maladie *ptr = NULL;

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
    // description:
    printf("saisir la description : ");
    description = saisirChaine();
    description = trim(description);
    if (!description || strlen(description) == 0)
    {
        free(description);
        description = NULL;
    }
    // Chercher le ou les Maladies :
    printf("-----------------------------\n");
    ptr = DLMaladie;
    while (ptr)
    {
        if ((!id || ptr->id == id) && (!nom || trouverOccurence(ptr->nom, nom)) &&
            (!description || trouverOccurence(ptr->description, description)))
        {
            afficherMaladie(ptr);
        }
        ptr = ptr->suivant;
    }
    free(nom);
    free(description);
    nom = (description = NULL);
}
int isIdMaladieExiste(unsigned int id)
{
    maladie *ptr = NULL;

    ptr = DLMaladie;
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
void menuMaladie()
{
    int choix = 0;
    char *chaineChoix = NULL;

    while (1)
    {
        // Affichage de Menu:
        printf("\n--------------------------------------------------\n");
        printf("Choix 1 : Afficher tous les Maladies\n--------------------------------------------------\n");
        printf("Choix 2 : chercher un Maladie\n--------------------------------------------------\n");
        printf("Choix 3 : Ajouter un Maladie\n--------------------------------------------------\n");
        printf("Choix 4 : Modifier un Maladie via son ID\n--------------------------------------------------\n");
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
            afficherListeMaladies();
            break;
        }
        case 2:
        {
            chercherMaladie();
            break;
        }
        case 3:
        {
            ajouterMaladie();
            break;
        }
        case 4:
        {
            modifierMaladie();
            break;
        }
        default:
        {
            printf("Choix introuvable\n");
        }
        }
    }
}
int sauvgarderMaladies()
{
    FILE *file = NULL;
    maladie *ptr = NULL;

    file = fopen(filePath, "w");
    if (file == NULL)
    {
        perror("erreur d'ouverture fichier\n");
        return 0;
    }
    ptr = DLMaladie;
    while (ptr)
    {
        if (!ptr->description)
        {
            ptr->description = chaineNull;
        }
        fprintf(file, "%d;%s;%s\n", ptr->id, ptr->nom, ptr->description);

        free(ptr->nom);
        free(ptr->description);
        free(ptr->precident);

        ptr->nom = (ptr->description = NULL);
        ptr->precident = NULL;
        ptr = ptr->suivant;
    }
    DLMaladie = (FLMaladie = NULL);
    return 1;
}