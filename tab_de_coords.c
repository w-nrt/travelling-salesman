#include "tsp_solver.h"

void tab_de_coords(TSPLIB *instance, float tab_coords[][2], int nb_coord)
{ // "tab_coords[][2]" C'est un tableau de 2 statique donc pour la deuxième case on écrit sa taille.
  if (instance == NULL || tab_coords == NULL)
  {
    printf("Erreur: instance ou tab_coords NULL\n");
    return;
  }
  for (int i = 0; i <= nb_coord - 1; i++)
  {
    for (int j = 0; j <= 1; j++)
    {
      tab_coords[i][j] = instance->node_coord_section[i][j]; // On viens stocker tous les coordonnées de l'instance dans le tab, on s'arrête une fois qu'on a tout les coordonnées valides (pour berlin52: 52 coordonnées totales).
      // printf("%d %f \n", i, tab_coords[i][j]);
    }
  }
}
