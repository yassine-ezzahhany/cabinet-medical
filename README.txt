# Projet Final C - Gestion d'un centre médical

Application console en C pour gérer les principales données d'un centre médical :
- patients
- médecins
- maladies
- rendez-vous
- consultations
- ordonnances
- médicaments
- analyses / résultats d'analyses
- radios / résultats radios

Le programme charge les données au démarrage depuis des fichiers CSV, permet de les manipuler via des menus, puis sauvegarde les modifications à la fermeture.

## 1) Prérequis

- Système : Windows (testé avec MinGW)
- Compilateur C : `gcc`
- Outil de build : `make` ou `mingw32-make`

## 2) Compilation et exécution

Depuis le dossier du projet :

```bash
mingw32-make run
```

Alternative selon votre installation :

```bash
make run
```

Commandes utiles :

```bash
mingw32-make      # compile (cible all)
mingw32-make run  # compile puis exécute
mingw32-make clean
```

L'exécutable généré par le `Makefile` est :

```text
ex
```

## 3) Fonctionnement général

Au lancement, le programme :
1. initialise et charge les données de toutes les entités ;
2. affiche un menu principal ;
3. redirige vers les sous-menus de gestion.

Menus disponibles dans `main.c` :
- Patient
- Médecin
- Maladie
- Patient-Maladie
- Rendez-vous
- Consultation
- Ordonnance
- Médicament
- Prescription-Médicament
- Analyse
- Résultat-Analyse
- Radio
- Résultat-Radio

À la sortie (`choix 0`), l'application tente de sauvegarder toutes les données.

## 4) Structure du projet

Le projet est organisé en modules C (`.c/.h`) par entité métier :

- `patient.*`, `medecin.*`, `maladie.*`, etc.
- `utile.*` : fonctions utilitaires (saisie, conversions, validation, etc.)
- `date.*` : gestion des dates
- `main.c` : point d'entrée et menu principal
- `Makefile` : compilation et exécution

Données :
- Dossier principal + dossier `data/`
- Fichiers CSV par entité (`patients.csv`, `consultations.csv`, `analyses.csv`, etc.)

## 5) Conseils d'utilisation

- Lancer toujours le programme depuis la racine du projet pour conserver les chemins de fichiers cohérents.
- Ne pas modifier manuellement les CSV pendant l'exécution.
- En cas d'erreur d'initialisation, vérifier la présence et les droits d'accès des fichiers CSV.

## 6) Résolution de problèmes

- `gcc` non reconnu : ajouter MinGW au `PATH` Windows.
- `mingw32-make` non reconnu : installer Make pour MinGW ou utiliser la commande `make` si disponible.
- Échec de sauvegarde à la sortie : vérifier que les fichiers CSV ne sont pas ouverts par une autre application.

## 7) Améliorations possibles

- Ajouter des tests unitaires pour les fonctions critiques.
- Centraliser la configuration des chemins de données.
- Remplacer les structures en mémoire par une couche d'accès données plus robuste.
- Ajouter une journalisation (logs) pour faciliter le diagnostic.

---

Auteur : Projet C de gestion médicale (version console)
