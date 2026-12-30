#include "tsp_solver.h"

/*Ceci est la fonction que l'utilisateur appelera quand il voudra solver une instance de tsp.
Il prend en arg:

Une instance_tsp (sous forme de char: "/berlin52.tsp") pour récupérer les données plus bas quand on fait la variable *fichier.
solution_initiale: soit la fonction plus_proche_voisin, soit random_voisin:
  prend en arg: un tab de coordonnées, un tab de distances, la taille des tableaux (nb_coord) et une distance.
type_mouvement: soit la fonction two_opt, soit or_opt:
  prend en arg: la même chose qu'avant.
type_distance: quel calcul pour la distance (dist_euclidienne, dist_euclidienne_arrondie, dist_manhattan)
  prend en arg: 4 float.

A chaque fois, l'utilisateur peux donc mettre la fonction qu'il veut autre que celles proposées par la librairie pour faire le tsp.*/
void tsp_mega_solver(char instance_tsp, void (*solution_initiale)(float,float,int,float), void (*type_mouvement)(float,float,int,float), float (*type_distance)(float, float, float, float)){
{
  FILE *fichier = fopen(FILE_DIR instance_tsp, "r"); // On récupère le contenu du fichier dans la variable fichier.
  if (fichier == NULL)
  {
    return 1; // Si le fichier n'a pas pu être ouvert.
  }

  TSPLIB instance;
  // fin temporaire
  int nb_fichiers = compter_nombre_de_fichiers(FILE_DIR);
  if (nb_fichiers < 0)
  {
    printf("Erreur lors de l'ouverture du répertoire '%s'\n", FILE_DIR);
    return -1; // erreur avec la fonction, on evite le stack overflow etc
  }

  TSPLIB *instances = malloc(sizeof(TSPLIB) * nb_fichiers); // on alloue la mémoire pour le tableau d'instances
  if (instances == NULL)
  {
    printf("Erreur allocation mémoire des instances\n");
    return 1;
  } // encore un check pour voir si l'allocation mémoire a fonctionné

  read_instance(&instance, fichier); // On retire les parties "NAME: " pour ne garder que le nom "berlin52", même logique pour type, comment, ..., on l'appelle en adresse pour qu'il soit modifié automatiquement sans return.
  // instance_printer(&instance);

  float tab_coords[nb_coord][2];
  float *tab_dist = malloc(sizeof(float) * nb_coord); // Tableau dans lequel on stockera toutes les distances.
  // On utilise un malloc car pour une raison le faire de manière traditionnelle va venir itérer sur l'autre tableau, sûrement un problème mémoire.

  tab_de_coords(&instance, tab_coords, nb_coord);                       // On va stocker les coordonnées de instance dans un autre tableau pour ne pas s'occuper du reste.
  solution_initiale(tab_coords, tab_dist, nb_coord, type_distance);
  type_mouvement(tab_coords, tab_dist, nb_coord, type_distance);

  fclose(fichier); // On ferme fichier pour éviter les fuites de mémoire et autre.
  free(tab_dist);
  free(instances); // On libére instances car on l'a créé à l'aide de malloc.
  return 0;
}
