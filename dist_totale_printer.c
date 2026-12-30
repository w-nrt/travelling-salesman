#include "tsp_solver.h"

void dist_totale_printer(float tab_dist[], int nb_coord)
{
  if (tab_dist == NULL)
  {
    printf("Erreur: tab_dist NULL\n");
    return;
  }
  float dist_totale = 0;
  for (int i = 0; i <= nb_coord - 1; i++)
  {
    dist_totale += tab_dist[i];
  }
  printf("Dist totale actuelle: %f \n", dist_totale);
}
