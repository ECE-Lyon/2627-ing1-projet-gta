/*
 * affichage.c — Tout ce qui se dessine pendant la partie.
 *
 * LA CAMÉRA TOURNE : ce qui est devant (la direction pPartie->cameraAngle) s'affiche toujours vers le haut
 * de l'écran, c'est la ville qui tourne. On dessine la ville « à plat », en pixels du monde, à travers une
 * TRANSFORMATION Allegro qui, pour chaque point dessiné :
 *   1. le décale pour que la caméra soit à l'origine (0, 0) ;
 *   2. le fait tourner de -(angle de la caméra) - PI/2 : la direction regardée pointe alors vers le haut ;
 *   3. le place à l'écran autour du point ANCRE (un peu sous le centre, pour mieux voir devant).
 * L'affichage à l'écran (HUD : textes, mini-carte), lui, se dessine sans transformation, directement en pixels de l'écran.
 */
#include <math.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "affichage.h"
#include "lieux.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define ANCRE_X           (LARGEUR_FENETRE / 2.0f)   /* point de l'écran où se trouve la caméra */
#define ANCRE_Y           (HAUTEUR_FENETRE * 0.62f)
#define RAYON_VISIBLE     13                         /* en cases : au-delà, rien n'est visible à l'écran */
#define ECHELLE_MINI      2.5f                       /* pixels de la mini-carte par case */
#define RAYON_MINI        36                         /* la mini-carte montre 2 x 36 cases autour de la caméra */
#define DISTANCE_NOM      9                          /* en cases : on affiche le nom d'un monument proche */

/* ======================================================================
 * Outils internes
 * ====================================================================== */

/* Type de la case (ligne, colonne), ou CASE_INCONNUE si elle est hors de la carte. */
static int typeCase(const Carte *pCarte, int ligne, int colonne) {
    if (ligne < 0 || ligne >= NB_LIGNES || colonne < 0 || colonne >= NB_COLONNES) {
        return CASE_INCONNUE;
    }
    return pCarte->cases[ligne][colonne];
}

static int estRoute(const Carte *pCarte, int ligne, int colonne) {
    return typeCase(pCarte, ligne, colonne) == CASE_ROUTE;
}

/* Les cases « de trottoir » : on y pose une bordure côté route. */
static int estTrottoir(int type) {
    return type == CASE_TROTTOIR || type == CASE_CABINE || type == CASE_GARAGE || type == CASE_RECELEUR;
}

/* Nombre de cases de route alignées avec (ligne, colonne), dans un sens (dl, dc) ET dans l'autre. */
static int longueurRoute(const Carte *pCarte, int ligne, int colonne, int dl, int dc) {
    int n = 1, k;

    for (k = 1; k <= 3 && estRoute(pCarte, ligne + k * dl, colonne + k * dc); k++) {
        n++;
    }
    for (k = 1; k <= 3 && estRoute(pCarte, ligne - k * dl, colonne - k * dc); k++) {
        n++;
    }
    return n;
}

/* Un carrefour : de la route sur plus de 2 cases dans les deux directions (les routes font 2 cases de large). */
static int estCarrefour(const Carte *pCarte, int ligne, int colonne) {
    return estRoute(pCarte, ligne, colonne)
           && longueurRoute(pCarte, ligne, colonne, 1, 0) > 2 && longueurRoute(pCarte, ligne, colonne, 0, 1) > 2;
}

/* Les bâtiments sont découpés en blocs de 4 x 4 cases : chaque bloc reçoit un des toits. */
static int numeroBloc(int ligne, int colonne) {
    return ((ligne + 1) / 4) * 31 + ((colonne + 1) / 4) * 17;
}

/* Dessine une bande (bordure, parapet, ombre) le long d'un bord de la case dont le coin haut-gauche est (x, y).
 * cote : 0 = haut, 1 = droite, 2 = bas, 3 = gauche. La bande est dessinée à l'intérieur de la case. */
static void bandeLeLongDuBord(ALLEGRO_BITMAP *bande, float x, float y, int cote) {
    float demiLargeur = al_get_bitmap_width(bande) / 2.0f;    /* centre de l'image : le point autour duquel elle tourne */
    float demiHauteur = al_get_bitmap_height(bande) / 2.0f;
    float milieu = TAILLE_CASE / 2.0f;

    switch (cote) {
        case 0:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + milieu, y + demiHauteur, 0, 0); break;
        case 1:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + TAILLE_CASE - demiHauteur, y + milieu, (float) (M_PI / 2), 0); break;
        case 2:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + milieu, y + TAILLE_CASE - demiHauteur, (float) M_PI, 0); break;
        default: al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + demiHauteur, y + milieu, (float) (-M_PI / 2), 0); break;
    }
}

/* La transformation « caméra » : des pixels du monde aux pixels de l'écran. */
static void transformationCamera(const Partie *pPartie, ALLEGRO_TRANSFORM *pCamera) {
    al_identity_transform(pCamera);                                               /* transformation « qui ne fait rien » */
    al_translate_transform(pCamera, -pPartie->cameraX, -pPartie->cameraY);         /* 1. la caméra à l'origine */
    al_rotate_transform(pCamera, -pPartie->cameraAngle - (float) (M_PI / 2));      /* 2. ce qui est devant, vers le haut */
    al_translate_transform(pCamera, ANCRE_X, ANCRE_Y);                             /* 3. à sa place à l'écran */
}

/* ======================================================================
 * La ville (en pixels du monde : la transformation de la caméra est active)
 * ====================================================================== */

/* Première passe : le sol de la case dont le coin haut-gauche est (x, y). */
static void dessinerSol(const Sprites *pS, const Carte *pCarte, int l, int c, float x, float y) {
    switch (typeCase(pCarte, l, c)) {
        case CASE_ROUTE:    al_draw_bitmap(pS->route, x, y, 0); break;      /* dessine l'image, coin haut-gauche en (x, y) */
        case CASE_PARKING:  al_draw_bitmap(pS->parking, x, y, 0); break;
        case CASE_HERBE:
        case CASE_ARBRE:    al_draw_bitmap(pS->herbe, x, y, 0); break;      /* l'arbre sera posé par-dessus */
        case CASE_EAU:      al_draw_bitmap(pS->eau, x, y, 0); break;
        case CASE_PLACE:    al_draw_bitmap(pS->place, x, y, 0); break;
        case CASE_RAIL:     al_draw_bitmap(pS->rail, x, y, 0); break;
        case CASE_TROTTOIR:
        case CASE_CABINE:
        case CASE_GARAGE:
        case CASE_RECELEUR: al_draw_bitmap(pS->trottoir, x, y, 0); break;   /* cabine et garages : posés par-dessus */
        case CASE_BATIMENT:
            /* Un toit fait 4 x 4 cases : on n'en dessine que le morceau de 64 x 64 qui correspond à cette case. */
            al_draw_bitmap_region(pS->toits[numeroBloc(l, c) % NB_TOITS], ((c + 1) % 4) * TAILLE_CASE,
                                  ((l + 1) % 4) * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE, x, y, 0);
            break;
        default:   /* CASE_INCONNUE : une erreur dans le plan, en rose bien visible */
            al_draw_filled_rectangle(x, y, x + TAILLE_CASE, y + TAILLE_CASE, al_map_rgb(255, 0, 255));
            break;
    }
}

/* Deuxième passe : ce qui se pose sur le sol (marquages, parapets des ponts, bordures, ombres, cabines). */
static void dessinerDecor(const Sprites *pS, const Carte *pCarte, int l, int c, float x, float y) {
    int type = typeCase(pCarte, l, c);
    int dl[4] = { -1, 0, 1, 0 };   /* voisins : haut, droite, bas, gauche */
    int dc[4] = { 0, 1, 0, -1 };
    int cote, horizontale;

    if (type == CASE_ROUTE) {
        for (cote = 0; cote < 4; cote++) {   /* un pont : un parapet le long de l'eau */
            if (typeCase(pCarte, l + dl[cote], c + dc[cote]) == CASE_EAU) {
                bandeLeLongDuBord(pS->bordure, x, y, cote);
            }
        }
        if (estCarrefour(pCarte, l, c)) {
            return;
        }
        /* Passage piéton sur les cases qui touchent un carrefour. Ses bandes sont parallèles à la route. */
        horizontale = longueurRoute(pCarte, l, c, 0, 1) > 2;
        if ((horizontale && (estCarrefour(pCarte, l, c - 1) || estCarrefour(pCarte, l, c + 1)))
            || (!horizontale && (estCarrefour(pCarte, l - 1, c) || estCarrefour(pCarte, l + 1, c)))) {
            al_draw_rotated_bitmap(pS->passage, TAILLE_CASE / 2.0f, TAILLE_CASE / 2.0f, x + TAILLE_CASE / 2.0f,
                                   y + TAILLE_CASE / 2.0f, horizontale ? 0 : (float) (M_PI / 2), 0);
            return;
        }
        /* Ligne discontinue au milieu des routes de 2 cases (dessinée sur le bord commun des deux voies) */
        if (horizontale && estRoute(pCarte, l + 1, c) && !estRoute(pCarte, l - 1, c)) {
            al_draw_rotated_bitmap(pS->tirets, TAILLE_CASE / 2.0f, 4, x + TAILLE_CASE / 2.0f, y + TAILLE_CASE, 0, 0);
        }
        if (!horizontale && estRoute(pCarte, l, c + 1) && !estRoute(pCarte, l, c - 1)) {
            al_draw_rotated_bitmap(pS->tirets, TAILLE_CASE / 2.0f, 4, x + TAILLE_CASE, y + TAILLE_CASE / 2.0f, (float) (M_PI / 2), 0);
        }
        return;
    }
    if (type == CASE_BATIMENT || type == CASE_EAU || type == CASE_RAIL) {
        return;
    }
    for (cote = 0; cote < 4; cote++) {
        /* Bordure de trottoir côté route */
        if (estTrottoir(type) && estRoute(pCarte, l + dl[cote], c + dc[cote])) {
            bandeLeLongDuBord(pS->bordure, x, y, cote);
        }
        /* Ombre d'un bâtiment voisin, au nord ou à l'ouest (le soleil est au nord-ouest) */
        if ((cote == 0 || cote == 3) && typeCase(pCarte, l + dl[cote], c + dc[cote]) == CASE_BATIMENT) {
            bandeLeLongDuBord(pS->ombreBord, x, y, cote);
        }
    }
    switch (type) {
        case CASE_CABINE:   al_draw_bitmap(pS->cabine, x, y, 0); break;
        case CASE_GARAGE:   al_draw_bitmap(pS->garage, x, y, 0); break;
        case CASE_RECELEUR: al_draw_bitmap(pS->receleur, x, y, 0); break;
        default:            break;
    }
}

/* On ne dessine que les cases proches de la caméra (pas les 52 800 cases de Lyon à chaque image). */
static void dessinerVille(const Sprites *pS, const Partie *pPartie) {
    int ligneCamera = (int) floorf(pPartie->cameraY / TAILLE_CASE);
    int colonneCamera = (int) floorf(pPartie->cameraX / TAILLE_CASE);
    int ligneDebut = ligneCamera - RAYON_VISIBLE, ligneFin = ligneCamera + RAYON_VISIBLE;
    int colonneDebut = colonneCamera - RAYON_VISIBLE, colonneFin = colonneCamera + RAYON_VISIBLE;
    int l, c, i;
    const Monument *pM;

    if (ligneDebut < 0) ligneDebut = 0;
    if (colonneDebut < 0) colonneDebut = 0;
    if (ligneFin > NB_LIGNES - 1) ligneFin = NB_LIGNES - 1;
    if (colonneFin > NB_COLONNES - 1) colonneFin = NB_COLONNES - 1;

    al_hold_bitmap_drawing(true);   /* regroupe les dessins d'images : beaucoup plus rapide pour des centaines de cases */
    for (l = ligneDebut; l <= ligneFin; l++) {
        for (c = colonneDebut; c <= colonneFin; c++) {
            dessinerSol(pS, &pPartie->carte, l, c, (float) (c * TAILLE_CASE), (float) (l * TAILLE_CASE));
        }
    }
    for (l = ligneDebut; l <= ligneFin; l++) {
        for (c = colonneDebut; c <= colonneFin; c++) {
            dessinerDecor(pS, &pPartie->carte, l, c, (float) (c * TAILLE_CASE), (float) (l * TAILLE_CASE));
        }
    }
    for (i = 0; i < NB_MONUMENTS; i++) {   /* les monuments, posés sur leurs cases de bâtiment */
        pM = monument(i);
        if (pM->ligne + pM->hauteur >= ligneDebut && pM->ligne <= ligneFin
            && pM->colonne + pM->largeur >= colonneDebut && pM->colonne <= colonneFin) {
            al_draw_bitmap(pS->monuments[i], (float) (pM->colonne * TAILLE_CASE), (float) (pM->ligne * TAILLE_CASE), 0);
        }
    }
    for (l = ligneDebut; l <= ligneFin; l++) {   /* les arbres (128 x 128) débordent sur les voisines : en dernier */
        for (c = colonneDebut; c <= colonneFin; c++) {
            if (typeCase(&pPartie->carte, l, c) == CASE_ARBRE) {
                al_draw_bitmap(pS->arbre, c * TAILLE_CASE + TAILLE_CASE / 2.0f - 64, l * TAILLE_CASE + TAILLE_CASE / 2.0f - 64, 0);
            }
        }
    }
    al_hold_bitmap_drawing(false);
}

/* Le nom des monuments proches, écrit à l'endroit (sans rotation) au-dessus de chacun. */
static void dessinerNomsDesMonuments(Jeu *pJeu, const ALLEGRO_TRANSFORM *pCamera) {
    const Partie *pPartie = pJeu->partie;
    float x, y;
    int i;
    const Monument *pM;

    for (i = 0; i < NB_MONUMENTS; i++) {
        pM = monument(i);
        x = (pM->colonne + pM->largeur / 2.0f) * TAILLE_CASE;   /* le centre du monument, en pixels du monde */
        y = (pM->ligne + pM->hauteur / 2.0f) * TAILLE_CASE;
        if (fabsf(x - pPartie->cameraX) < DISTANCE_NOM * TAILLE_CASE && fabsf(y - pPartie->cameraY) < DISTANCE_NOM * TAILLE_CASE) {
            al_transform_coordinates(pCamera, &x, &y);              /* position de ce point à l'écran */
            al_draw_text(pJeu->policeTexte, al_map_rgb(0, 0, 0), x + 2, y + 2, ALLEGRO_ALIGN_CENTRE, pM->nom);   /* ombre */
            al_draw_text(pJeu->policeTexte, al_map_rgb(255, 245, 210), x, y, ALLEGRO_ALIGN_CENTRE, pM->nom);
        }
    }
}

/* ======================================================================
 * Mini-carte et HUD (en pixels de l'écran, sans transformation)
 * ====================================================================== */

/* Un petit triangle qui montre la position et la direction de la caméra sur une carte. */
static void dessinerMarqueur(float x, float y, float angle, float taille) {
    al_draw_filled_triangle(x + cosf(angle) * taille, y + sinf(angle) * taille,
                            x + cosf(angle + 2.5f) * taille * 0.7f, y + sinf(angle + 2.5f) * taille * 0.7f,
                            x + cosf(angle - 2.5f) * taille * 0.7f, y + sinf(angle - 2.5f) * taille * 0.7f,
                            al_map_rgb(255, 255, 255));
}

/* La mini-carte, en bas à droite : un morceau du plan de Lyon autour de la caméra, toujours orienté au nord. */
static void dessinerMiniCarte(Jeu *pJeu) {
    const Partie *pPartie = pJeu->partie;
    float cote = 2 * RAYON_MINI * ECHELLE_MINI;                  /* côté de la mini-carte à l'écran */
    float x0 = LARGEUR_FENETRE - cote - 14, y0 = HAUTEUR_FENETRE - cote - 14;
    float colonne = pPartie->cameraX / TAILLE_CASE, ligne = pPartie->cameraY / TAILLE_CASE;

    al_draw_filled_rectangle(x0 - 4, y0 - 4, x0 + cote + 4, y0 + cote + 4, al_map_rgba(0, 0, 0, 190));
    al_set_clipping_rectangle((int) x0, (int) y0, (int) cote, (int) cote);   /* on ne dessine que dans ce carré */
    al_draw_scaled_bitmap(pJeu->miniCarte, 0, 0, NB_COLONNES, NB_LIGNES,     /* tout le plan (1 pixel par case)... */
                          x0 + cote / 2 - colonne * ECHELLE_MINI, y0 + cote / 2 - ligne * ECHELLE_MINI,
                          NB_COLONNES * ECHELLE_MINI, NB_LIGNES * ECHELLE_MINI, 0);   /* ...agrandi et centré sur la caméra */
    al_reset_clipping_rectangle();                                            /* on peut de nouveau dessiner partout */
    dessinerMarqueur(x0 + cote / 2, y0 + cote / 2, pPartie->cameraAngle, 8);
    al_draw_text(pJeu->policePetite, al_map_rgb(255, 255, 255), x0 + 4, y0, ALLEGRO_ALIGN_LEFT, "N");
}

static void dessinerHud(Jeu *pJeu) {
    const Partie *pPartie = pJeu->partie;
    ALLEGRO_COLOR blanc = al_map_rgb(255, 255, 255);
    float marge = 14;
    int ligne = (int) floorf(pPartie->cameraY / TAILLE_CASE), colonne = (int) floorf(pPartie->cameraX / TAILLE_CASE);

    /* Un viseur à la place de la caméra (au bloc B, le héros sera dessiné ici) */
    al_draw_circle(ANCRE_X, ANCRE_Y, 14, al_map_rgba(255, 255, 255, 200), 2);
    al_draw_filled_triangle(ANCRE_X, ANCRE_Y - 26, ANCRE_X - 7, ANCRE_Y - 16, ANCRE_X + 7, ANCRE_Y - 16, blanc);   /* « devant » */

    al_draw_filled_rectangle(0, 0, LARGEUR_FENETRE, 40, al_map_rgba(0, 0, 0, 170));   /* bandeau semi-transparent */
    al_draw_textf(pJeu->policeTexte, al_map_rgb(255, 170, 40), marge, 6, ALLEGRO_ALIGN_LEFT,
                  "Temps : %d s", secondesEcoulees(pPartie));
    al_draw_text(pJeu->policeTexte, blanc, LARGEUR_FENETRE / 2.0f, 6, ALLEGRO_ALIGN_CENTRE, nomDuQuartier(ligne, colonne));
    al_draw_text(pJeu->policeTexte, blanc, LARGEUR_FENETRE - marge, 6, ALLEGRO_ALIGN_RIGHT,
                 "Flèches : explorer    Espace : plan et pause");
    dessinerMiniCarte(pJeu);
}

/* ======================================================================
 * Fonctions publiques
 * ====================================================================== */

void dessinerScene(Jeu *pJeu) {
    ALLEGRO_TRANSFORM camera, identite;

    al_clear_to_color(al_map_rgb(20, 22, 30));   /* hors de la carte : fond sombre */

    /* --- La ville, vue par la caméra qui tourne --- */
    transformationCamera(pJeu->partie, &camera);
    al_use_transform(&camera);                   /* tous les dessins suivants la subissent */
    dessinerVille(&pJeu->sprites, pJeu->partie);

    /* --- Textes et HUD, en pixels de l'écran --- */
    al_identity_transform(&identite);
    al_use_transform(&identite);
    dessinerNomsDesMonuments(pJeu, &camera);
    dessinerHud(pJeu);
}

void dessinerPartie(Jeu *const pJeu) {
    dessinerScene(pJeu);
    al_flip_display();   /* affiche l'image qui vient d'être dessinée */
}

void dessinerEcranPause(Jeu *const pJeu) {
    const Partie *pPartie = pJeu->partie;
    float echelle = 2.9f;                                                  /* pixels de l'écran par case */
    float largeur = NB_COLONNES * echelle, hauteur = NB_LIGNES * echelle;
    float x0 = (LARGEUR_FENETRE - largeur) / 2, y0 = 70;
    float nomsX[NB_MONUMENTS], nomsY[NB_MONUMENTS], x, y;
    int i, j, nbNoms = 0, chevauche;
    const Monument *pM;

    dessinerScene(pJeu);   /* on redessine la ville figée... */
    al_draw_filled_rectangle(0, 0, LARGEUR_FENETRE, HAUTEUR_FENETRE, al_map_rgba(0, 0, 0, 200));   /* ...sous un voile sombre */
    al_draw_text(pJeu->policeMoyenne, al_map_rgb(255, 255, 255), LARGEUR_FENETRE / 2.0f, 12, ALLEGRO_ALIGN_CENTRE,
                 "PAUSE — le plan de Lyon");
    al_draw_scaled_bitmap(pJeu->miniCarte, 0, 0, NB_COLONNES, NB_LIGNES, x0, y0, largeur, hauteur, 0);   /* tout le plan */
    for (i = 0; i < NB_MONUMENTS; i++) {   /* les monuments, et leur nom (s'il ne chevauche pas un nom déjà écrit) */
        pM = monument(i);
        x = x0 + (pM->colonne + pM->largeur / 2.0f) * echelle;
        y = y0 + (pM->ligne + pM->hauteur / 2.0f) * echelle;
        al_draw_filled_circle(x, y, 3, al_map_rgb(255, 230, 60));
        chevauche = 0;
        for (j = 0; j < nbNoms; j++) {
            if (fabsf(nomsX[j] - x) < 120 && fabsf(nomsY[j] - y) < 16) {
                chevauche = 1;
            }
        }
        if (!chevauche) {
            al_draw_text(pJeu->policePetite, al_map_rgb(0, 0, 0), x + 1, y + 5, ALLEGRO_ALIGN_CENTRE, pM->nom);
            al_draw_text(pJeu->policePetite, al_map_rgb(255, 245, 210), x, y + 4, ALLEGRO_ALIGN_CENTRE, pM->nom);
            nomsX[nbNoms] = x;
            nomsY[nbNoms] = y;
            nbNoms++;
        }
    }
    dessinerMarqueur(x0 + pPartie->cameraX / TAILLE_CASE * echelle, y0 + pPartie->cameraY / TAILLE_CASE * echelle,
                     pPartie->cameraAngle, 10);
    al_draw_text(pJeu->policeTexte, al_map_rgb(220, 220, 220), LARGEUR_FENETRE / 2.0f, HAUTEUR_FENETRE - 36,
                 ALLEGRO_ALIGN_CENTRE, "Appuyez sur Espace pour reprendre");
}

void dessinerPause(Jeu *const pJeu) {
    dessinerEcranPause(pJeu);
    al_flip_display();   /* affiche l'image qui vient d'être dessinée */
}

static ALLEGRO_COLOR couleurDuPlan(int typeCase) {
    switch (typeCase) {
        case CASE_ROUTE:    return al_map_rgb(235, 232, 225);
        case CASE_TROTTOIR: return al_map_rgb(200, 196, 188);
        case CASE_BATIMENT: return al_map_rgb(176, 120, 96);
        case CASE_HERBE:
        case CASE_ARBRE:    return al_map_rgb(110, 170, 95);
        case CASE_EAU:      return al_map_rgb(70, 130, 200);
        case CASE_PARKING:  return al_map_rgb(190, 190, 196);
        case CASE_PLACE:    return al_map_rgb(225, 140, 95);
        case CASE_RAIL:     return al_map_rgb(90, 80, 78);
        case CASE_CABINE:   return al_map_rgb(0, 200, 255);
        case CASE_GARAGE:   return al_map_rgb(255, 60, 170);
        case CASE_RECELEUR: return al_map_rgb(60, 220, 140);
        default:            return al_map_rgb(255, 0, 255);
    }
}

ALLEGRO_BITMAP *creerPlan(void) {
    ALLEGRO_BITMAP *image = al_create_bitmap(NB_COLONNES, NB_LIGNES);   /* une image d'un pixel par case */
    Carte carte;
    int ligne, colonne;

    if (image == NULL) {
        return NULL;
    }
    chargerCarte(&carte);
    al_set_target_bitmap(image);   /* on dessine maintenant DANS l'image, et non plus à l'écran */
    al_lock_bitmap(image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_WRITEONLY);   /* accès rapide, pixel par pixel */
    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            al_put_pixel(colonne, ligne, couleurDuPlan(carte.cases[ligne][colonne]));
        }
    }
    al_unlock_bitmap(image);
    al_set_target_backbuffer(al_get_current_display());   /* retour au dessin à l'écran */
    return image;
}
