#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dirent.h> // LINUX, PG POUR WINDOWS

// Car je code sur windows mais je veux que ça marche sur linux aussi.

#define FILE_DIR "instances_projet"

typedef struct TSPLIB
{
  char name[20]; // Tous seront des char, si certains doivent être transformés en autre chose (ex: Dimension) alors ça sera fait.
  char type[4];  // Chaque 'type' est égal à: 'TSP', or on lui donne 4 et non pas 3 car dans le code plus tard, on lui donnera un bout vide à la fin, donc il nous faut 4.
  char comment[50];
  int dimension;
  char edge_weight_type[7];
  float node_coord_section[100][2]; // On a deux flottants par ligne, exactement comme dans berlin52.tsp.
  struct TSPLIB *next;
} TSPLIB;

int nb_coord = 0; // Variable globale qui Permettra d'avoir le nombre de coordonnées pour pouvoir faire des tableaux avec.
float dist_parcourue = 0;

void lire_ligne(char *fgetsortie, char *sortie);
void read_instance(TSPLIB *instance, FILE *fichier);
int compter_nombre_de_fichiers(const char *repertoire);
void instance_printer(TSPLIB *instance);
void loop_printer(float tableau[][2], int i, int j, float dist, float dist_totale);
void dist_totale_printer(float tab_dist[], int nb_coord);
float dist_euclidienne(float a, float b, float c, float d);
float dist_euclidienne_arrondie(float a, float b, float c, float d);
float dist_manhattan(float a, float b, float c, float d);
void tab_de_coords(TSPLIB *instance, float tab_coords[][2], int nb_coord);
void plus_proche_voisin(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float));
void inserer_pair(float tableau[][2], int nb_coord, float pair[][2], int position);
void or_opt(float tableau[][2], int nb_coord, float (*predicat)(float, float, float, float));
void two_opt(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float));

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
  plus_proche_voisin(tab_coords, tab_dist, nb_coord, dist_euclidienne); // On prend un tab de coordonnées et on le trie selon lequel est le plus proche de celui d'avant jusqu'à parcourir tous les coordonnées.
  two_opt(tab_coords, tab_dist, nb_coord, dist_euclidienne);
  // or_opt(tab_coords, nb_coord, dist_euclidienne);

  fclose(fichier); // On ferme fichier pour éviter les fuites de mémoire et autre.
  free(tab_dist);
  free(instances); // On libére instances car on l'a créé à l'aide de malloc.
  return 0;
}

void lire_ligne(char *fgetsortie, char *sortie)
{
  int i = 0;
  int j = 0;
  while (fgetsortie[i] != ':')
  { // Tant qu'on a pas de :, on continue d'aller plus loin
    i++;
  }
  i++; // Sinon on récupére le :
  i++; // Sinon on récupére l'espace
  while (fgetsortie[i] != '\n' && fgetsortie[i] != '\0')
  { // Tant qu'on n'a pas un retour à la ligne et on a pas un vide, on insert le contenu de c dans instance->truc.
    sortie[j++] = fgetsortie[i];
    i++;
  }
  sortie[j] = '\0'; // A la fin de instance->truc, on rajoute un bout vide sinon il peut déconner avec le reste du tableau pas utilisé dans instance->truc.
}

void read_instance(TSPLIB *instance, FILE *fichier)
{
  int i = 0;
  float x, y;
  char c[50];
  lire_ligne(fgets(c, 50, fichier), instance->name); // On call la fonction lire_ligne: On prend la ligne actuelle de fichier dans c, et puis dans la fonction on retire le début ("NAME:" par exemple) pour ne garder que ce qu'il y a après.
  lire_ligne(fgets(c, 50, fichier), instance->type);
  lire_ligne(fgets(c, 50, fichier), instance->comment);
  lire_ligne(fgets(c, 50, fichier), c);
  instance->dimension = atoi(c); // On convertit le char en int pour instance->dimension.
  lire_ligne(fgets(c, 50, fichier), instance->edge_weight_type);

  fgets(c, 50, fichier); // On saute la ligne NODE_COORD_SECTION

  while (fgets(c, 50, fichier) != NULL && strcmp(c, "EOF"))
  { // Tant que notre nouvelle ligne est pas nulle et différente de "EOF"
    if (sscanf(c, "%d %f %f", &i, &x, &y) == 3)
    { // On match un pattern, ici on match qu'on ait un int séparé d'espace, puis un float séparé d'espace puis un float, c'est un double check pour voir si on est bien sur une ligne du type "1 565.0 575.0" par exemple.
      if (i >= 1 && i <= 100)
      {                                             // On vérifie de ne pas dépasser le tableau, le i est le même que celui utilisé dans sscanf donc il est égal au int tout à gauche de la ligne actuelle.
        instance->node_coord_section[i - 1][0] = x; // Le i commence à un, donc on fait ça pour le mettre correctement dans le tableau.
        instance->node_coord_section[i - 1][1] = y; // Note: On a un décalage de 1 entre berlin52 et notre tableau car berlin52 commence à 1 et finis à 52 tandis qu'on commence à 0 et finis à 51.
        // printf("PREMIER FLOAT, LIGNE: %d %f \n", i, instance->node_coord_section[i-1][0]);
        // printf("SECOND FLOAT, LIGNE: %d %f \n", i, instance->node_coord_section[i-1][1]);
      }
    }
  }
  nb_coord = i; // A la fin pour berlin52 on a donc nb_coord = 52.
}

int compter_nombre_de_fichiers(const char *repertoire)
{
  DIR *dir = opendir(repertoire);
  if (dir == NULL)
  {
    perror("Erreur d'ouverture du répertoire\n");
    return -1;
  }

  int count = 0;
  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL)
  {
    const char *dot = strrchr(entry->d_name, '.'); // si finis pas avec tsp
    if (dot && strcmp(dot, ".tsp") == 0)
    {
      count++;
    }
  }

  closedir(dir);
  return count;
}

void instance_printer(TSPLIB *instance)
{
  printf("LE NOM: %s\n", instance->name);
  printf("LE TYPE: %s\n", instance->type);
  printf("LE COMMENTAIRE: %s\n", instance->comment);
  printf("LA DIMENSION: %d\n", instance->dimension);
  printf("LE EDGE WEIGHT TYPE: %s\n", instance->edge_weight_type);
}

void loop_printer(float tableau[][2], int i, int j, float dist, float dist_totale)
{
  printf("Boucle: %d\n", i + 1);
  printf("Coors actuelles: %f %f \n", tableau[i][0], tableau[i][1]); // Au départ, c'est tableau[0]
  printf("Nouveaux coors: %f %f \n", tableau[j][0], tableau[j][1]);  // La valeur dont la distance est la plus petite de tableau[0].
  printf("Distance: %f \n", dist);
  printf("Distance totale actuelle: %f \n\n", dist_totale);
}

void dist_totale_printer(float tab_dist[], int nb_coord)
{
  float dist_totale = 0;
  for (int i = 0; i <= nb_coord - 1; i++)
  {
    dist_totale += tab_dist[i];
  }
  printf("Dist totale actuelle: %f \n", dist_totale);
}

float dist_euclidienne(float a, float b, float c, float d)
{
  return sqrt(pow((a - c), 2) + pow((b - d), 2));
}

float dist_euclidienne_arrondie(float a, float b, float c, float d)
{
  return round(sqrt(pow((a - c), 2) + pow((b - d), 2)));
}

float dist_manhattan(float a, float b, float c, float d)
{
  return fabsf(a - b) + fabsf(c - d); // fabsf est utilisé pour faire un abs sur un flottant.
}

void tab_de_coords(TSPLIB *instance, float tab_coords[][2], int nb_coord)
{ // "tab_coords[][2]" C'est un tableau de 2 statique donc pour la deuxième case on écrit sa taille.
  for (int i = 0; i <= nb_coord - 1; i++)
  {
    for (int j = 0; j <= 1; j++)
    {
      tab_coords[i][j] = instance->node_coord_section[i][j]; // On viens stocker tous les coordonnées de l'instance dans le tab, on s'arrête une fois qu'on a tout les coordonnées valides (pour berlin52: 52 coordonnées totales).
      // printf("%d %f \n", i, tab_coords[i][j]);
    }
  }
}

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
    // loop_printer(tableau,i,i+1,dist,dist_totale);
  }
  // Dernière boucle: On doit revenir au tout premier element et compter cette distance.
  dist = (predicat(tableau[nb_coord - 1][0], tableau[nb_coord - 1][1], tableau[0][0], tableau[0][1]));
  dist_totale = dist_totale + dist;
  tab_dist[nb_coord - 1] = dist;
  dist_parcourue = dist_totale;
  // loop_printer(tableau,nb_coord-1,0,dist,dist_totale);
}

/*
void inserer_pair(float tableau[][2], int nb_coord, float pair[][2], int position) // pas opti + stack overflow
{
  for (int i = nb_coord - 1; i >= position; i--)
  {
    tableau[i + 2][0] = tableau[i][0];
    tableau[i + 2][1] = tableau[i][1];
  }
  tableau[position][0] = pair[0][0];
  tableau[position][1] = pair[0][1];
  tableau[position + 1][0] = pair[1][0];
  tableau[position + 1][1] = pair[1][1];
}

void or_opt(float tableau[][2], int nb_coord, float (*predicat)(float, float, float, float)) // a revoir, autofilled asf
{
  float current_pair[2][2];
  float current_pair_dist, dist_totale, meilleure_dist;
  int pair_nb = 1;

  current_pair[0][0] = tableau[pair_nb][0];
  current_pair[0][1] = tableau[pair_nb][1];
  current_pair[1][0] = tableau[pair_nb + 1][0];
  current_pair[1][1] = tableau[pair_nb + 1][1]; // on commence par les deux premier elements
  current_pair_dist = predicat(current_pair[0][0], current_pair[0][1], current_pair[1][0], current_pair[1][1]);

  for (size_t j = 0; j < nb_coord - 1; j++)
  {
    for (size_t i = 1; i < nb_coord - 1; i++) // commence a 1 car on touche pas le 0 (départ)
    {
      dist_totale = dist_totale - predicat(tableau[i][0], tableau[i][1], tableau[i + 1][0], tableau[i + 1][1]) + predicat(tableau[i][0], tableau[i][1], current_pair[0][0], current_pair[0][1]) + predicat(current_pair[1][0], current_pair[1][1], tableau[i + 3][0], tableau[i + 3][1]);
      inserer_pair(tableau, nb_coord, current_pair, i + 1);
      dist_totale = dist_totale - predicat(tableau[i][0], tableau[i][1], current_pair[0][0], current_pair[0][1]) - predicat(current_pair[1][0], current_pair[1][1], tableau[i + 3][0], tableau[i + 3][1]) + predicat(tableau[i][0], tableau[i][1], tableau[i + 1][0], tableau[i + 1][1]);
      if (dist_totale < meilleure_dist && dist_totale < dist_parcourue)
      {
        meilleure_dist = dist_totale;
        // sauvegarder la nouvelle solution
      }
      // hypothese initiale:
      //  Echanger avec i+1 et i+2
      //  Calculer la distance totale de manière suivante:
      //  soustraire l'ancienne distance de pair 0 et tab i-1 et pair 1 avec tableau i+3
      //  calculer la pair 1 avec tableau i-1 et pair 2 avec tableau i+3
    }
    pair_nb++;
    current_pair[0][0] = tableau[pair_nb][0];
    current_pair[0][1] = tableau[pair_nb][1];
    current_pair[1][0] = tableau[pair_nb + 1][0];
    current_pair[1][1] = tableau[pair_nb + 1][1];
    current_pair_dist = predicat(current_pair[0][0], current_pair[0][1], current_pair[1][0], current_pair[1][1]);
  }
}

  */

// On passe les indices (positions) de la paire à déplacer, et la position cible n
void inserer_oropt(int pos_a, int pos_b, int n, int nb_coord, float tab[][2])
{
    if (pos_a == n || pos_a < 0 || pos_b >= nb_coord || n < 0 || n >= nb_coord) {
        return; 
    }

    // 1. Save the pair
    float pair_a_x = tab[pos_a][0], pair_a_y = tab[pos_a][1];
    float pair_b_x = tab[pos_b][0], pair_b_y = tab[pos_b][1];

    if (n < pos_a) {
        for (int i = pos_a - 1; i >= n; i--) {
            tab[i + 2][0] = tab[i][0];
            tab[i + 2][1] = tab[i][1];
        }
        tab[n][0]     = pair_a_x;
        tab[n][1]     = pair_a_y;
        tab[n + 1][0] = pair_b_x;
        tab[n + 1][1] = pair_b_y;
    } else if (n > pos_b) {
        for (int i = pos_b + 1; i <= n; i++) {
            tab[i - 2][0] = tab[i][0];
            tab[i - 2][1] = tab[i][1];
        }
        tab[n - 1][0] = pair_a_x;
        tab[n - 1][1] = pair_a_y;
        tab[n][0]     = pair_b_x;
        tab[n][1]     = pair_b_y;
    }
}

float calc_dist_tot(float tab[][2], int nb_coord, float (*predicat)(float, float, float, float))
{
    float dist = 0; // float au lieu de int pour ne pas perdre la précision
    for (int i = 1; i < nb_coord; i++)
    {
        dist += predicat(tab[i - 1][0], tab[i - 1][1], tab[i][0], tab[i][1]);
    }
    return dist;
}

void or_opt(float tableau[][2], int nb_coord, float (*predicat)(float, float, float, float))
{
    float dist, optimal_dist = 0, tableau_optimal[nb_coord][2];
    int position_pair = 1; // 1 car on ne touche jamais au point de départ
    int pos_a, pos_b;      // Les deux positions qui remplacent current_pair

    dist = calc_dist_tot(tableau, nb_coord, predicat);
    optimal_dist = dist;

    // Le tableau optimal est le tableau par défaut au début
    for (int i = 0; i < nb_coord; i++)
    {
        tableau_optimal[i][0] = tableau[i][0];
        tableau_optimal[i][1] = tableau[i][1]; 
    }

    // on procède aux insertions des paires de la façon suivante:
     
    for (int i = 0; i < nb_coord / 2; i++)
    {
        //on utilise les indices de la pair
        pos_a = position_pair;
        pos_b = position_pair + 1;

        for (int j = 0; j < nb_coord - 2; j++)
        {
           //INSERER LA PAIRE A LA POSITION J
            inserer_oropt(pos_a, pos_b, j, nb_coord, tableau);

            if ((dist = calc_dist_tot(tableau, nb_coord, predicat)) < optimal_dist)
            {
                optimal_dist = dist;
                for (int k = 0; k < nb_coord; k++) // 
                {
                    tableau_optimal[k][0] = tableau[k][0];
                    tableau_optimal[k][1] = tableau[k][1];
                }
            }
            
            //REMETTRE TABLEAU A 0
        }
        position_pair++;
    }
}

/*Voici comment on va faire le two opt:
On possède 4 coordonnées avec ce chemin là: "tab[a] -> tab[b] -> ...(D'autre coordonnées possibles) -> c -> d"
Si quand on swap b et c (Et qu'on inverse l'ordre des coordonnées entre les deux s'il y en a)
et qu'on trouve la somme des distances "a -> c + b -> d" inférieur à: "a -> b + c -> d" alors on garde cette configuration.
On répéte ce procédé jusqu'à qu'aucun changement ne soit possible.*/

void two_opt(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float))
{
  float temp = 0;
  float a, b, c, d = 0; // Ici on va sauvegarder les distances.
  int x, y = 0;
  int k, l = 0;
  int verif1 = 0;
  int verif2 = 1;
  while (verif1 || verif2)
  {
    verif2 = 0;
    for (int i = 0; i <= nb_coord - 1; i++)
    { // Au départ, on a: a = tab[0] et b = tab[1].
      if (i == nb_coord - 1)
      {        // Si on est à la fin du tableau, alors a n'aura aucun problème mais b devra être égal à tab[0], pareil pour c et d.
        x = 0; // On sauvegarde déjà une valeur de x pour le swap plus tard, sinon on devrait refaire des conditions if similaire ce qui est inutile.
      }
      else
      {
        x = i + 1;
      }

      for (int j = 0; j <= nb_coord - 1; j++)
      {
        while ((j >= i - 1) && (j <= i + 1))
        { // Tant que j est au alentours de i, on l'augmente car on veut éviter d'avoir les même valeurs de i et de j.
          j++;
        }
        if (j == nb_coord - 1)
        {
          y = 0;
        }
        else
        {
          y = j + 1;
        }
        a = tab_dist[i];                                                          // Distance entre a et b.
        b = predicat(tableau[i][0], tableau[i][1], tableau[j][0], tableau[j][1]); // Distance entre a et c.
        c = tab_dist[j];                                                          // Distance entre c et d.
        d = predicat(tableau[x][0], tableau[x][1], tableau[y][0], tableau[y][1]); // Distance entre b et d.

        if ((b + d) < (a + c))
        { // Si on remplie bel et bien la condition du two-opt
          // printf("b+d:%f\n", b+d);
          // printf("a+c:%f\n", a+c);
          temp = tableau[x][0]; // Dans le tableau, on swap b et c
          tableau[x][0] = tableau[j][0];
          tableau[j][0] = temp;

          temp = tableau[x][1];
          tableau[x][1] = tableau[j][1];
          tableau[j][1] = temp;

          tab_dist[i] = b; // On oublie pas d'aussi changer les valeurs de distance.
          tab_dist[j] = d;

          if (!(i + 2 == j || ((i == nb_coord - 1) && (j == 1)) || ((i == nb_coord - 2) && (j == 0))))
          { // S'il existe bel et bien des valeurs entre c et b, on fait attention à ce qu'il y a bien des valeurs quand i est à la limite du tableau.
            if (i == nb_coord - 2)
              (k = 0); // k doit commencer à i+2, c'est-à-dire la première valeur entre c et b, mais si on est à la fin du tab, il faut faire attention à ne pas dépasser.
            else
            {
              if (i == nb_coord - 1)
                (k = 1);
              else
              {
                k = i + 2; // Sinon tout est ok.
              }
            }

            if (j == 0)
              (l = nb_coord - 1); // Même chose inversée pour l, il commence à j-1, la dernière valeur entre c et b.
            else
            {
              l = j - 1;
            }
            while ((k != l) && (k + 1 != l) && (k - 1 != l) && ((k == nb_coord - 1) && (l == 0)) && ((k == 0) && (l == nb_coord - 1)))
            { // On swap toutes les valeurs entre b et c, on s'arrête quand k et l sont adjascents ou égaux (Dans ce cas le swap est fini).
              printf("Valeur de k: %d\n, Valeur de l: %d\n", k, l);
              temp = tableau[k][0];
              tableau[k][0] = tableau[l][0];
              tableau[l][0] = temp;

              temp = tableau[k][1];
              tableau[k][1] = tableau[l][1];
              tableau[l][1] = temp;

              temp = tab_dist[k];
              tab_dist[k] = tab_dist[l];
              tab_dist[l] = temp;
              if (k == nb_coord - 1)
                (k = 0);
              else
              {
                k++;
              }
              if (l == 0)
                (l = nb_coord - 1);
              else
              {
                l--; // Note: On aurait pu remplacer l par j-1 mais le problème c'est qu'en baissant j on cause des problèmes sur la deuxième boucle for plus haut.
              }
            }
          }
          verif1 = 1;
          dist_totale_printer(tab_dist, nb_coord);
        }
        else
        {
          (verif1 = 0);
          // printf("Aucune solution two-opt trouvée pour cette boucle.\n");
        }
      }
    }
    //  printf("Testodest\n");
  }
}