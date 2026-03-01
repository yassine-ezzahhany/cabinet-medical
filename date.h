#ifndef DATE_H
#define DATE_H

struct Date
{
    unsigned int jour;
    unsigned int mois;
    unsigned int annee;
};
typedef struct Date date;

int isDate(unsigned int, unsigned int, unsigned int);
int isChaineDate(char *);
int comparerDates(date, date);
date getDateAujourdhui();
date chaineToDate(char *);
date initialiserDate();

#endif