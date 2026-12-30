/*
gcc -Wall -Wextra script_utilisateur.c lire_ligne.c read_instance.c compter_nombre_de_fichiers.c instance_printer.c loop_printer.c dist_totale_printer.c dist_euclidienne.c tab_de_coords.c plus_proche_voisin.c two_opt.c -o a
*/

#include "tsp_solver.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dirent.h>

/*int main(){
  char instance_tsp = "/berlin52.tsp";
  int nb_coord = 0;

  tsp_mega_solver(instance_tsp,plus_proche_voisin,two_opt,dist_euclidienne);
}*/

// ^^^^ Le but c'est que l'utilisateur n'ait que à taper ça pour que ça marche.

int main()
{
  // en dessous de cette ligne, temporaire
  FILE *fichier = fopen(FILE_DIR "/berlin52.tsp", "r"); // On récupère le contenu du fichier dans la variable fichier.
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
  plus_proche_voisin(tab_coords, tab_dist, nb_coord, dist_euclidienne); // On prend un tab de coordonnées et on le trie selon lequel est le plus proche de celui d'avant jusqu'à parcourir tous les coordonnées. On dit que c'est une méthode gloutone.
  //random_voisin(tab_coords, tab_dist, nb_coord, dist_euclidienne);    // Permet de trier le tableau de manière aléatoire: La première coordonnée sera aléatoire, pareil pour la seconde, etc.
  two_opt(tab_coords, tab_dist, nb_coord, dist_euclidienne);
  // or_opt(tab_coords, nb_coord, dist_euclidienne);

  fclose(fichier); // On ferme fichier pour éviter les fuites de mémoire et autre.
  free(tab_dist);
  free(instances); // On libére instances car on l'a créé à l'aide de malloc.
  return 0;
}
