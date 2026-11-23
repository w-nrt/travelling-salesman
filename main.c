#include <stdio.h>
#include <string.h>
#define file_dir "instances_projet"

typedef struct {
    char name[50];
    char desc[100];
    int dimension;
    char EDGE_WEIGHT_TYPE[6];
    float NODE_COORD_SECTION[100][2];
} Instance;

void read_instance(Instance *instance, FILE *file) {
    fscanf(file, "NAME: %s\n", instance->name); // to be fixed
    fscanf(file, "COMMENT: %s\n", instance->desc);
    fscanf(file, "DIMENSION: %d\n", &instance->dimension);
    fscanf(file, "EDGE_WEIGHT_TYPE: %s\n", instance->EDGE_WEIGHT_TYPE);

    int i;
    char c[20];
    fgets(c, 20, file);
    while (strcmp(c, "NODE_COORD_SECTION\n") != 0) {
        fgets(c, 20, file);
    }
    while (strcmp(c, "EOF\n")){
       fscanf(file, "%d %f %f\n", &i, &instance->NODE_COORD_SECTION[i][0], &instance->NODE_COORD_SECTION[i][1]);
       printf("get: %s", c);
       fgets(c, 20, file);
    }
}

int main(){

    Instance inst;

    FILE *file = fopen(file_dir "/berlin52.tsp", "r");
    if (file == NULL) {
        printf("erreur file n'existe pas.\n");
        return 1;
    }

    read_instance(&inst, file);
    printf("Instance Name: %s\n", inst.name);
    printf("Instance Description: %s\n", inst.desc);
    printf("Instance Dimension: %d\n", inst.dimension);
    printf("Instance Edge Weight Type: %s\n", inst.EDGE_WEIGHT_TYPE);
    printf("random cordinates: %f %f\n", inst.NODE_COORD_SECTION[0][0], inst.NODE_COORD_SECTION[0][1]);

    fclose(file);
    return 0;
}