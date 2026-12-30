#ifndef TSP_SOLVER_H
#define TSP_SOLVER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dirent.h> 
#include <stddef.h>

#define FILE_DIR "instances_projet" // a retirer

typedef struct TSPLIB
{
  char name[20]; // Tous seront des char, si certains doivent être transformés en autre chose (ex: Dimension) alors ça sera fait.
  char type[4];  // Chaque 'type' est égal à: 'TSP', or on lui donne 4 et non pas 3 car dans le code plus tard, on lui donnera un bout vide à la fin, donc il nous faut 4.
  char comment[50];
  int dimension;
  char edge_weight_type[7];
  float (*node_coord_section)[2]; //Tableau dynamique, on alloue l'espace proprement pendant la lecture dans read_instance.c avec un malloc
} TSPLIB;

int nb_coord = 0; // Variable globale qui Permettra d'avoir le nombre de coordonnées pour pouvoir faire des tableaux avec.

void lire_ligne(char *fgetsortie, char *sortie);
int read_instance(TSPLIB *instance, FILE *fichier);
int compter_nombre_de_fichiers(const char *repertoire);
void instance_printer(TSPLIB *instance);
void loop_printer(float tableau[][2], int i, int j, float dist, float dist_totale);
void dist_totale_printer(float tab_dist[], int nb_coord);
float dist_euclidienne(float a, float b, float c, float d);
float dist_euclidienne_arrondie(float a, float b, float c, float d);
float dist_manhattan(float a, float b, float c, float d);
void tab_de_coords(TSPLIB *instance, float tab_coords[][2], int nb_coord);
void plus_proche_voisin(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float));
void random_voisin(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float));
void or_opt(float tableau[][2], int nb_coord, float (*predicat)(float, float, float, float));
void two_opt(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float));
void inserer_oropt(int pos_a, int pos_b, int n, int nb_coord, float tab[][2]);
float calc_dist_tot(float tab[][2], int nb_coord, float (*predicat)(float, float, float, float));
void tsp_mega_solver(char instance_tsp, void (*solution_initiale)(float,float,int,float), void (*type_mouvement)(float,float,int,float), float (*type_distance)(float, float, float, float));


#endif
