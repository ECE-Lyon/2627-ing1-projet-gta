#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include "boucleDePartie.h"
#include "affichage.h"

/* Met toutes les touches à "non appuyée". */
static void reinitialiserEntrees(Entrees *pEntrees) {
    pEntrees->haut = 0;
    pEntrees->bas = 0;
    pEntrees->gauche = 0;
    pEntrees->droite = 0;
    pEntrees->action = 0;
}

/* Traduit une touche Allegro (keycode) en champ de la structure Entrees.
 * enfoncee vaut 1 si la touche vient d'être enfoncée, 0 si elle vient d'être relâchée. */
static void changerEtatTouche(Entrees *pEntrees, int keycode, int enfoncee) {
    switch (keycode) {
        case ALLEGRO_KEY_UP:    pEntrees->haut = enfoncee;   break;
        case ALLEGRO_KEY_DOWN:  pEntrees->bas = enfoncee;    break;
        case ALLEGRO_KEY_LEFT:  pEntrees->gauche = enfoncee; break;
        case ALLEGRO_KEY_RIGHT: pEntrees->droite = enfoncee; break;
        case ALLEGRO_KEY_E:
            if (enfoncee) {
                pEntrees->action = 1;   /* remis à 0 après UNE mise à jour (voir jouerPartie) */
            }
            break;
        default:
            break;
    }
}

bool nouvellePartie(Jeu *const pJeu) {
    free(pJeu->partie);   /* on oublie l'ancienne partie, s'il y en avait une */
    pJeu->partie = malloc(sizeof(Partie));
    if (pJeu->partie == NULL) {
        fprintf(stderr, "ERREUR : memoire insuffisante pour creer la partie.\n");
        exit(EXIT_FAILURE);
    }
    initialiserPartie(pJeu->partie);   /* VOTRE logique (logique/partie.c) */
    return jouerPartie(pJeu);
}

bool jouerPartie(Jeu *const pJeu) {
    ALLEGRO_EVENT event;

    reinitialiserEntrees(&pJeu->entrees);
    while (true) {
        al_wait_for_event(pJeu->fifo, &event);   /* attend le prochain événement */
        switch (event.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                return true;

            case ALLEGRO_EVENT_KEY_DOWN:
                if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                    return false;                        /* retour au menu principal */
                }
                if (event.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                    if (mettreEnPause(pJeu)) {
                        return true;                     /* fenêtre fermée pendant la pause */
                    }
                    reinitialiserEntrees(&pJeu->entrees); /* des touches ont pu être relâchées pendant la pause */
                    break;
                }
                changerEtatTouche(&pJeu->entrees, event.keyboard.keycode, 1);
                break;

            case ALLEGRO_EVENT_KEY_UP:
                changerEtatTouche(&pJeu->entrees, event.keyboard.keycode, 0);
                break;

            case ALLEGRO_EVENT_TIMER:
                /* 1. La logique avance d'une image (VOTRE code, logique/partie.c). */
                mettreAJourPartie(pJeu->partie, &pJeu->entrees);
                pJeu->entrees.action = 0;   /* E ne doit compter qu'une seule fois */

                /* 2. On ne dessine que si aucun autre événement n'attend : si l'ordinateur est lent,
                 *    on saute des affichages, mais la logique garde le bon rythme. */
                if (al_is_event_queue_empty(pJeu->fifo)) {
                    dessinerPartie(pJeu);
                }
                break;

            default:
                break;
        }
    }
}
