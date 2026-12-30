#include "tsp_solver.h"

// Permet de trier le tableau de manière aléatoire: La première coordonnée sera aléatoire, pareil pour la seconde, etc.
void random_voisin(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float)){
  int temp = 0;
  int j = 0;
  float dist,dist_totale;
  int min = 0;
  int max = nb_coord-1;

  j = rand() % (max - min + 1) + min;           // On récupère un indice aléatoire dans le tableau.
  temp = tableau[0][0];
  tableau[0][0] = tableau[j][0];                // Le premier elt devient celui de l'indice aléatoire, puis on swap les deux grâce au temp.
  tableau[j][0] = temp;
  temp = tableau[0][1];
  tableau[0][1] = tableau[j][1];
  tableau[j][1] = temp;

  for(int i=1;i<=nb_coord-1;i++){                   // Note: La raison qu'on fait tableau[0][...] hors boucle c'est car, si on veut calculer la distance, on a besoin d'au moins deux coordonnées de faites.
    min = i;
    max = nb_coord-1;
    j = rand() % (max - min + 1) + min;

    temp = tableau[i][0];
    tableau[i][0] = tableau[j][0];
    tableau[j][0] = temp;

    temp = tableau[i][1];
    tableau[i][1] = tableau[j][1];
    tableau[j][1] = temp;


    dist = predicat(tableau[i-1][0],tableau[i-1][1],tableau[i][0],tableau[i][1]);
    dist_totale += dist;
    tab_dist[i-1] = dist;
    loop_printer(tableau,i-1,i,dist,dist_totale);
    // On continue jusqu'à avoir fini de parcourir le tableau!
  }
  dist = (predicat(tableau[nb_coord - 1][0], tableau[nb_coord - 1][1], tableau[0][0], tableau[0][1]));
  dist_totale = dist_totale + dist;
  tab_dist[nb_coord - 1] = dist;
  loop_printer(tableau,nb_coord-1,0,dist,dist_totale);
  // Dernière boucle: On doit revenir au tout premier element et compter cette distance.
}
