#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "menuPrincipal.h"
#include "boucleDePartie.h"

void menuPrincipal(Jeu *const pJeu) {
    ALLEGRO_EVENT event;
    bool fin = false;

    while (!fin) {
        al_wait_for_event(pJeu->fifo, &event);   /* attend le prochain événement */
        switch (event.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:     /* clic sur la croix de la fenêtre */
                fin = true;
                break;
            case ALLEGRO_EVENT_KEY_DOWN:          /* une touche vient d'être enfoncée */
                fin = toucheEnfonceeDansMenuPrincipal(pJeu, event.keyboard.keycode);
                break;
            case ALLEGRO_EVENT_TIMER:             /* tic du minuteur : on redessine */
                dessinerMenuPrincipal(pJeu);
                break;
            default:
                break;
        }
    }
}

bool toucheEnfonceeDansMenuPrincipal(Jeu *const pJeu, int const keycode) {
    switch (keycode) {
        case ALLEGRO_KEY_1:
        case ALLEGRO_KEY_PAD_1:
            return nouvellePartie(pJeu);         /* true si la fenêtre a été fermée pendant la partie */
        case ALLEGRO_KEY_2:
        case ALLEGRO_KEY_PAD_2:
            if (pJeu->partie != NULL) {
                return jouerPartie(pJeu);
            }
            return false;
        case ALLEGRO_KEY_ESCAPE:
            return true;
        default:
            return false;
    }
}

void dessinerMenuPrincipal(Jeu *const pJeu) {
    float centreX = LARGEUR_FENETRE / 2.0f;
    int hauteurLigne = al_get_font_line_height(pJeu->policeTexte);
    float y = 380;

    al_clear_to_color(al_map_rgb(25, 30, 45));   /* fond bleu nuit */
    al_draw_text(pJeu->policeTitre, al_map_rgb(255, 170, 40), centreX, 160, ALLEGRO_ALIGN_CENTRE, NOM_DU_JEU);
    al_draw_text(pJeu->policeTexte, al_map_rgb(200, 200, 210), centreX, 260, ALLEGRO_ALIGN_CENTRE, SLOGAN_DU_JEU);

    al_draw_text(pJeu->policeTexte, al_map_rgb(255, 255, 255), centreX, y, ALLEGRO_ALIGN_CENTRE, "1 : Nouvelle partie");
    y += 1.5f * hauteurLigne;
    if (pJeu->partie != NULL) {
        al_draw_text(pJeu->policeTexte, al_map_rgb(255, 255, 255), centreX, y, ALLEGRO_ALIGN_CENTRE,
                     "2 : Reprendre la partie");
        y += 1.5f * hauteurLigne;
    }
    al_draw_text(pJeu->policeTexte, al_map_rgb(255, 255, 255), centreX, y, ALLEGRO_ALIGN_CENTRE, "Échap : Quitter");

    al_flip_display();   /* affiche à l'écran tout ce qui vient d'être dessiné */
}
