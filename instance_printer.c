#include "tsp_solver.h"

void instance_printer(TSPLIB *instance)
{
  if (instance == NULL)
  {
    printf("Erreur: instance NULL\n");
    return;
  }
  printf("LE NOM: %s\n", instance->name);
  printf("LE TYPE: %s\n", instance->type);
  printf("LE COMMENTAIRE: %s\n", instance->comment);
  printf("LA DIMENSION: %d\n", instance->dimension);
  printf("LE EDGE WEIGHT TYPE: %s\n", instance->edge_weight_type);
}
