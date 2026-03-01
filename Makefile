# Définir les variables
CC = gcc                  # Le compilateur utilisé
CFLAGS = -Wall             # Options de compilation (affiche tous les avertissements)
SRC = main.c utile.c date.c patient.c medecin.c maladie.c patientMaladie.c rendezVous.c consultation.c ordonnance.c medicament.c prescriptionMedicament.c analyse.c resultatAnalyse.c Radio.c resultatRadio.c# Liste des fichiers source (sans dossier src)
OBJ = $(SRC:.c=.o)         # Transformation des fichiers .c en .o
EXEC = ex       # Nom de l'exécutable final

# Règle principale
all: $(EXEC)

# Règle pour générer l'exécutable
$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

# Règle pour compiler les fichiers .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyer les fichiers intermédiaires et l'exécutable
clean:
	del /Q *.o

# Exécuter le programme après compilation
run: all
	./$(EXEC)

