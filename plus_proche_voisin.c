#include "tsp_solver.h"

void plus_proche_voisin(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float))
{
  float dist, dist_totale = 0;
  float a, b, c, d = 0;
  float temp = 0;
  int k = 0;

  for (int i = 0; i <= nb_coord - 2; i++)
  { // 1er boucle: On prend une coordonnée. Il faut en tout passer 51 fois sur cette boucle for (Car on a 52 elements mais le premier est déjà trié donc 51) donc on fait nb_coord-2 et non pas nb_coord-1.
    a = tableau[i][0];
    b = tableau[i][1];
    k = i + 1;
    dist = (predicat(a, b, tableau[i + 1][0], tableau[i + 1][1]));
    for (int j = 1 + i; j <= nb_coord - 1; j++)
    {
      c = tableau[j][0];
      d = tableau[j][1];
      if (dist > (predicat(a, b, c, d)))
      {        // Si notre distance est plus grande que la nouvelle distance alors on garde la nouvelle (On cherche la plus petite distance).
        k = j; // On sauvegarde l'indice de la valeur avec la plus petite distance, ça nous permet de la retenir pour plus tard la supprimer.
        dist = (predicat(a, b, c, d));
      }
    }
    dist_totale += dist; // On veut la somme de la distance.
    tab_dist[i] = dist;

    temp = tableau[k][0]; // Le swap.
    tableau[k][0] = tableau[i + 1][0];
    tableau[i + 1][0] = temp;

    temp = tableau[k][1];
    tableau[k][1] = tableau[i + 1][1];
    tableau[i + 1][1] = temp;
    loop_printer(tableau,i,i+1,dist,dist_totale);
  }
  // Dernière boucle: On doit revenir au tout premier element et compter cette distance.
  dist = (predicat(tableau[nb_coord - 1][0], tableau[nb_coord - 1][1], tableau[0][0], tableau[0][1]));
  dist_totale = dist_totale + dist;
  tab_dist[nb_coord - 1] = dist;
  dist_parcourue = dist_totale;
  loop_printer(tableau,nb_coord-1,0,dist,dist_totale);
}
