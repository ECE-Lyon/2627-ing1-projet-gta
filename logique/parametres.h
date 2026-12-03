/*
 * parametres.h — Les constantes générales du jeu.
 * Utilisé à la fois par la logique et par le moteur.
 */
#ifndef PARAMETRES_H
#define PARAMETRES_H

/* ---------- Votre univers (voir UNIVERS.md) ---------- */
#define NOM_DU_JEU     "Vice Circuit"
#define SLOGAN_DU_JEU  "Le courant passe… ou pas."

/* ---------- Fenêtre ---------- */
#define LARGEUR_FENETRE     1280    /* en pixels */
#define HAUTEUR_FENETRE     720     /* en pixels */
#define IMAGES_PAR_SECONDE  60      /* la logique est mise à jour 60 fois par seconde */

/* ---------- Carte ---------- */
#define TAILLE_CASE  64             /* côté d'une case, en pixels : une voie de circulation fait une case de large */
#define NB_LIGNES    220            /* hauteur de la carte, en cases (Lyon, du nord au sud ; une case ≈ 30 m) */
#define NB_COLONNES  240            /* largeur de la carte, en cases (Lyon, d'ouest en est) */

#define LARGEUR_MONDE (NB_COLONNES * TAILLE_CASE)   /* largeur de la carte, en pixels */
#define HAUTEUR_MONDE (NB_LIGNES * TAILLE_CASE)     /* hauteur de la carte, en pixels */

/* ---------- Caméra (provisoire : explorer la ville avant d'avoir un héros) ---------- */
#define VITESSE_CAMERA   6.0f       /* en pixels par image */
#define ROTATION_CAMERA  0.04f      /* en radians par image */
#define LIGNE_DEPART     110         /* case de départ (devant le campus ECE ; écrit par assets/carte/generer_carte.py) */
#define COLONNE_DEPART   134

#endif
