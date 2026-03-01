#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "utile.h"
#include "patient.h"
#include "medecin.h"
#include "maladie.h"
#include "patientMaladie.h"
#include "rendezVous.h"
#include "consultation.h"
#include "ordonnance.h"
#include "medicament.h"
#include "prescriptionMedicament.h"
#include "analyse.h"
#include "resultatAnalyse.h"
#include "Radio.h"
#include "resultatRadio.h"

int initialiserProjet();
int quiterProgramme();
void Menu();
int main()
{
    //Pour Compilation et exution de projet:
    //mingw32-make run
    //ou make run
    if (initialiserProjet())
    {
        Menu();
    }
    else
    {
        printf("erreur d'initialisation\n");
    }
}
int initialiserProjet()
{
    return (RemplirLDCPatients() && charge_donneeMedecin() && RemplirLDCMaladies() && RemplirLDCPatientMaladie() && RemplirLDCRendezVous() && charge_donneeConsultation() && RemplirLDCOrdonnance() && charge_donneeMedicament() && RemplirLDCPrescriptionMedicament() && charge_donneeAnalyse() && charge_donneeResultatAnalyse() && charge_donneeRadio() && charge_donneeResultatRadio());
}
int quiterProgramme()
{
    return (sauvgarderPatients()&& save_Medecin_info() && sauvgarderMaladies() && sauvgarderDonneesPatientMaladie() &&
            sauvgarderDonneesRDV() && save_Consultation_info() && sauvgarderDonneesOrdonnance() && save_medicament_info() && sauvgarderDonneesPrescriptionMedicament() && save_Analyse_info() && save_resultatAnalyseInfo() && save_Radio_info() && save_resultatRadioInfo());
}
void Menu()
{
    int choix = 0;
    char *chaineChoix = NULL;

    while (1)
    {
        // Affichage de Menu:
        printf("\n--------------------------------------------------\n");
        printf("Choix 1 : Menu Patient\n--------------------------------------------------\n");
        printf("Choix 2 : Menu Medecin\n--------------------------------------------------\n");
        printf("Choix 3 : Menu Maladie\n--------------------------------------------------\n");
        printf("Choix 4 : Menu Patient-Maladie\n--------------------------------------------------\n");
        printf("Choix 5 : Menu Rendez Vous\n--------------------------------------------------\n");
        printf("Choix 6 : Menu Consultation\n--------------------------------------------------\n");
        printf("Choix 7 : Menu Ordonnance\n--------------------------------------------------\n");
        printf("Choix 8 : Menu Medicament\n--------------------------------------------------\n");
        printf("Choix 9 : Menu Prescription-Medicament\n--------------------------------------------------\n");
        printf("Choix 10 : Menu Analyse\n--------------------------------------------------\n");
        printf("Choix 11 : Menu Resultat-Analyse\n--------------------------------------------------\n");
        printf("Choix 12 : Menu Radio\n--------------------------------------------------\n");
        printf("Choix 13 : Menu Resultat-Radio\n--------------------------------------------------\n");
        printf("Choix 0 : Quiter Programme\n--------------------------------------------------\n\n");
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
            if(!quiterProgramme())
            {
                printf("probleme de sauvgarde\n");
            }
            printf("Fin Programme\n");
            printf("-----------------------------------------\n");
            return;
        }
        case 1:
        {
            menuPatient();
            break;
        }
        case 2:
        {
            menuMedecin();
            break;
        }
        case 3:
        {
            menuMaladie();
            break;
        }
        case 4:
        {
            menuPatientMaladie();
            break;
        }
        case 5:
        {
            menuRendezVous();
            break;
        }
        case 6:
        {
            menu_consultation();
            break;
        }
        case 7:
        {
            menuOrdonnance();
            break;
        }

        case 8:
        {
            menuMedicament();
            break;
        }
        case 9:
        {
            menuPrescriptionMedicament();
            break;
        }
        case 10:
        {
            menu_analyse();
            break;
        }
        case 11:
        {
            menu_resultatAnalyse();
            break;
        }
        case 12:
        {
            menu_radio();
            break;
        }
        case 13:
        {
            menu_resultatRadio();
            break;
        }
        default:
        {
            printf("Choix introuvable\n");
        }
        }
    }
}
