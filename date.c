#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <time.h>

#include "date.h"
#include "utile.h"

#define separateurDate "/"

int isDate(unsigned int jour, unsigned int mois, unsigned int annee)
{
    unsigned int dureeMois[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (mois == 0 || mois > 12)
    {
        return 0;
    }
    if (annee % 4 == 0 && mois == 2)
    {
        dureeMois[mois - 1] = 29;
    }
    if (jour == 0 || jour > dureeMois[mois - 1])
    {
        return 0;
    }
    if (annee == 0)
    {
        return 0;
    }

    return 1;
}
int isChaineDate(char *str)
{
    unsigned int jour, mois, annee;
    char *temp = NULL, *token = NULL;

    if (!str || strlen(str) < 8)
    {
        return 0;
    }
    temp = calloc(strlen(str) + 1, sizeof(char));
    strcpy(temp, str);
    // Jour :
    token = strtok(temp, separateurDate);
    if (!isPositifInteger(token))
    {
        return 0;
    }
    jour = chaineToInt(token);
    // Mois :
    token = strtok(NULL, separateurDate);
    if (!isPositifInteger(token))
    {
        return 0;
    }
    mois = chaineToInt(token);
    // Annee:
    token = strtok(NULL, separateurDate);
    if (!isPositifInteger(token))
    {
        return 0;
    }
    annee = chaineToInt(token);

    free(temp);
    temp = NULL;
    return isDate(jour, mois, annee);
}
int comparerDates(date a, date b)
{
    if (a.annee != b.annee)
    {
        return a.annee - b.annee;
    }
    if (a.mois != b.mois)
    {
        return a.mois - b.mois;
    }
    return a.jour - b.jour;
}
date getDateAujourdhui()
{
    date date;
    time_t t;
    struct tm *tm_info;

    time(&t);
    tm_info = localtime(&t);
    date.jour = tm_info->tm_mday;
    date.mois = tm_info->tm_mon + 1;
    date.annee = tm_info->tm_year + 1900;
    return date;
}
date chaineToDate(char *chaine)
{
    date date;

    date.jour = chaineToInt(strtok(chaine, separateurDate));
    date.mois = chaineToInt(strtok(NULL, separateurDate));
    date.annee = chaineToInt(strtok(NULL, separateurDate));
    return date;
}
date initialiserDate()
{
    date date;
    date.jour = 0;
    date.mois = 0;
    date.annee = 0;
    return date;
}
