#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "resultatAnalyse.h"
#include "analyse.h"
#include "ordonnance.h"

#define filePath "data/resultatAnalyses.csv"

ResultatAnalyse *begin_ra = NULL;
ResultatAnalyse *end_ra = NULL;

#define chaineNull "(null)"

int charge_donneeResultatAnalyse()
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

        ResultatAnalyse *newResultat = malloc(sizeof(struct ResultatAnalyse));
        newResultat->IdOrdonnance = atoi(strtok(line, ","));

        token = strdup(strtok(NULL, ","));
        if (isIdentiquesChaines(token,"(null)")){
             free(token);
            token = NULL;
        }
        newResultat->Details = token;

        newResultat->IdAnalyse = atoi(strtok(NULL, ","));
        token = strdup(strtok(NULL, ","));
        if (isIdentiquesChaines(token,"(null)")) {
            free(token);
            token = NULL;
        }

        newResultat->Resultat = token;

        newResultat->EstFait = atoi(strtok(NULL, ","));
        newResultat->last = NULL;
        newResultat->next = NULL;

        if (begin_ra == NULL)
        {
            begin_ra = newResultat;
            end_ra = newResultat;
        }
        else
        {
            newResultat->last = end_ra;
            end_ra->next = newResultat;
            end_ra = newResultat;
        }
        free(line);
    }
    fclose(file);
    return 1;
}
int save_resultatAnalyseInfo()
{
    FILE *file = fopen(filePath, "w");
    ResultatAnalyse *Node_pointer = begin_ra;
    while (Node_pointer != NULL)
    {
        fprintf(file, "%d,%s,%d,%s,%d\n",
                Node_pointer->IdOrdonnance,

                Node_pointer->Details?Node_pointer->Details:"(null)",
                Node_pointer->IdAnalyse,
                Node_pointer->Resultat?Node_pointer->Resultat:"(null)",
                Node_pointer->EstFait);
        Node_pointer = Node_pointer->next;
    }
    fclose(file);
    clean_listeAnalyse();
    return 1;
}
void clear_resultatAnalyse()
{
    ResultatAnalyse *current;
    while (begin_ra != NULL)
    {
        current = begin_ra;
        begin_ra = begin_ra->next;
        free(current->Details);
        free(current->Resultat);
        free(current);
    }
}
void ajouterResultatAnalyse()
{
    ResultatAnalyse *newResultat = (ResultatAnalyse *)malloc(sizeof(struct ResultatAnalyse));
    int id;
    printf("Entrez l'id de l'ordonnance : ");
    scanf("%d", &id);
    getchar();
    if (!isIdOrdonnanceExiste(id))
    {
        printf("L'ordonnance n'existe pas.\n");
        return;
    }

    newResultat->IdOrdonnance = id;
    printf("Entrez l'id de l'Analyse : ");
    scanf("%d", &id);
    getchar();
    if (!isIdAnalyseExist(id))
    {
        printf("L'Analyse n'existe pas.\n");
        return;
    }

    newResultat->IdAnalyse = id;
    printf("est que l'Analyse est fait(y/n) : ");
    char reponse;
    scanf(" %c", &reponse);
    getchar();
    if (reponse == 'y' || reponse == 'Y')
    {
        newResultat->EstFait = 1;
        printf("Entrez les details de resultat : ");
        newResultat->Details = saisirChaine();
        if( !newResultat->Details || strlen(newResultat->Details)==0){
                free(newResultat->Details);
                newResultat->Details=NULL;
        }
        printf("Entrez le resultat de l'Analyse : ");
        newResultat->Resultat = saisirChaine();
        if(!newResultat->Resultat || strlen(newResultat->Resultat)==0){
                free(newResultat->Resultat);
                newResultat->Resultat=NULL;
        }
    }
    else
    {
        newResultat->EstFait = 0;
        newResultat->Resultat =NULL;
        newResultat->Details = NULL;
    }

    newResultat->last = NULL;
    newResultat->next = NULL;
    if (begin_ra == NULL)
    {
        begin_ra = newResultat;
        end_ra = newResultat;
    }
    else
    {
        newResultat->last = end_ra;
        end_ra->next = newResultat;
        end_ra = newResultat;
    }
}
void modifierResultatAnalyse()
{

    int idOrdonnance, idAnalyse;
    char * token;
    printf("Entrez l'id de l'ordonnance : ");
    scanf("%d", &idOrdonnance);
    getchar();
    printf("Entrez l'id de l'Analyse : ");
    scanf("%d", &idAnalyse);
    getchar();
    ResultatAnalyse *node = begin_ra;
    while (node != NULL)
    {
        if (node->IdOrdonnance == idOrdonnance && node->IdAnalyse == idAnalyse)
        {
            node->EstFait = 1;
            printf("Entrez la description de l'Analyse : ");

            token = trim(saisirChaine());

          if(!token || !strlen(token)){
                free(node->Details);
                node->Details=token;
           }

            printf("Entrez le resultat de l'Analyse : ");
            token = trim(saisirChaine());

          if(!token || !strlen(token)){
                free(node->Resultat);
                node->Resultat=token;
           }
            return;
        }
        node = node->next;
    }
}
void afficherResultatAnalyseParOrdonnance(int idOrdonnance)
{
    ResultatAnalyse *node = begin_ra;
    while (node != NULL)
    {
        if (node->IdOrdonnance == idOrdonnance)
        {

            printf("--------------------------------------------\n");
            printf("IdAnalyse : %d\n", node->IdAnalyse);
            printf("EstFait : ");
            node->EstFait ? printf("oui\n") : printf("non\n");
            printf("Details : %s\n", node->Details);
            printf("Resultat : %s\n", node->Resultat);
        }
        node = node->next;
    }
}
void menu_resultatAnalyse()
{
    int choix;
    while (1)
    {

        printf("\nMenu Resultat Analyse : \n");
        printf("---------------------------------------------------------------\n");
        printf("1. Ajouter un resultat d'Analyse\n");
        printf("---------------------------------------------------------------\n");
        printf("2. Modifier un resultat d'Analyse\n");
        printf("---------------------------------------------------------------\n");
        printf("3. afficher les resultats par ordonnance\n");
        printf("---------------------------------------------------------------\n");
        printf("4. Quitter\n");
        printf("---------------------------------------------------------------\n");
        printf("votre choix : ");
        scanf("%d", &choix);
        getchar();
        switch (choix)
        {
        case 1:
            ajouterResultatAnalyse();
            break;
        case 2:
            modifierResultatAnalyse();
            break;
        case 3:
        {
            printf("Donnez l'id de ordonnance : ");
            char * chaine = trim(saisirChaine());
            if(isPositifInteger(chaine))
            {
                afficherResultatAnalyseParOrdonnance(chaineToInt(chaine));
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
