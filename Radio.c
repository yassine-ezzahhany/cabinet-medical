#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utile.h"
#include "radio.h"

#define filePath "data/radios.csv"

Radio *begin = NULL;
Radio *end = NULL;
static int Id = 0;

#define chaineNull "(null)"



int charge_donneeRadio()
{

    FILE *file = fopen(filePath, "a+");
    fseek(file, 0, SEEK_SET);
    char *line;
    while ((line = readline(file)) != NULL)
    {

        Radio *Radio = (struct Radio *)malloc(1 * sizeof(struct Radio));
        Radio->IdRadio = atoi(strtok(line, ","));
        Radio->TypeRadio = strdup(strtok(NULL, ","));
        if (isIdentiquesChaines(Radio->TypeRadio, "(null)"))
        {
            free(Radio->TypeRadio);
            Radio->TypeRadio = NULL;
        }


        Radio->last = NULL;
        Radio->next = NULL;
        if (begin == NULL)
        {
            begin = Radio;
            end = Radio;
        }
        else
        {
            Radio->last = end;
            end->next = Radio;
            end = Radio;
        }
        free(line);
    }
    if (end != NULL)
    {
        Id = end->IdRadio + 1;
    }
    else
    {
        Id = 1;
    }
    fclose(file);
    return 1;
}
void AjouterRadio()
{

    Radio *radio = malloc(sizeof(Radio));
    radio->IdRadio = Id++;
    printf("saisie type de Radio : ");
    radio->TypeRadio = trim(saisirChaine());
    if(strlen(radio->TypeRadio) == 0)
    {
        printf("Information obligatoire\n");
        return;
    }

    radio->last = NULL;
    radio->next = NULL;
    if (begin == NULL)
    {
        begin = radio;
        end = radio;
    }
    else
    {
        radio->last = end;
        end->next = radio;
        end = radio;
    }
    printf("Radio ajoutee avec succees\n");
}
void afficherRadios()
{
    Radio* ptr = begin;
    printf("-------------------------------------\n");
    while (ptr)
    {
        printf("ID : %d\n", ptr->IdRadio);
        printf("Designation : %s\n", ptr->TypeRadio);
        printf("-------------------------------------\n");
        ptr = ptr->next;
    }
}
void clean_listeRadio()
{
    Radio *current = begin;
    Radio *next;

    while (current != NULL)
    {
        next = current->next;

        // Simply free the string and structure
        free(current->TypeRadio);
        free(current);

        current = next;
    }

    begin = NULL;
    end = NULL;
}
int save_Radio_info()
{

    FILE *file = fopen(filePath, "w");
    Radio *Node_pointer = begin;
    while (Node_pointer != NULL)
    {
        if(!Node_pointer->TypeRadio) {
            Node_pointer->TypeRadio = chaineNull;
        }
        fprintf(file, "%d,%s\n", Node_pointer->IdRadio, Node_pointer->TypeRadio);
        Node_pointer = Node_pointer->next;
    }
    fclose(file);
    clean_listeRadio();
    return 1;
}
int isIdRadioExist(int Id)
{
    Radio *Node_pointer = begin;
    while (Node_pointer != NULL)
    {
        if (Node_pointer->IdRadio == Id)
        {
            return 1;
        }
        Node_pointer = Node_pointer->next;
    }
    return 0;
}
void menu_radio()
{
    int choix;

    while (1)
    {
        printf("--------------------------------------------------\n");
        printf("Radio : \n");
        printf("--------------------------------------------------\n");
        printf("1 - ajouter Radio\n");
        printf("--------------------------------------------------\n");
        printf("2 - afficher tous les Radio\n");
        printf("--------------------------------------------------\n");
        printf("3 - retour a menu\n");
        printf("--------------------------------------------------\n");
        
        printf("votre choix : ");
        scanf(" %d", &choix);
        getchar();
        switch (choix)
        {
        case 1:
        {
            AjouterRadio();
            break;
        }
        case 2 :
        {
            afficherRadios();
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
