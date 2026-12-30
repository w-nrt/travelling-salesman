#include "tsp_solver.h"

int read_instance(TSPLIB *instance, FILE *fichier)
{
  int i = 0;
  float x, y;
  char c[50];

  if (fichier == NULL || instance == NULL)
  {
    printf("Erreur: fichier ou instance NULL\n");
    return -1;
  }
  
  lire_ligne(fgets(c, 50, fichier), instance->name); // On call la fonction lire_ligne: On prend la ligne actuelle de fichier dans c, et puis dans la fonction on retire le début ("NAME:" par exemple) pour ne garder que ce qu'il y a après.
  lire_ligne(fgets(c, 50, fichier), instance->type);
  lire_ligne(fgets(c, 50, fichier), instance->comment);
  lire_ligne(fgets(c, 50, fichier), c);
  instance->dimension = atoi(c); // On convertit le char en int pour instance->dimension.
  lire_ligne(fgets(c, 50, fichier), instance->edge_weight_type);

  fgets(c, 50, fichier); // On saute la ligne NODE_COORD_SECTION

  if (instance->node_coord_section == NULL) {
    printf("\n\n! ! ! ERREUR ! ! !.\nImpossible d'allouer la memoire pour node_coord_section pour %s\n", instance->name);
    return -1;
}
  instance->node_coord_section = malloc(instance->dimension * sizeof(*instance->node_coord_section));  //on alloue l'espace du tableau en fonction de la dimension annoncé dans le format .tsp
  // ^^ car c'est un tableau 2D avec deja t[2], pour allouer une case en plus on alloue 2 floats en plus soit la taille de 2 floats soit sizeof(*instance->node_coord_section) et on multiplie par le nombre de cases qu'on veut soit instance->dimension.

  while (fgets(c, 50, fichier) != NULL && strcmp(c, "EOF"))
  { // Tant que notre nouvelle ligne est pas nulle et différente de "EOF"
    if (sscanf(c, "%d %f %f", &i, &x, &y) == 3)
    { // On match un pattern, ici on match qu'on ait un int séparé d'espace, puis un float séparé d'espace puis un float, c'est un double check pour voir si on est bien sur une ligne du type "1 565.0 575.0" par exemple.
      if (i <= instance->dimension && i > 0) // car il commence a 1 dans le fichier et finis a dimension
      {                                             // On vérifie de ne pas dépasser le tableau, le i est le même que celui utilisé dans sscanf donc il est égal au int tout à gauche de la ligne actuelle.
        instance->node_coord_section[i - 1][0] = x; // Le i commence à un, donc on fait ça pour le mettre correctement dans le tableau.
        instance->node_coord_section[i - 1][1] = y; // Note: On a un décalage de 1 entre berlin52 et notre tableau car berlin52 commence à 1 et finis à 52 tandis qu'on commence à 0 et finis à 51.
        // printf("PREMIER FLOAT, LIGNE: %d %f \n", i, instance->node_coord_section[i-1][0]);
        // printf("SECOND FLOAT, LIGNE: %d %f \n", i, instance->node_coord_section[i-1][1]);
      }
    }
  }

  
  return i; // return nb_coord
}
