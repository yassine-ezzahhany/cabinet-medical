#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <ctype.h>

#define ASCII_ZERO 48
#define ASCII_NEUF 57
#define ASCII_A 65
#define ASCII_Z 90

char *saisirChaine()
{
    char *str = NULL, c;
    int nbc = 0;

    while ((c = getchar()) != '\n')
    {
        str = realloc(str, ++nbc * sizeof(char));
        if (str == NULL)
        {
            perror("erreur d'allocation memoire");
            exit(1);
        }
        str[nbc - 1] = c;
    }
    str = realloc(str, ++nbc * sizeof(char));
    str[nbc - 1] = '\0';
    return str;
}
int isPositifInteger(char *chaine)
{
    int i = 0;

    if (!chaine || strlen(chaine) == 0)
    {
        return 0;
    }
    while (chaine[i] != '\0')
    {
        if (chaine[i] < ASCII_ZERO || chaine[i] > ASCII_NEUF)
        {
            return 0;
        }
        i++;
    }
    return 1;
}
int isPositifFloat(char *chaine)
{
    int i = 0, nbPoints = 0;

    if (!chaine || strlen(chaine) == 0)
    {
        return 0;
    }
    while (chaine[i] != '\0')
    {
        if (chaine[i] == '.')
        {
            if (++nbPoints > 1)
            {
                return 0;
            }
        }
        else if (chaine[i] < ASCII_ZERO || chaine[i] > ASCII_NEUF)
        {
            return 0;
        }
        i++;
    }
    return 1;
}
int isName(char *chaine)
{
    int i = 0, nbEspaces = 0;
    if (!chaine || strlen(chaine) == 0)
    {
        return 0;
    }
    while (chaine[i] != '\0')
    {
        if (chaine[i] != ' ' && (chaine[i] < ASCII_A || chaine[i] > ASCII_Z) && (chaine[i] < ASCII_A + 32 || chaine[i] > ASCII_Z + 32))
        {
            return 0;
        }
        if (chaine[i] == ' ')
        {
            nbEspaces++;
        }
        i++;
    }
    if (nbEspaces == strlen(chaine))
    {
        return 0;
    }
    return 1;
}
int chaineToInt(char *chaine)
{
    int i, nombre = 0, multiple = 1;

    for (i = strlen(chaine) - 1; i > -1; i--)
    {
        nombre += multiple * (chaine[i] - ASCII_ZERO);
        multiple *= 10;
    }
    return nombre;
}
float chaineToReel(char *chaine)
{
    int i, indiceVirgule;
    float nombre = 0, multiple = 1;

    for (i = strlen(chaine) - 1; i > -1 && chaine[i] != '.'; i--)
    {}
    //Si le nombre ne contient pas de vergule :
    if(i == -1)
    {
        for (i = strlen(chaine) - 1; i > -1; i--)
        {
            nombre += multiple * (chaine[i] - ASCII_ZERO);
            multiple *= 10;
        }
        return nombre;
    }
    //Sinon : 
    indiceVirgule = i;
    for (i = indiceVirgule - 1; i > -1; i--)
    {
        nombre += multiple * (chaine[i] - ASCII_ZERO);
        multiple *= 10;
    }
    multiple = 1.0 / 10;
    for (i = indiceVirgule + 1; i < strlen(chaine); i++)
    {
        nombre += multiple * (chaine[i] - ASCII_ZERO);
        multiple /= 10;
    }
    return nombre;
}
int isTelephone(char *chaine)
{
    if (chaine == NULL || strlen(chaine) != 10)
    {
        return 0;
    }
    int i = 0;
    if (chaine[i++] != ASCII_ZERO || (chaine[i] != ASCII_ZERO + 5 && chaine[i] != ASCII_ZERO + 6 && chaine[i++] != ASCII_ZERO + 7))
    {
        return 0;
    }
    while (chaine[i] != '\0')
    {
        if (chaine[i] < ASCII_ZERO || chaine[i] > ASCII_NEUF)
        {
            return 0;
        }
        i++;
    }
    return 1;
}
int isEmail(char *email)
{
    if (email == NULL || strlen(email) < 5)
    {
        return 0;
    }

    char *at = strchr(email, '@');
    if (!at || at == email) // Aucun @ ou il est en première position
    {
        return 0;
    }
    char *dot = strrchr(at, '.');
    if (!dot || dot < at + 2 || dot[1] == '\0') // Pas de . après @ ou trop proche
    {
        return 0;
    }
    // Vérifier les caractères valides
    for (char *ptr = email; *ptr; ptr++)
    {
        if (!isalnum(*ptr) && *ptr != '@' && *ptr != '.' && *ptr != '_' && *ptr != '-')
        {
            return 0;
        }
    }

    return 1; // E-mail valide
}
int isCin(char *cin)
{
    if(!cin || strlen(cin) < 6)
    {
        return 0;
    }
    int i = 0;
    while (i < strlen(cin))
    {
        if(i == 0)
        {
            if((cin[i] < ASCII_A || cin[i] > ASCII_Z) && (cin[i] < ASCII_A + 32 || cin[i] > ASCII_Z + 32))
            {
                return 0;
            }
        }
        else if(i == 1 )
        {
            if((cin[i] < ASCII_A || cin[i] > ASCII_Z) && (cin[i] < ASCII_A + 32 || cin[i] > ASCII_Z + 32) && (cin[i] < ASCII_ZERO || cin[i] > ASCII_NEUF))
            {
                return 0;
            }
        }
        else
        {
            if(cin[i] < ASCII_ZERO || cin[i] > ASCII_NEUF)
            {
                return 0;
            }
        }
        i++;
    }
    return 1;
}
char *dupliquer(char *chaine)
{
    char *newChaine = NULL;
    int nbc = 0;

    if (chaine == NULL || strlen(chaine) == 0)
    {
        return NULL;
    }
    while (chaine[nbc] != '\0')
    {
        newChaine = realloc(newChaine, (++nbc) * sizeof(char));
        newChaine[nbc - 1] = chaine[nbc - 1];
    }

    newChaine = realloc(newChaine, (++nbc) * sizeof(char));
    newChaine[nbc - 1] = '\0';
    return newChaine;
}
int trouverOccurence(char *chaine, char *sousChaine)
{
    int i = 0, k;

    if (chaine == NULL || sousChaine == NULL || strlen(chaine) == 0 || strlen(sousChaine) == 0)
    {
        return 0;
    }

    if (strlen(chaine) < strlen(sousChaine))
    {
        return 0;
    }
    while (chaine[i] != '\0')
    {
        if (chaine[i] == sousChaine[0])
        {
            for (k = 1; k < strlen(sousChaine); k++)
            {
                if (sousChaine[k] != chaine[i + k])
                {
                    i += k;
                    break;
                }
            }
            if (k == strlen(sousChaine))
            {
                return 1;
            }
        }
        i++;
    }
    return 0;
}
int isIdentiquesChaines(char *chaine1, char *chaine2)
{
    int i = 0;

    if (chaine1 == NULL || chaine2 == NULL || strlen(chaine1) == 0 || strlen(chaine2) == 0 || strlen(chaine1) != strlen(chaine2))
    {
        return 0;
    }
    while (chaine1[i] != '\0')
    {
        if (chaine1[i] != chaine2[i])
        {
            return 0;
        }
        i++;
    }
    return 1;
}
char *trim(char *chaine)
{
    if(!chaine) {
        return NULL;
    }
    char *finalChaine = NULL;
    int nbc = 0, i = 0, j;

    // trouver la 1 er carartere apres les espaces de debut:
    while (chaine[i] == ' ')
    {
        i++;
    }
    j = i;
    // trouver la 1 er carartere avant les espaces de fin:
    i = strlen(chaine) - 1;
    while (chaine[i] == ' ')
    {
        i--;
    }
    while (j <= i)
    {
        finalChaine = realloc(finalChaine, (++nbc) * sizeof(char));
        finalChaine[nbc - 1] = chaine[j++];
    }
    finalChaine = realloc(finalChaine, (++nbc) * sizeof(char));
    finalChaine[nbc - 1] = '\0';
    free(chaine);
    return finalChaine;
}
char *readline(FILE *file)
{
    char *str = NULL, c;
    int nbc = 0;
    while ((c = fgetc(file)) != EOF && c != '\n')
    {
        str = realloc(str, (nbc + 1) * sizeof(char));
        str[nbc++] = c;
    }
    if (nbc > 0)
    {
        str = realloc(str, (nbc + 1) * sizeof(char));
        str[nbc] = '\0';
    }
    return str;
}