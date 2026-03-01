#include <stdio.h>
#include "stdlib.h"
#include <string.h>

#include "ordonnance.h"
#include "Radio.h"
#include "resultatRadio.h"
#include "utile.h"

#define filePath "data/resultatRadios.csv"

ResultatRadio *begin_rr = NULL;
ResultatRadio *end_rr = NULL;

#define chaineNull "(null)"

int charge_donneeResultatRadio()
{
    FILE *file = fopen(filePath, "a+");
    if (file == NULL)
    {
        perror("erreur d'ouverture fichier\n");
        return 0;
    }
    fseek(file, 0, SEEK_SET);
    char *line, *token;
    while ((line = readline(file)) != NULL)
    {

        ResultatRadio *newResultat = malloc(sizeof(struct ResultatRadio));
        newResultat->IdOrdonnance = atoi(strtok(line, ","));
        token = strdup(strtok(NULL, ","));

        if (isIdentiquesChaines(token,chaineNull)){
                free(token);
                token=NULL;
        }
        newResultat->Details = token;
        newResultat->IdRadio = atoi(strtok(NULL, ","));

        if (isIdentiquesChaines(token,chaineNull)){
                free(token);
                token=NULL;
        }
        newResultat->Resultat = token;
        newResultat->EstFait = atoi(strtok(NULL, ","));
        newResultat->last = NULL;
        newResultat->next = NULL;

        if (begin_rr == NULL)
        {
            begin_rr = newResultat;
            end_rr = newResultat;
        }
        else
        {
            newResultat->last = end_rr;
            end_rr->next = newResultat;
            end_rr = newResultat;
        }
        free(line);
    }
    fclose(file);
    return 1;
}
int save_resultatRadioInfo()
{
    FILE *file = fopen(filePath, "w");
    ResultatRadio *Node_pointer = begin_rr;
    while (Node_pointer != NULL)
    {
        fprintf(file, "%d,%s,%d,%s,%d\n",
                Node_pointer->IdOrdonnance,

                Node_pointer->Details?Node_pointer->Details:chaineNull,
                Node_pointer->IdRadio,
                Node_pointer->Resultat?Node_pointer->Resultat:chaineNull,
                Node_pointer->EstFait);
        Node_pointer = Node_pointer->next;
    }
    fclose(file);
    clear_resultatRadio();
    return 1;
}
void clear_resultatRadio()
{
    ResultatRadio *current;
    while (begin_rr != NULL)
    {
        current = begin_rr;
        begin_rr = begin_rr->next;
        free(current->Details);
        free(current->Resultat);
        free(current);
    }
}
void ajouterResultatRadio()
{
    ResultatRadio *newResultat = (ResultatRadio *)malloc(sizeof(struct ResultatRadio));
    int id;
    printf("Entrez l'id de l'ordonnance : ");
    scanf("%d", &id);
    getchar();
    if(!isIdOrdonnanceExiste(id)){
         printf("L'ordonnance n'existe pas.\n");
         return;
     }
    newResultat->IdOrdonnance = id;
    printf("Entrez l'id de l'Radio : ");
    scanf("%d", &id);
    getchar();
    if(!isIdRadioExist(id)){
        printf("Le Radio n'existe pas.\n");
        return;
    }
    newResultat->IdRadio = id;
    printf("est que l'Radio est fait(y/n) : ");
    char reponse;
    scanf(" %c", &reponse);
    getchar();
    if (reponse == 'y' || reponse == 'Y')
    {
        newResultat->EstFait = 1;
        printf("Entrez la description de resultat : ");
        newResultat->Details = trim(saisirChaine());


        printf("Entrez le resultat de Radio : ");
        newResultat->Resultat = trim(saisirChaine());

    }
    else
    {
        newResultat->EstFait = 0;
        newResultat->Resultat = NULL;
        newResultat->Details = NULL;
    }

    newResultat->last = NULL;
    newResultat->next = NULL;
    if (begin_rr == NULL)
    {
        begin_rr = newResultat;
        end_rr = newResultat;
    }
    else
    {
        newResultat->last = end_rr;
        end_rr->next = newResultat;
        end_rr = newResultat;
    }
}
void modifierResultatRadio()
{

    int idOrdonnance, idRadio;
    printf("Entrez l'id de l'ordonnance : ");
    scanf("%d", &idOrdonnance);
    getchar();
    printf("Entrez l'id de l'Radio : ");
    scanf("%d", &idRadio);
    getchar();
    ResultatRadio *node = begin_rr;
    while (node != NULL)
    {
        if (node->IdOrdonnance == idOrdonnance && node->IdRadio == idRadio)
        {
            node->EstFait = 1;
            printf("Entrez la description de Radio : ");
            node->Details = trim(saisirChaine());


            printf("Entrez le resultat de l'Radio : ");
            node->Resultat = trim(saisirChaine());
            return;

        }

        node = node->next;
    }
}
void afficherResultatRadioParOrdonnance(int idOrdonnance)
{
    ResultatRadio *node = begin_rr;
    while (node != NULL)
    {
        if (node->IdOrdonnance == idOrdonnance)
        {

            printf("--------------------------------------------\n");
            printf("IdRadio : %d\n", node->IdRadio);
            printf("EstFait : ");
            node->EstFait ? printf("oui\n") : printf("non\n");
            printf("Details : %s\n", node->Details);
            printf("Resultat : %s\n", node->Resultat);
        }
        node = node->next;
    }
}
void menu_resultatRadio()
{
    int choix;
    while (1)
    {

        printf("\nMenu Resultat Radio : \n");
        printf("---------------------------------------------------------------\n");
        printf("1. Ajouter un resultat d'Radio\n");
        printf("---------------------------------------------------------------\n");
        printf("2. Modifier un resultat d'Radio\n");
        printf("---------------------------------------------------------------\n");
        printf("3. Afficher les resultats par ordonnance\n");
        printf("---------------------------------------------------------------\n");
        printf("4. Quitter\n");
        printf("---------------------------------------------------------------\n");
        printf("votre choix : ");
        scanf("%d", &choix);
        getchar();
        switch (choix)
        {
        case 1:
            ajouterResultatRadio();
            break;
        case 2:
            modifierResultatRadio();
            break;
        case 3 :
        {    
            printf("Donnez l'id de ordonnance : ");
            char * chaine = trim(saisirChaine());
            if(isPositifInteger(chaine))
            {
                afficherResultatRadioParOrdonnance(chaineToInt(chaine));
            }
            else
            {
                printf("Information incorrect\n");
            }
        }
        case 4:
            return;
        default:
            printf("Choix invalide.\n");
            break;
        }
    }
}
