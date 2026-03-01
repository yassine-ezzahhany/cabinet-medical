#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "utile.h"
#include "analyse.h"

#define filePath "data/analyses.csv"

static int Id = 0;
Analyse *begin_analyse = NULL;
Analyse *end_analyse = NULL;

#define chaineNull "(null)"

int charge_donneeAnalyse()
{

    FILE *file = fopen(filePath, "a+");
    fseek(file, 0, SEEK_SET);
    char *line;
    while ((line = readline(file)) != NULL)
    {
        printf("1-%s\n", line);

        Analyse *Analyse = malloc(sizeof(Analyse));
        if (Analyse == NULL)
        {
            printf("memoire allocation erreur");
            clean_listeAnalyse();
            return 0;
        }
        Analyse->IdAnalyse = atoi(strtok(line, ","));
        Analyse->TypeAnalyse = strdup(strtok(NULL, ","));
        if(isIdentiquesChaines(Analyse->TypeAnalyse,"(null)")) {
            free(Analyse->TypeAnalyse);
            Analyse->TypeAnalyse = chaineNull;
        }
        Analyse->last = NULL;
        Analyse->next = NULL;
        if (begin_analyse == NULL)
        {
            begin_analyse = Analyse;
            end_analyse = Analyse;
        }
        else
        {
            Analyse->last = end_analyse;
            end_analyse->next = Analyse;
            end_analyse = Analyse;
        }
        free(line);
    }
    if (end_analyse != NULL)
    {
        Id = end_analyse->IdAnalyse + 1;
    }
    else
    {
        Id = 1;
    }
    fclose(file);
    return 1;
}
void AjouterAnalyse()
{

    Analyse *Analyse = malloc(sizeof(Analyse));
    Analyse->IdAnalyse = Id++;
    printf("saisie type de l'analyse : ");
    Analyse->TypeAnalyse = trim(saisirChaine());
    if(strlen(Analyse->TypeAnalyse) == 0)
    {
        printf("Information obligatoire\n");
        return;
    }

    Analyse->last = NULL;
    Analyse->next = NULL;
    if (begin_analyse == NULL)
    {
        begin_analyse = Analyse;
        end_analyse = Analyse;
    }
    else
    {
        Analyse->last = end_analyse;
        end_analyse->next = Analyse;
        end_analyse = Analyse;
    }
    printf("Analyse ajoutee avec succees\n");
}
void afficherAnalyses()
{
    Analyse* ptr = begin_analyse;
    printf("-------------------------------------\n");
    while (ptr)
    {
        printf("ID : %d\n", ptr->IdAnalyse);
        printf("Designation : %s\n", ptr->TypeAnalyse);
        printf("-------------------------------------\n");
        ptr = ptr->next;
    }
}
void clean_listeAnalyse()
{
    Analyse *current = NULL;
    while (begin_analyse != NULL)
    {
        current = begin_analyse;
        begin_analyse = begin_analyse->next;

        if (current->TypeAnalyse != NULL)
        {

            free(current->TypeAnalyse);
            current->TypeAnalyse = NULL;
        }

        if (current != NULL)
        {
            free(current);
            current = NULL;
        }
    }
}
int save_Analyse_info()
{
    if (begin_analyse == NULL)
    {
        return 1;
    }
    FILE *file = fopen(filePath, "w");
    if (!file)
    {
        perror("Erreur lors de l'ouverture du fichier Analyse.csv");
        return 0;
    }
    Analyse *Node_pointer = begin_analyse;

    while (Node_pointer != NULL)
    {
        fprintf(file, "%d,%s\n", Node_pointer->IdAnalyse, Node_pointer->TypeAnalyse ? Node_pointer->TypeAnalyse :"(null)");
        Node_pointer = Node_pointer->next;
    }
    fclose(file);
    clean_listeAnalyse();
    return 1;
}
int isIdAnalyseExist(int Id)
{

    Analyse *Node_pointer = begin_analyse;
    while (Node_pointer != NULL)
    {
        if (Node_pointer->IdAnalyse == Id)
        {
            return 1;
        }
        Node_pointer = Node_pointer->next;
    }
    return 0;
}
void menu_analyse()
{
    int choix;

    while (1)
    {
        printf("--------------------------------------------------\n");
        printf("Analyse : \n");
        printf("--------------------------------------------------\n");
        printf("1 - ajouter analyse\n");
        printf("--------------------------------------------------\n");
        printf("2 - afficher tout les analyses\n");
        printf("--------------------------------------------------\n");
        printf("3 - retour a menu\n");
        printf("--------------------------------------------------\n");
        
        printf("votre choix : ");
        scanf("%d", &choix);
        getchar();
        switch (choix)
        {
        case 1:
        {
            AjouterAnalyse();
            break;
        }
        case 2 :
        {
            afficherAnalyses();
            break;
        }
        case 3:
        {
            return;
        }
        default:
            printf("Choix invalide\n");
            break;
        }
    }
}
