#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "medecin.h"
#include "utile.h"

#define filePath "data/medecins.csv"
#define chaineNull "(null)"

static int IdMedecin = 0;
medecin *begin_medecin = NULL;
medecin *end_medecin = NULL;

int charge_donneeMedecin()
{

   FILE *file = fopen(filePath, "a+");
   fseek(file, 0, SEEK_SET);
   if (file == NULL)
   {
      perror("erreur d'ouverture fichier\n");
      return 0;
   }

   char *line;
   while ((line = readline(file)) != NULL)
   {

      medecin *NewMedecin = malloc(sizeof(struct medecin));
      NewMedecin->IdMedecin = atoi(strtok(line, ","));
      NewMedecin->Nom = strdup(strtok(NULL, ","));
      if (isIdentiquesChaines((NewMedecin->Nom), "(null)"))
      {

         free(NewMedecin->Nom);
         NewMedecin->Nom = NULL;
      }

      NewMedecin->Prenom = strdup(strtok(NULL, ","));
      if (isIdentiquesChaines((NewMedecin->Prenom), "(null)"))
      {

         free(NewMedecin->Prenom);
         NewMedecin->Prenom = NULL;
      }

      NewMedecin->Telephone = strdup(strtok(NULL, ","));
      if (isIdentiquesChaines((NewMedecin->Telephone), "(null)"))
      {

         free(NewMedecin->Telephone);
         NewMedecin->Telephone = NULL;
      }
      NewMedecin->Email = strdup(strtok(NULL, ","));
      if (isIdentiquesChaines((NewMedecin->Email), "(null)"))
      {

         free(NewMedecin->Email);
         NewMedecin->Email = NULL;
      }
      NewMedecin->Adresse = strdup(strtok(NULL, ","));
      if (isIdentiquesChaines((NewMedecin->Adresse), "(null)"))
      {

         free(NewMedecin->Adresse);
         NewMedecin->Adresse = NULL;
      }
      NewMedecin->Cin = strdup(strtok(NULL, ","));
      NewMedecin->NombrePatientPeriode = atoi(strtok(NULL, ","));
      NewMedecin->PrixConsultation = atoi(strtok(NULL, ","));
      NewMedecin->next = NULL;
      NewMedecin->last = NULL;
      if (begin_medecin == NULL)
      {
         begin_medecin = NewMedecin;
         end_medecin = NewMedecin;
      }
      else
      {
         NewMedecin->last = end_medecin;
         end_medecin->next = NewMedecin;
         end_medecin = NewMedecin;
      }
      free(line);
   }

   if (end_medecin != NULL)
   {
      IdMedecin = end_medecin->IdMedecin + 1;
   }
   else
   {
      IdMedecin = 1;
   }
   fclose(file);
   return 1;
}
void AjouterMedecin()
{

   int npp = 0;
   float pc = 0;
   char *nom = NULL, *prenom = NULL, *email = NULL, *telephone = NULL, *adresse = NULL, *cin = NULL, *str = NULL;

   printf("saisir le nom : ");
   nom = trim(saisirChaine());
   printf("saisir le prenom : ");
   prenom = trim(saisirChaine());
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
   telephone = trim(saisirChaine());
   if (!isTelephone(telephone))
   {
      free(telephone);
      telephone = NULL;
   }

   // Email:
   printf("saisir l'email : ");
   email = trim(saisirChaine());
   if (!isEmail(email))
   {
      free(email);
      email = NULL;
   }

   // CIN :
   printf("saisir le Num CIN : ");
   cin = trim(saisirChaine());

   if (cin == NULL || strlen(cin) < 6)
   {
      free(cin);
      cin = NULL;
   }
   // Adresse :

   printf("saisir l'adresse : ");
   adresse = trim(saisirChaine());

   // Nombre de patient
   printf("Nombre de patient par periode : ");
   if (isPositifInteger((str = saisirChaine())) != 0)
   {
      npp = chaineToInt(str);
      free(str);
   }
   else
   {
      printf("Information incorrecte\n");
      free(str);
      return;
   }


   // Prix de consultation
   printf("Prix de consultation : ");
   if (isPositifFloat((str = saisirChaine())) != 0)
   {
      pc = chaineToReel(str);
      free(str);
   }

   medecin *NewMedecin = malloc(sizeof(struct medecin));
   NewMedecin->IdMedecin = IdMedecin++;
   NewMedecin->Nom = nom;
   NewMedecin->Prenom = prenom;
   NewMedecin->Email = email;
   NewMedecin->Telephone = telephone;
   NewMedecin->Adresse = adresse;
   NewMedecin->Cin = cin;
   NewMedecin->NombrePatientPeriode = npp;
   NewMedecin->PrixConsultation = pc;
   NewMedecin->last = NULL;
   NewMedecin->next = NULL;

   if (begin_medecin == NULL)
   {
      begin_medecin = NewMedecin;
      end_medecin = NewMedecin;
   }
   else
   {
      NewMedecin->last = end_medecin;
      end_medecin->next = NewMedecin;
      end_medecin = NewMedecin;
   }
   printf("medecin ajoute avec succes\n");
}
int save_Medecin_info()
{
   FILE *file = fopen(filePath, "w+");
   if (file == NULL)
   {
      perror("erreur d'ouverture fichier\n");
      return 0;
   }
   if (begin_medecin == NULL)
   {
      fclose(file);
      return 1;
   }
   medecin *Node_pointer = begin_medecin;
   while (Node_pointer != NULL)
   {
      fprintf(file, "%d,%s,%s,%s,%s,%s,%s,%d,%.2f\n",
              Node_pointer->IdMedecin,
              Node_pointer->Nom ? Node_pointer->Nom : "(null)",
              Node_pointer->Prenom ? Node_pointer->Prenom : "(null)",
              Node_pointer->Telephone ? Node_pointer->Telephone : "(null)",
              Node_pointer->Email ? Node_pointer->Email : "(null)",
              Node_pointer->Adresse ? Node_pointer->Adresse : "(null)",
              Node_pointer->Cin,
              Node_pointer->NombrePatientPeriode,
              Node_pointer->PrixConsultation);
      Node_pointer = Node_pointer->next;
   }
   fclose(file);
   clean_listeMedecin();
   return 1;
}
void afficherMedecins()
{

   medecin *Node_pointer = begin_medecin;
   while (Node_pointer != NULL)
   {
      printf("----------------------------------------------------\n");
      printf("ID : %d\nNom : %s\nPrenom : %s\nEMAIL : %s\nTELEPHONE : %s\nADRESSE : %s\nCIN : %s\nNOMBRE PATIENT : %d\nPRIX CONSULTATION : %.2f\n", Node_pointer->IdMedecin, Node_pointer->Nom ? Node_pointer->Nom : "", Node_pointer->Prenom ? Node_pointer->Prenom : "", Node_pointer->Email ? Node_pointer->Email : "", Node_pointer->Telephone ? Node_pointer->Telephone : "", Node_pointer->Adresse ? Node_pointer->Adresse : "", Node_pointer->Cin ? Node_pointer->Cin : "", Node_pointer->NombrePatientPeriode, Node_pointer->PrixConsultation);
      printf("----------------------------------------------------\n");

      Node_pointer = Node_pointer->next;
   }
   if (Node_pointer == begin_medecin)
   {
      printf("-----------------------------------------------------\n");
      printf("il y a aucun medecin\n");
      printf("-----------------------------------------------------\n");
   }
}
void afficherMedecin(int id)
{
   medecin *ptr = begin_medecin;
   while (ptr != NULL && ptr->IdMedecin != id)
   {
      ptr = ptr->next;
   }
   if (ptr == NULL)
   {
      printf("-----------------------------------------------------\n");
      printf("il y a aucun medecin\n");
      printf("-----------------------------------------------------\n");
      return;
   }
   if (ptr->IdMedecin == id)
   {
      printf("----------------------------------------------------\n");
      printf("ID : %d\nNom : %s\nPrenom : %s\nEMAIL : %s\nTELEPHONE : %s\nADRESSE : %s\nCIN : %s\nNOMBRE PATIENT : %d\nPRIX CONSULTATION : %.2f\n", ptr->IdMedecin, ptr->Nom ? ptr->Nom : "", ptr->Prenom ? ptr->Prenom : "", ptr->Email ? ptr->Email : "", ptr->Telephone ? ptr->Telephone : "", ptr->Adresse ? ptr->Adresse : "", ptr->Cin, ptr->NombrePatientPeriode, ptr->PrixConsultation);
      printf("----------------------------------------------------\n");
   }
   else
   {
      printf("-----------------------------------------------------\n");
      printf("Le Medecin n'est pas trouvee\n");
      printf("-----------------------------------------------------\n");
   }
}
void UpdateMedecin(int id)
{
   medecin *Node_pointer = begin_medecin;
   while (Node_pointer != NULL && Node_pointer->IdMedecin != id)
   {
      Node_pointer = Node_pointer->next;
   }
   if(!Node_pointer)
   {
      printf("Medecin n'existe pas\n");
      return;
   }
   char *str;
   if (Node_pointer->IdMedecin == id)
   {
      printf("Note : laissez le champ vide si vous ne voulez pas changer\n");
      printf("Nom : ");
      if ((str = trim(saisirChaine())) && isName(str))
      {
         free(Node_pointer->Nom);
         Node_pointer->Nom = str;
      }
      printf("Prenom : ");
      if ((str = trim(saisirChaine())) && isName(str))
      {
         free(Node_pointer->Prenom);
         Node_pointer->Prenom = str;
      }
      printf("Email : ");
      if ((str = trim(saisirChaine())) && isEmail(str))
      {
         free(Node_pointer->Email);
         Node_pointer->Email = str;
      }
      printf("Telephone : ");
      if ((str = trim(saisirChaine())) && isTelephone(str))
      {
         free(Node_pointer->Telephone);
         Node_pointer->Telephone = str;
      }
      printf("Adresse : ");
      if ((str = trim(saisirChaine())) && strlen(str) > 10)
      {
         free(Node_pointer->Adresse);
         Node_pointer->Adresse = str;
      }
      printf("Cin : ");
      if ((str = trim(saisirChaine())) && strlen(str) > 6)
      {
         free(Node_pointer->Cin);
         Node_pointer->Cin = str;
      }

      printf("Nombre de patient par periode : ");
      if ((str=trim(saisirChaine())) && isPositifInteger(str))
      {
         Node_pointer->NombrePatientPeriode = chaineToInt(str);
      }
      printf("Prix de consultation : ");
      if ((str=trim(saisirChaine())) && isPositifFloat(str))
      {
         Node_pointer->PrixConsultation = chaineToInt(str);
      }
      printf("\nInformations Medecin mis a jour avec succes\n\n");
   }
   else
   {
      printf("-----------------------------------------------------");
      printf("Le Medecin n'est pas trouvee\n");
      printf("-----------------------------------------------------\n");
   }
}
void clean_listeMedecin()
{

   medecin *current = begin_medecin;
   medecin *next;

   while (current != NULL)
   {

      next = current->next;
      if (current->Nom)
         free(current->Nom);
      if (current->Prenom)
         free(current->Prenom);
      if (current->Email)
         free(current->Email);
      if (current->Telephone)
         free(current->Telephone);
      if (current->Adresse)
         free(current->Adresse);
      if (current->Cin)
         free(current->Cin);

      if (current)
         free(current);
      current = next;
   }
}
int isIdMedecinExiste(int id)
{
   medecin *current = begin_medecin;
   while (current != NULL && current->IdMedecin != id)
   {
      current = current->next;
   }
   if (current == NULL)
      return 0;
   return 1;
}
int getNbPatientsPeriode(int id)
{
   medecin *current = begin_medecin;
   while (current != NULL && current->IdMedecin != id)
   {
      current = current->next;
   }
   if (current == NULL)
      return 0;
   return current->NombrePatientPeriode;
}
void menuMedecin()
{
   char *chaineChoix = NULL, *chaine = NULL;
   int choice = 0;

   while (1)
   {
      printf("--------------------------------------------------\n");
      printf("Medecin : \n");
      printf("--------------------------------------------------\n");
      printf("1. Ajouter un Medecin\n");
      printf("--------------------------------------------------\n");
      printf("2. Afficher tous les Medecins\n");
      printf("--------------------------------------------------\n");
      printf("3. chercher un Medecin via son ID\n");
      printf("--------------------------------------------------\n");
      printf("4. Modifier un Medecin\n");
      printf("--------------------------------------------------\n");
      printf("5. Changement de la menu\n");
      printf("--------------------------------------------------\n");
      printf("Tapez votre choixe : ");
      //Traitement du choix :
      chaineChoix = saisirChaine();
      chaineChoix = trim(chaineChoix);
      if (isPositifInteger(chaineChoix))
      {
         choice = chaineToInt(chaineChoix);
         free(chaineChoix);
         chaineChoix = NULL;
      }
      switch (choice)
      {
      case 1:
         AjouterMedecin();

         break;
      case 2:
         afficherMedecins();

         break;
      case 3:
         printf("Saisir l'Id du Medecin: ");
         chaine = trim(saisirChaine());
         if(isPositifInteger(chaine))
         {
            afficherMedecin(chaineToInt(chaine));
            break;
         }
         else
         {
            printf("Information saisie incorrecte\n");
            break;
         }
      case 4:
         printf("Saisir l'Id du Medecin: ");
         chaine = trim(saisirChaine());
         if(isPositifInteger(chaine))
         {
            UpdateMedecin(chaineToInt(chaine));
            break;
         }
         else
         {
            printf("Information saisie incorrecte\n");
            break;
         }
      case 5:
         return;
      default:
         printf("Choix invalide\n");
         break;
      }
   }
}