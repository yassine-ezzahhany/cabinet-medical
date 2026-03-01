#ifndef UTILE_H
#define UTILE_H

char *saisirChaine();
int isPositifInteger(char *);
int isPositifFloat(char *);
int isName(char *);
int chaineToInt(char *);
float chaineToReel(char *);
int isTelephone(char *);
int isEmail(char *);
int isCin(char *);
char *dupliquer(char *);
int trouverOccurence(char *, char *);
int isIdentiquesChaines(char *, char *);
char *trim(char *);
char *readline(FILE *);

#endif