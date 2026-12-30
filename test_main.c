#include "tsp_solver.h"

int main(void)
{
    TSPLIB instance;
    FILE *fichier = fopen("instances_projet/pcb3038.tsp", "r");

    if (fichier == NULL)
    {
        perror("Impossible d'ouvrir instances_projet/berlin52.tsp");
        return 1;
    }

    printf("Instance declaree\n");
    if (read_instance(&instance, fichier) < 0)
    {
        fprintf(stderr, "Erreur pendant la lecture de l'instance\n");
        fclose(fichier);
        free(instance.node_coord_section);
        return 1;
    }
    fclose(fichier);

    printf("Instance lue\n");
    printf("Instance name: %s\n", instance.name);
    printf("Instance dimension: %d\n", instance.dimension);
    printf("Instance edge weight type: %s\n", instance.edge_weight_type);
    printf("Instance node coordinates:\n");
    for (int i = 0; i < instance.dimension; i++)
    {
        printf("  Node %d: (%.2f, %.2f)\n", i + 1,
               instance.node_coord_section[i][0],
               instance.node_coord_section[i][1]);
    }

    free(instance.node_coord_section);
    return 0;
}