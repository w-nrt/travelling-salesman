#include "tsp_solver.h"

void loop_printer(float tableau[][2], int i, int j, float dist, float dist_totale)
{
  if (tableau == NULL)
  {
    printf("Erreur: tableau NULL\n");
    return;
  }
  printf("Boucle: %d\n", i + 1);
  printf("Coors actuelles: %f %f \n", tableau[i][0], tableau[i][1]); // Au départ, c'est tableau[0]
  printf("Nouveaux coors: %f %f \n", tableau[j][0], tableau[j][1]);  // La valeur dont la distance est la plus petite de tableau[0].
  printf("Distance: %f \n", dist);
  printf("Distance totale actuelle: %f \n\n", dist_totale);
}
