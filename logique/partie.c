/*
 * partie.c — Les règles du jeu.
 */
#include <math.h>
#include "partie.h"

/* M_PI (le nombre pi) n'est pas toujours défini en C99 strict : on le définit nous-mêmes si besoin. */
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void initialiserPartie(Partie *pPartie) {
    chargerCarte(&pPartie->carte);
    pPartie->cameraX = COLONNE_DEPART * TAILLE_CASE + TAILLE_CASE / 2;   /* au centre de la case de départ */
    pPartie->cameraY = LIGNE_DEPART * TAILLE_CASE + TAILLE_CASE / 2;
    pPartie->cameraAngle = (float) (-M_PI / 2);   /* -PI/2 : on regarde vers le nord (l'axe y descend) */
    pPartie->nbImages = 0;
}

void mettreAJourPartie(Partie *pPartie, const Entrees *pEntrees) {
    pPartie->nbImages++;

    /* PROVISOIRE (jusqu'au bloc B) : la caméra se pilote comme un drone pour explorer la ville.
     * ← et → la font tourner (la ville tourne à l'écran), ↑ et ↓ la font avancer ou reculer
     * dans la direction où elle regarde : cos pour x, sin pour y.
     * Remarquez qu'on traverse les bâtiments et qu'on peut sortir de la carte...
     * Au bloc B, la caméra suivra le héros, qui, lui, ne traverse pas les murs. */
    if (pEntrees->gauche) {
        pPartie->cameraAngle -= ROTATION_CAMERA;
    }
    if (pEntrees->droite) {
        pPartie->cameraAngle += ROTATION_CAMERA;
    }
    if (pEntrees->haut) {
        pPartie->cameraX += cosf(pPartie->cameraAngle) * VITESSE_CAMERA;
        pPartie->cameraY += sinf(pPartie->cameraAngle) * VITESSE_CAMERA;
    }
    if (pEntrees->bas) {
        pPartie->cameraX -= cosf(pPartie->cameraAngle) * VITESSE_CAMERA;
        pPartie->cameraY -= sinf(pPartie->cameraAngle) * VITESSE_CAMERA;
    }
}

int secondesEcoulees(const Partie *pPartie) {
    return pPartie->nbImages / IMAGES_PAR_SECONDE;   /* division entière : on ne garde que les secondes complètes */
}
