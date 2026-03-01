#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "consultation.h"
#include "utile.h"
#include "date.h"
#include "medecin.h"
#include "patient.h"
#include "rendezVous.h"

#define filePath "data/consultations.csv"

static int Id = 0;

Consultation *begin_consult = NULL;
Consultation *end_consult = NULL;

#define chaineNull "(null)"

int charge_donneeConsultation()
{

    FILE *file = fopen(filePath, "a+");
    fseek(file, 0, SEEK_SET);
    char *line;
    while ((line = readline(file)) != NULL)
    {

        Consultation *NewConsultation = malloc(sizeof(Consultation));

        char *token = strtok(line, ",");
        NewConsultation->Id = atoi(token);

        token = strtok(NULL, ",");
        NewConsultation->Motif = strdup(token);
        if(isIdentiquesChaines(NewConsultation->Motif,"null")) {
            free(NewConsultation->Motif);
            NewConsultation->Motif=NULL;
        }

        token = strtok(NULL, ",");
        NewConsultation->Description = strdup(token);
        if(isIdentiquesChaines(NewConsultation->Description,"null")) {
            free(NewConsultation->Description);
            NewConsultation->Description=NULL;
        }

        token = strtok(NULL, ",");
        NewConsultation->IdPatient = (token != NULL) ? atoi(token) : -1;

        token = strtok(NULL, ",");
        NewConsultation->IdMedecin = atoi(token);
        //Id consultation dans lequel le controle fait reference :
        token = strtok(NULL, ",");
        NewConsultation->IdConsultation = atoi(token);
        token = strtok(NULL, ",");

        NewConsultation->estControle = NewConsultation->IdConsultation ? 1 : 0;


        char * date = strdup(token);

            NewConsultation->Date = (chaineToDate(date));


        NewConsultation->next = NULL;
        NewConsultation->last = NULL;
        if (begin_consult == NULL)
        {
            begin_consult = NewConsultation;
            end_consult = NewConsultation;
        }
        else
        {
            NewConsultation->last = end_consult;
            end_consult->next = NewConsultation;
            end_consult = NewConsultation;
        }
        free(line);
    }

    if (end_consult != NULL)
    {
        Id = end_consult->Id + 1;
    }
    else
    {
        Id = 1;
    }
    fclose(file);
    return 1;
}
void AjouterConsultation()
{
    char *str, choix;
    int id_a_test;
    Consultation *NewConsultation = malloc(sizeof(Consultation));
    printf("ID du patient: ");
    scanf("%d", &id_a_test);
    getchar();
    if(isIdPatientExiste(id_a_test)==0)
    {
        printf("id patien n'est pas trouvee!!\n");
        free(NewConsultation);
        return;
     }
    NewConsultation->IdPatient = id_a_test;
    printf("ID du medecin: ");
    scanf("%d", &id_a_test);
    getchar();
    NewConsultation->IdMedecin = id_a_test;
    if(isIdMedecinExiste(id_a_test)==0)
    {
        printf("id medecin n'est pas trouvee!!\n");
        free(NewConsultation);
        return;
    }
    printf("Quelle est la methode avec laquelle vous voulez entrer la date ?\n");
    printf("1 - Maniere automatique (date d'aujourd'hui)\n");
    printf("2 - Maniere manuelle\n");
    printf("votre choixe : ");
    scanf("%c", &choix);
    getchar();

    switch (choix)
    {
    case '1':
    {
        NewConsultation->Date = getDateAujourdhui();
        break;
    }
    case '2':
    {
        printf("Inserez la date (le separateur est /) : ");
        if (isChaineDate((str = saisirChaine())) == 0)
        {
            printf("la date est invalide\n");
            free(str);
            free(NewConsultation);
            return;
        }
        NewConsultation->Date = chaineToDate(str);
        break;
    }
    default:
    {
        NewConsultation->Date = getDateAujourdhui();
        break;
    }
    }
    // while (getchar() != '\n');
    printf("Motif de la consultation: ");
    NewConsultation->Motif = trim(saisirChaine());

    printf("Description de la consultation: ");
    NewConsultation->Description = trim(saisirChaine());

    printf("est un controle ?(y/n) : ");
    scanf("%c", &choix);
    getchar();
    if (choix == 'y' || choix == 'Y')
    {
        NewConsultation->estControle = 1;
        printf("de quelle consultation :");
        scanf("%d", &NewConsultation->IdConsultation);
        getchar();
        if(!isIdConsultationExiste(NewConsultation->IdConsultation))
        {
            printf("Id consultation pour ce controle n'existe pas\n");
            free(NewConsultation);
            return;
        }
    }
    else
    {
        NewConsultation->estControle = 0;
        NewConsultation->IdConsultation = 0;
    }

    NewConsultation->Id = Id++;
    NewConsultation->next = NULL;
    NewConsultation->last = NULL;

    if (end_consult == NULL)
    {
        begin_consult = NewConsultation;
        end_consult = NewConsultation;
    }
    else
    {
        NewConsultation->last = end_consult;
        end_consult->next = NewConsultation;
        end_consult = NewConsultation;
    }
    printf("Consultation ajoutee avec succes\n");
}
void AfficherListeConsultation()
{
    Consultation *Node_pointer = begin_consult;
    while (Node_pointer != NULL)
    {
        if (Node_pointer->estControle)
        {
            printf("---------------------------------------------------------------------------------------------------\n");
            printf("ID controle : %d\n", Node_pointer->Id);
            printf("Date Controle : %d/%d/%d\n", Node_pointer->Date.jour, Node_pointer->Date.mois, Node_pointer->Date.annee);
            printf("Motif : %s\n", Node_pointer->Motif?Node_pointer->Motif:"");
            printf("Description : %s\n", Node_pointer->Description?Node_pointer->Description:"");
            printf("ID Patient : %d\n", Node_pointer->IdPatient);
            printf("ID Medecin : %d\n", Node_pointer->IdMedecin);
            printf("ID Consultation : %d \n", Node_pointer->IdConsultation);
            printf("---------------------------------------------------------------------------------------------------\n");
        }
        else
        {
            printf("---------------------------------------------------------------------------------------------------\n");
            printf("ID Consultation : %d\n", Node_pointer->Id);
            printf("Date Consultation : %d/%d/%d\n", Node_pointer->Date.jour, Node_pointer->Date.mois, Node_pointer->Date.annee);
            printf("Motif : %s\n", Node_pointer->Motif?Node_pointer->Motif:"");
            printf("Description : %s\n", Node_pointer->Description?Node_pointer->Description:"");
            printf("ID Patient : %d\n", Node_pointer->IdPatient);
            printf("ID Medecin : %d\n", Node_pointer->IdMedecin);
              printf("---------------------------------------------------------------------------------------------------\n");
        }

        Node_pointer = Node_pointer->next;
    }
}
void afficherConsultationParDate()
{
    char *str, choix;
    date date_consult;

    printf("Quelle est la méthode avec laquelle vous voulez entrer la date ?\n");
    printf("1 - Maniere automatique (date d'aujourd'hui)\n");
    printf("2 - Maniere manuelle\n");
    scanf("%c", &choix);
    getchar();
    switch (choix)
    {
    case '1':
    {
        date_consult = getDateAujourdhui();
        break;
    }
    case '2':
    {
        printf("Inserez la date (le separateur est /) : ");
        while (isChaineDate((str = saisirChaine())) == 0)
        {
            printf("Inserez la date (le separateur est /) : ");
        }
        date_consult = chaineToDate(str);
        break;
    }
    default:
    {
        date_consult = getDateAujourdhui();
        break;
    }
    }
    Consultation *Node_pointer = begin_consult;
    while (Node_pointer != NULL)
    {
        if (comparerDates(date_consult, Node_pointer->Date) == 0)
        {
            if (Node_pointer->estControle)
            {
                printf("---------------------------------------------------------------------------------------------------\n");
                printf("ID Controle : %d\n", Node_pointer->Id);
                printf("Date Controle : %d/%d/%d\n", Node_pointer->Date.jour, Node_pointer->Date.mois, Node_pointer->Date.annee);
                printf("Motif : %s\n", Node_pointer->Motif?Node_pointer->Motif:"");
                printf("Description : %s\n",Node_pointer->Description?Node_pointer->Description:"");
                printf("ID Patient : %d\n", Node_pointer->IdPatient);
                printf("ID Medecin : %d\n", Node_pointer->IdMedecin);
                printf("ID Consultation : %d \n", Node_pointer->IdConsultation);
            }
            else
            {
                printf("---------------------------------------------------------------------------------------------------\n");
                printf("ID Consultation : %d\n", Node_pointer->Id);
                printf("Date Consultation : %d/%d/%d\n", Node_pointer->Date.jour, Node_pointer->Date.mois, Node_pointer->Date.annee);
                printf("Motif : %s\n", Node_pointer->Motif?Node_pointer->Motif:"");
                printf("Description : %s\n",Node_pointer->Description?Node_pointer->Description:"");
                printf("ID Patient : %d\n", Node_pointer->IdPatient);
                printf("ID Medecin : %d\n", Node_pointer->IdMedecin);
            }
        }
        Node_pointer = Node_pointer->next;
    }
}
void afficherConsultationParPatient()
{
    int idPatient;
    printf("Entrez l'ID du patient : ");
    scanf("%d", &idPatient);
    getchar();
    Consultation *Node_pointer = begin_consult;
    while (Node_pointer != NULL)
    {
        if (Node_pointer->IdPatient == idPatient)
        {
            if (Node_pointer->estControle)
            {
                printf("---------------------------------------------------------------------------------------------------\n");
                printf("ID Controle : %d\n", Node_pointer->Id);
                printf("Date Controle : %d/%d/%d\n", Node_pointer->Date.jour, Node_pointer->Date.mois, Node_pointer->Date.annee);
                printf("Motif : %s\n", Node_pointer->Motif?Node_pointer->Motif:"");
                printf("Description : %s\n", Node_pointer->Description?Node_pointer->Description:"");
                printf("ID Patient : %d\n", Node_pointer->IdPatient);
                printf("ID Medecin : %d\n", Node_pointer->IdMedecin);
                printf("ID Consultation : %d \n", Node_pointer->IdConsultation);
            }
            else
            {
                printf("---------------------------------------------------------------------------------------------------\n");
                printf("ID Consultation : %d\n", Node_pointer->Id);
                printf("Date Consultation : %d/%d/%d\n", Node_pointer->Date.jour, Node_pointer->Date.mois, Node_pointer->Date.annee);
                printf("Motif : %s\n", Node_pointer->Motif?Node_pointer->Motif:"");
                printf("Description : %s\n",Node_pointer->Description?Node_pointer->Description:"");
                printf("ID Patient : %d\n", Node_pointer->IdPatient);
                printf("ID Medecin : %d\n", Node_pointer->IdMedecin);
            }
        }
        Node_pointer = Node_pointer->next;
    }
}
void afficherConsultationParMedecin()
{
    int idMedecin;
    printf("Entrez l'ID du medecin : ");
    scanf("%d", &idMedecin);
    getchar();
    Consultation *Node_pointer = begin_consult;
    while (Node_pointer != NULL)
    {
        if (Node_pointer->IdMedecin == idMedecin)
        {
            if (Node_pointer->estControle)
            {
                printf("---------------------------------------------------------------------------------------------------\n");
                printf("ID Controle : %d\n", Node_pointer->Id);
                printf("Date Controle : %d/%d/%d\n", Node_pointer->Date.jour, Node_pointer->Date.mois, Node_pointer->Date.annee);
                printf("Motif : %s\n", Node_pointer->Motif?Node_pointer->Motif:"");
                printf("Description : %s\n", Node_pointer->Description?Node_pointer->Description:"");
                printf("ID Patient : %d\n", Node_pointer->IdPatient);
                printf("ID Medecin : %d\n", Node_pointer->IdMedecin);
                printf("ID Consultation : %d \n", Node_pointer->IdConsultation);
            }
            else
            {
                printf("---------------------------------------------------------------------------------------------------\n");
                printf("ID Consultation : %d\n", Node_pointer->Id);
                printf("Date Consultation : %d/%d/%d\n", Node_pointer->Date.jour, Node_pointer->Date.mois, Node_pointer->Date.annee);
                printf("Motif : %s\n", Node_pointer->Motif?Node_pointer->Motif:"");
                printf("Description : %s\n", Node_pointer->Description?Node_pointer->Description:"");
                printf("ID Patient : %d\n", Node_pointer->IdPatient);
                printf("ID Medecin : %d\n", Node_pointer->IdMedecin);
            }
        }
        Node_pointer = Node_pointer->next;
    }
}
void modifierConsultation()
{
    int Id;
    char *str;
    int choix;
    printf("Entrez l'ID de la consultation a modifier : ");
    scanf("%d", &Id);
    getchar();
    Consultation *Node_pointer = begin_consult;
    while (Node_pointer != NULL)
    {
        if (Node_pointer->Id == Id)
        {
            printf("Quelle est la methode avec laquelle vous voulez entrer la date ?\n");
            printf("1 - Maniere automatique (date d'aujourd'hui)\n");
            printf("2 - Maniere manuelle\n");
            printf("3 - ne pas la changer\n");
            printf("votre choix : ");
            scanf("%d", &choix);
            getchar();
            switch (choix)
            {
            case 1:
            {
                Node_pointer->Date = getDateAujourdhui();
                break;
            }
            case 2:
            {
                printf("Inserez la date (le separateur est /) : ");
                if (isChaineDate((str = saisirChaine())) == 0)
                {
                    printf("la date est invalide");
                    break;
                }
                Node_pointer->Date = chaineToDate(str);
                break;
            }
            case 3:
            {
                break;
            }
            default:
            {
                break;
            }
            }

            printf("Motif de la consultation: ");
            str = trim(saisirChaine());
            if (str && strlen(str))
            {
                free(Node_pointer->Motif);
                Node_pointer->Motif = str;
            }
            else
            {
                free(str);
            }

            printf("Description de la consultation: ");

            str = trim(saisirChaine());
            if (str && strlen(str))
            {
                free(Node_pointer->Description);
                Node_pointer->Description = str;
            }
            else
            {
                free(str);
            }
            printf("Consultation modifiee avec succes!\n");
        }
        Node_pointer = Node_pointer->next;
    }
}
int save_Consultation_info()
{
    Consultation *Node_pointer = begin_consult;
    FILE *file = fopen(filePath, "w");
    while (Node_pointer != NULL)
    {
        fprintf(file, "%d,%s,%s,%d,%d,%d,%d/%d/%d\n", Node_pointer->Id, Node_pointer->Motif ? Node_pointer->Motif : "(null)",
                Node_pointer->Description ? Node_pointer->Description : "(null)", Node_pointer->IdPatient, Node_pointer->IdMedecin, Node_pointer->IdConsultation,Node_pointer->Date.jour,
                Node_pointer->Date.mois, Node_pointer->Date.annee);

        Node_pointer = Node_pointer->next;
    }
    fclose(file);
    clean_listeConsultation();
    return 1;
}
void clean_listeConsultation()
{

    Consultation *current;

    while (begin_consult != NULL)
    {
        current = begin_consult;
        begin_consult = begin_consult->next;
        free(current->Motif);
        free(current->Description);
        free(current);
    }

    begin_consult = end_consult = NULL;
}
int isIdConsultationExiste(int id)
{
    Consultation *current = begin_consult;
    while (current != NULL)
    {
        if (current->Id == id)
            return 1;
        current = current->next;
    }
    return 0;
}
void menu_consultation()
{
    int choix;
    while (1)
    {
        printf("consultation : \n");
        printf("--------------------------------------------------------\n");
        printf("1. Ajouter une consultation\n");
        printf("--------------------------------------------------------\n");
        printf("2. Afficher toutes les consultations\n");
        printf("--------------------------------------------------------\n");
        printf("3. Afficher les consultations par patient\n");
        printf("--------------------------------------------------------\n");
        printf("4. Afficher les consultations par medecin\n");
        printf("--------------------------------------------------------\n");
        printf("5. Afficher les consultations par Date\n");
        printf("--------------------------------------------------------\n");
        printf("6. Modifier une consultation\n");
        printf("--------------------------------------------------------\n");
        printf("7. Quitter\n");
        printf("--------------------------------------------------------\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        getchar();
        switch (choix)
        {
        case 1:
            AjouterConsultation();

            break;
        case 2:
            AfficherListeConsultation();
            //getchar();

            break;
        case 3:
            afficherConsultationParPatient();
            //getchar();
            break;
        case 4:
            afficherConsultationParMedecin();
            //getchar();
            break;
        case 5:
            afficherConsultationParDate();

            break;
        case 6:
            modifierConsultation();
            //getchar();
            break;
        case 7:
            return;
        default:
            printf("Choix invalide!\n");
            break;
        }
    }
}