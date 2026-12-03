/*
 * carte.h — La carte de la ville : une grille de NB_LIGNES x NB_COLONNES cases.
 *
 * Chaque case contient un code (CASE_ROUTE, CASE_BATIMENT...).
 * La case de la ligne l et de la colonne c se trouve dans carte.cases[l][c].
 * Elle occupe à l'écran le carré de TAILLE_CASE pixels dont le coin haut-gauche
 * est le pixel (c * TAILLE_CASE, l * TAILLE_CASE) du monde.
 */
#ifndef CARTE_H
#define CARTE_H

#include "parametres.h"

/* ---------- Les types de case ---------- */
#define CASE_INCONNUE  (-1)   /* symbole non reconnu dans le plan : c'est une erreur */
#define CASE_ROUTE       0    /* symbole '.' */
#define CASE_TROTTOIR    1    /* symbole ':' */
#define CASE_BATIMENT    2    /* symbole '#' */
#define CASE_HERBE       3    /* symbole ',' */
#define CASE_ARBRE       4    /* symbole 'T' */
#define CASE_EAU         5    /* symbole '~' */
#define CASE_PARKING     6    /* symbole 'P' */
#define CASE_CABINE      7    /* symbole 'C' : cabine téléphonique (servira aux missions) */
#define CASE_GARAGE      8    /* symbole 'G' : garage de peinture (servira quand on est recherché) */
#define CASE_RECELEUR    9    /* symbole 'R' : garage du receleur (servira aux missions) */
#define CASE_PLACE      10    /* symbole '=' : une grande place (Bellecour, les Terreaux...) */
#define CASE_RAIL       11    /* symbole '|' : voies ferrées des gares */

typedef struct {
    /* short : un entier plus petit qu'un int (2 octets au lieu de 4). La carte de Lyon compte
     * 220 x 240 = 52 800 cases : cela économise de la mémoire, et un short suffit pour un type de case. */
    short cases[NB_LIGNES][NB_COLONNES];
} Carte;

/* Renvoie le type de case (CASE_...) correspondant à un symbole du plan,
 * ou CASE_INCONNUE si le symbole n'existe pas. */
int convertirSymbole(char symbole);

/* Remplit la carte à partir du plan de la ville écrit dans carte.c. */
void chargerCarte(Carte *pCarte);

#endif
