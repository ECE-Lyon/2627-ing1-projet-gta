/*
 * partie.h — Toutes les données d'une partie en cours, et les règles du jeu.
 *
 * C'est le cœur de VOTRE code : cette structure s'enrichira à chaque bloc
 * (joueur, véhicules, trafic, missions, police...).
 * Rappel : la logique n'inclut jamais Allegro.
 */
#ifndef PARTIE_H
#define PARTIE_H

#include "parametres.h"
#include "entrees.h"
#include "carte.h"

typedef struct {
    Carte carte;        /* la ville */
    float cameraX;      /* point de la ville que regarde la caméra (en pixels du monde) */
    float cameraY;
    float cameraAngle;  /* direction (en radians) qui s'affiche vers le HAUT de l'écran : la ville tourne autour */
    int nbImages;       /* nombre de mises à jour depuis le début de la partie */
} Partie;

/* Prépare une nouvelle partie : charge la carte, place la caméra, remet le temps à zéro. */
void initialiserPartie(Partie *pPartie);

/* Fait avancer la partie d'UNE image (1/IMAGES_PAR_SECONDE seconde),
 * en fonction des touches appuyées. Appelée 60 fois par seconde par le moteur. */
void mettreAJourPartie(Partie *pPartie, const Entrees *pEntrees);

/* Renvoie le nombre de secondes écoulées depuis le début de la partie. */
int secondesEcoulees(const Partie *pPartie);

#endif
