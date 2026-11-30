#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define file_dir "instances_projet"

typedef struct
{
    char name[50];
    char type[6];
    char desc[50];
    int dimension;
    char EDGE_WEIGHT_TYPE[20];
    float NODE_COORD_SECTION[100][2];
} Instance;

void lire_ligne(char *fgetsortie, char *sortie)
{
    int i = 0, j = 0;
    while (fgetsortie[i] != ':')
    {
        i++;
    }

    i++; // on ne veut pas le :
    i++; // ni l'espace
    while (fgetsortie[i] != '\n' && fgetsortie[i] != '\0')
    {
        sortie[j++] = fgetsortie[i];
        i++;
    }
    sortie[j] = '\0';
}

void read_instance(Instance *instance, FILE *file)
{
    int i;
    char c[50];

    lire_ligne(fgets(c, 50, file), instance->name);
    lire_ligne(fgets(c, 50, file), instance->type);
    lire_ligne(fgets(c, 50, file), instance->desc);
    lire_ligne(fgets(c, 50, file), c);
    instance->dimension = atoi(c);
    lire_ligne(fgets(c, 50, file), instance->EDGE_WEIGHT_TYPE);

    fgets(c, 50, file);
    while (strcmp(c, "NODE_COORD_SECTION\n") != 0)
    {
        fgets(c, 50, file);
    }

    float x, y;

    while (fgets(c, 50, file) != NULL && strcmp(c, "EOF"))
    {

        if (sscanf(c, "%d %f %f", &i, &x, &y) == 3)
        {
            if (i >= 1 && i <= 100)
            {
                instance->NODE_COORD_SECTION[i - 1][0] = x;
                instance->NODE_COORD_SECTION[i - 1][1] = y;
            }
        }
    }
}

int main()
{

    Instance inst;

    FILE *file = fopen(file_dir "/berlin52.tsp", "r");
    if (file == NULL)
    {
        printf("erreur file n'existe pas.\n");
        return 1;
    }

    read_instance(&inst, file);
    printf("Instance Name: %s\n", inst.name);
    printf("instance type: %s\n", inst.type);
    printf("Instance Description: %s\n", inst.desc);
    printf("Instance Dimension: %d\n", inst.dimension);
    printf("Instance Edge Weight Type: %s\n", inst.EDGE_WEIGHT_TYPE);
    printf("random cordinates: %f %f\n", inst.NODE_COORD_SECTION[0][0], inst.NODE_COORD_SECTION[0][1]);

    fclose(file);
    return 0;
}