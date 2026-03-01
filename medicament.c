#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Medicament.h"
#include "utile.h"

#define filePath "data/medicaments.csv"

static int Id = 0;
medicament *begin_medicament = NULL;
medicament *end_medicament = NULL;

#define chaineNull "(null)"

int charge_donneeMedicament()
{
    FILE *file = fopen(filePath, "r");

    char *line;
    while ((line = readline(file)) != NULL)
    {

        medicament *med = malloc(sizeof(medicament));
        med->IdMedicament = atoi(strtok(line, ","));

        med->designation = strdup(strtok(NULL, ","));
        if( isIdentiquesChaines(med->designation,"(null)")) {
            free(med->designation);
            med->designation = NULL;
        }

        med->momentPrise = atoi(strtok(NULL, ","));

        med->nombrefoisjour = atoi(strtok(NULL, ","));
        if (begin_medicament == NULL)
        {
            begin_medicament = end_medicament = med;
        }
        else
        {
            end_medicament->next = med;
            end_medicament = med;
        }
        med->next = NULL;
    }
    if (end_medicament != NULL)
    {
        Id = end_medicament->IdMedicament + 1;
    }
    else
    {
        Id = 1;
    }
    fclose(file);
    return 1;
}
void ajouter_medicament()
{
    medicament *med = malloc(sizeof(medicament));
    med->IdMedicament = Id++;
    printf("Designation : ");
    med->designation = trim(saisirChaine());
    if(!strlen(med->designation))
    {
        printf("Information obligatoire\n");
        return;
    }

    printf("Moment de prise (0 avant ; 1 apres ) : ");
    scanf("%d", &med->momentPrise);
    getchar();
    if(med->momentPrise != 0 && med->momentPrise != 1)
    {
        printf("Information incorrecte\n");
        return;
    }
    printf("Nombre de fois par jour (1, 2 ou 3): ");
    scanf("%d", &med->nombrefoisjour);
    getchar();
    if(med->nombrefoisjour < 1 && med->nombrefoisjour > 3)
    {
        printf("Information incorrecte\n");
        return;
    }
    
    med->next = NULL;
    med->last = NULL;
    if (begin_medicament == NULL)
    {
        begin_medicament = end_medicament = med;
    }
    else
    {
        end_medicament->next = med;
        med->last = end_medicament;
        end_medicament = med;
    }
    printf("\nMedicament ajoutee avec succees\n");
}
void afficherMedicaments()
{
    medicament *ptr = begin_medicament;
    printf("-------------------------------------\n");
    while (ptr)
    {
        printf("ID : %d\n", ptr->IdMedicament);
        printf("Designation : %s\n", ptr->designation);
        printf("Moment prise : ");
        ptr->momentPrise ? printf("Apres\n") : printf("avant\n");
        printf("Nombre fois par jour : %d\n", ptr->nombrefoisjour);
        printf("-------------------------------------\n");
        ptr = ptr->next;
    }
    
}
int isIdMedicamentExiste(int id)
{
    medicament *current = begin_medicament;
    while (current != NULL && current->IdMedicament != id)
    {
        current = current->next;
    }
    if (current == NULL)
        return 0;
    return 1;
}
void menuMedicament()
{
    int choix;
    char* chaoineChoix = NULL;
    while (1)
    {
        printf("--------------------------------------------------\n");
        printf("medicament : \n");
        printf("--------------------------------------------------\n");
        printf("1 - ajouter medicament\n");
        printf("--------------------------------------------------\n");
        printf("2 - afficher tous les medicament\n");
        printf("--------------------------------------------------\n");
        printf("3 - changer menu\n");
        printf("----------------------------------------------\n");
        
        choix = 0;
        printf("votre choix : ");
        chaoineChoix = trim(saisirChaine());
        if(isPositifInteger(chaoineChoix))
        {
            choix = chaineToInt(chaoineChoix);
        }
        switch (choix)
        {
        case 1:
        {
            ajouter_medicament();
            break;
        }
        case 2:
        {    
            afficherMedicaments();
            break;
        }
        case 3 :
            return;
        default:
        {
            printf("Choix invalide\n");
            break;
        }
        }
    }
}
int save_medicament_info()
{
    if (begin_medicament == NULL)
    {
        return 1;
    }
    FILE *file = fopen(filePath, "w");
    medicament *Node_pointer = begin_medicament;

    while (Node_pointer != NULL)
    {

        fprintf(file, "%d,%s,%d,%d\n",
                Node_pointer->IdMedicament,
                Node_pointer->designation ? Node_pointer->designation : "(null)",
                Node_pointer->momentPrise,
                Node_pointer->nombrefoisjour);
        Node_pointer = Node_pointer->next;
    }
    fclose(file);
    clear_medicament_lc();
    return 1;
}
void clear_medicament_lc()
{
    medicament *current = NULL ;
    while (begin_medicament)
    { 
        current = begin_medicament;
        free(current->designation);
        begin_medicament = begin_medicament->next;
        free(current);
    }
    begin_medicament = NULL;
    end_medicament = NULL;
}