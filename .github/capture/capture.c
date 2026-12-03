/*
 * capture.c — Outil enseignant : promène la caméra dans Lyon sans clavier et enregistre des captures d'écran.
 * Utilisé par le workflow « Captures d'écran » (Linux, écran virtuel). Ne fait pas partie du jeu.
 */
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include "jeu.h"
#include "affichage.h"

static void enregistrer(Jeu *pJeu, const char *nom) {
    char chemin[100];
    snprintf(chemin, sizeof chemin, "captures/%s.png", nom);
    if (!al_save_bitmap(chemin, al_get_backbuffer(pJeu->fenetre))) {
        fprintf(stderr, "échec de l'enregistrement de %s\n", chemin);
    } else {
        printf("capture : %s\n", chemin);
    }
    al_flip_display();
}

/* Place la caméra au centre de la case (ligne, colonne), tournée vers angle, et capture. */
static void voir(Jeu *pJeu, const char *nom, int ligne, int colonne, float angle) {
    pJeu->partie->cameraX = colonne * TAILLE_CASE + TAILLE_CASE / 2.0f;
    pJeu->partie->cameraY = ligne * TAILLE_CASE + TAILLE_CASE / 2.0f;
    pJeu->partie->cameraAngle = angle;
    dessinerScene(pJeu);
    enregistrer(pJeu, nom);
}

int main(void) {
    Jeu jeu;
    float nord = -1.5708f, est = 0, sud = 1.5708f, ouest = 3.1416f;

    initialiserJeu(&jeu);
    jeu.partie = malloc(sizeof(Partie));
    initialiserPartie(jeu.partie);

    voir(&jeu, "1-depart-campus-ece", LIGNE_DEPART, COLONNE_DEPART, nord);
    voir(&jeu, "2-bellecour", 103, 92, nord);
    voir(&jeu, "3-fourviere", 88, 56, est);
    voir(&jeu, "4-vieux-lyon-saone", 100, 74, nord);
    voir(&jeu, "5-part-dieu", 90, 186, ouest);
    voir(&jeu, "6-tete-d-or", 30, 170, nord);
    voir(&jeu, "7-confluence", 192, 92, sud);
    voir(&jeu, "8-pont-du-rhone", 108, 112, est);
    dessinerEcranPause(&jeu);
    enregistrer(&jeu, "9-plan-de-lyon");

    libererMemoireJeu(&jeu);
    return 0;
}
