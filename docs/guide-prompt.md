# ✍️ Guide du bon prompt

> **Une issue (un ticket sur GitHub) est un prompt (une demande écrite pour une IA)** : c'est le texte que Claude lit pour savoir quoi préparer. Une demande floue donne un résultat flou… ou un refus poli, avec des questions.
> 👉 **Tout ce qui n'est pas écrit n'existe pas.** Claude connaît le dépôt (`README.md`, `CLAUDE.md`, `EQUIPE.md`, `UNIVERS.md`, vos réponses…), mais pas ce que vous vous êtes dit en réunion.
> Tutoyez Claude, comme un coéquipier ; lui vous vouvoiera.

## 1. Les rubriques d'une bonne issue

Le modèle d'issue **« Fonctionnalité »** les contient toutes :

| Rubrique | La question | Exemple |
|---|---|---|
| **User story** | Qui veut quoi, et pourquoi ? | « En tant que joueur, je veux monter dans une voiture pour aller plus vite. » |
| **Critères d'acceptation** | Comment saura-t-on que c'est **fini et correct** ? | « E à moins de 90 px d'une voiture fait monter le héros ; plus loin, rien ne se passe. » |
| **Contraintes** | Quelles règles respecter ? | « Au plus 20 voitures en même temps. » |
| **Répartition** | Qui code quoi ? Une partie du bloc (backlog) au minimum par membre, avec son `@login` GitHub. | « Partie 1 : @alice-m » |
| **Questions ouvertes** | Sur quoi hésitez-vous ? | « Peut-on monter dans une voiture qui roule ? Propose-nous un choix. » |

> [!TIP]
> Pour chaque bloc, la fiche « Rédiger l'issue du bloc… » du [README (§ 8)](../README.md#8-le-backlog) liste les questions à trancher et donne des exemples de critères. **Inutile de nommer les fonctions** (sauf au bloc A) : décrivez ce que le jeu doit faire ; Claude choisit les fonctions.

**Un bon critère d'acceptation** est **observable** (à l'écran ou par un test), **précis** (des nombres, des unités, des cas limites) et **binaire** (vrai ou faux).

| ❌ Vague | ✅ Vérifiable |
|---|---|
| « La voiture doit bien freiner. » | « Lancée à pleine vitesse, la voiture s'arrête en moins de 2 s quand on maintient la flèche du bas. » |
| « Les passants bougent au hasard. » | « Chaque passant change de direction toutes les 1 à 3 s et ne quitte jamais le trottoir. » |

## 2. La répartition

- **Discutez-en** pendant la réunion de planning : qui a envie de quoi, qui a fait quoi au bloc précédent. **Personne ne fait deux fois de suite le même type de partie** (déplacements, collisions, hasard, règles du jeu, textes à l'écran). Claude vérifie la rotation et propose un échange si besoin.
- Le README propose 5 parties par bloc. **À 3 ou 4, regroupez-en** : « Parties 1 et 5 : @alice-m ». Le regroupement tourne : ce n'est pas toujours la même personne qui le prend.
- Si la répartition ne respecte pas ces règles, Claude propose un échange, en s'aidant de la colonne « Ce que j'aimerais coder » d'`EQUIPE.md`.
- Désignez chacun par son **`@login`** : tapez `@` puis les premières lettres, et GitHub propose les membres du dépôt (pas de faute de frappe possible). La personne est prévenue, et Claude retrouve son prénom dans `EQUIPE.md` pour l'écrire sur sa partie.

## 3. Les pièges classiques

1. **Tout demander d'un coup** : une issue = un bloc.
2. **Imposer une solution** (« utilise un tableau de 50 cases ») au lieu de décrire le besoin (« au plus 50 voitures »).
3. **Oublier les cas limites** : bord de la carte, tableau plein, vitesse nulle…
4. **Laisser les unités implicites** : pixels ou cases ? secondes ou images ? degrés ou radians ?
5. **Écrire « comme dans GTA »** : décrivez le comportement attendu.
6. **Demander le code des TODO** : refus garanti.

## 4. Exemple : l'issue du bloc A

> [!IMPORTANT]
> Cet exemple montre le **niveau attendu** : réécrivez-le avec vos mots. À l'oral, on pourra vous demander pourquoi vous avez écrit tel critère.

**Le titre** (champ *Title* de l'issue) :

```
[Bloc A] Boîte à outils
```

**La description** (le grand cadre en dessous, champ *Description*) :

```markdown
## User story
En tant que développeurs, nous voulons des fonctions utilitaires testées (`logique/outils.c`),
pour ne pas réécrire les mêmes calculs dans chaque bloc.

## Critères d'acceptation
- [ ] `borner(v, min, max)` renvoie `min` si `v < min`, `max` si `v > max`, `v` sinon. Exemple : `borner(150, 0, 100)` renvoie `100`.
- [ ] `estDansIntervalle(v, min, max)` renvoie `1` si `v >= min` et `v <= max` (bornes incluses), `0` sinon.
- [ ] `pixelVersCase(x)` renvoie la case qui contient le pixel `x` (cases de 64 px). Exemples : `pixelVersCase(0)` et `pixelVersCase(63)` renvoient `0`, `pixelVersCase(64)` renvoie `1` ;
      `caseVersPixel(c)` renvoie le pixel du bord gauche de la case `c`.
- [ ] `distance(x1, y1, x2, y2)` renvoie la distance en pixels ; `rectanglesSeChevauchent(r1, r2)` renvoie `1`
      s'ils ont une partie commune (se toucher par un bord ne compte pas).
- [ ] `hasardEntre(a, b)` renvoie un entier au hasard entre `a` et `b` **inclus** (marche aussi si `a == b`) ;
      `hasardPourcentage(p)` renvoie `1` avec une probabilité de `p` %.
- [ ] `angleVers(x1, y1, x2, y2)` renvoie la direction d'un point vers l'autre (en radians) ;
      `differenceAngles(a, b)` renvoie le plus petit écart entre deux angles, entre `-PI` et `PI`.
- [ ] Au moins 3 tests par fonction (cas normal, cas limite, cas piège).
- [ ] L'affichage à l'écran (HUD) montre le nom de l'équipe à côté du temps.

## Contraintes
- Seulement les notions de `NOTIONS.md` ; pas de variable globale ; `outils.c` n'inclut pas Allegro.

## Répartition
- Partie 1 (`borner`, `estDansIntervalle`) : @alice-m
- Partie 2 (pixels et cases) : @ttata
- Partie 3 (distance, rectangles) : @chloe-l
- Parties 4 et 5 (hasard, angles) : @davidk

## Questions ouvertes
- Que doit renvoyer `pixelVersCase` pour un pixel négatif ?
```

> [!WARNING]
> Remplacez les logins de l'exemple (`@alice-m`, `@ttata`…) par ceux de votre équipe : dans une issue, un `@login` prévient la personne qui porte ce login, même si elle n'est pas dans votre équipe.

> [!TIP]
> Mettez entre accents graves (`` ` ``) tout ce qui est du code : noms de fonctions, de fichiers, de variables, valeurs. GitHub les affiche alors en police de code, et un `*` ou un `_` ne transforme plus votre texte en italique ([guide Markdown](guide-markdown.md#3-le-code)).

Quand **toute l'équipe a relu l'issue**, le rédacteur poste un commentaire : « @claude l'issue est prête ».

## 5. Exemple : l'issue d'un autre bloc (le bloc B)

Le bloc A est à part : ses fonctions sont le résultat, donc on les nomme. **À partir du bloc B, on ne nomme plus les fonctions** : on décrit ce que le joueur voit et fait, avec des nombres. Claude choisit les fonctions et les décrit dans la spécification de chaque partie. Les nombres viennent des réponses que l'équipe a données aux questions de la fiche du bloc ([README, § 8](../README.md#8-le-backlog)).

> [!IMPORTANT]
> Comme pour le bloc A, réécrivez avec vos mots et **vos** choix : les valeurs ci-dessous ne sont que des exemples.

**Le titre** :

```
[Bloc B] Le héros à pied
```

**La description** :

```markdown
## User story
En tant que joueur, je veux déplacer Volt à pied dans la ville, la caméra tournant avec lui,
pour explorer la ville et rejoindre les lieux des prochaines missions.

## Critères d'acceptation
- [ ] Au lancement, le héros apparaît au point de départ, devant le campus, et regarde vers le nord.
- [ ] Maintenir la flèche du haut pendant 1 s le fait avancer d'environ 120 px (presque 2 cases) dans la direction
      où il regarde ; la flèche du bas le fait reculer deux fois moins vite.
- [ ] Les flèches de gauche et de droite le font tourner d'un demi-tour par seconde ; il peut tourner sans avancer.
- [ ] Il marche sur la route, le trottoir, l'herbe, les places et les parkings,
      mais n'entre jamais sur un bâtiment, l'eau, un arbre ou les rails, même en diagonale.
- [ ] Pour les collisions, le héros est un carré de 24 px de côté centré sur sa position.
- [ ] Contre un mur pris en biais, il glisse le long au lieu de s'arrêter net.
- [ ] La caméra rejoint la position et la direction du héros en une demi-seconde environ, sans à-coup ;
      après un demi-tour, elle tourne par le chemin le plus court.
- [ ] L'animation de marche ne joue que pendant que la flèche du haut ou du bas est appuyée ;
      à l'arrêt, le héros est immobile.
- [ ] Le mode "drone" provisoire disparaît.

## Contraintes
- Les vitesses sont réglables dans `logique/parametres.h`.
- Utiliser les fonctions du bloc A quand elles conviennent (angles, pixels et cases).

## Répartition
- Parties 1 et 5 (avancer et reculer ; tourner et animation) : @alice-m
- Partie 2 (cases où l'on peut marcher) : @ttata
- Partie 3 (murs et glissement) : @davidk
- Partie 4 (caméra) : @chloe-l

## Questions ouvertes
- Faut-il ralentir le héros sur l'herbe ? Propose-nous une valeur si c'est simple.
```

Comparez avec l'exemple du bloc A : ici, **aucun nom de fonction**, et seulement des caractères que l'on trouve sur le clavier (« la flèche du haut » plutôt qu'un symbole de flèche), mais chaque critère se vérifie en jouant (des vitesses, des durées, des cases autorisées), et les cas délicats sont écrits (la diagonale, le mur pris en biais, le demi-tour de la caméra).

## 6. Quand Claude répond « ce n'est pas clair »

C'est voulu : c'est votre retour sur la qualité du prompt. Lisez son **« Retour sur votre prompt »**, **modifiez le texte de l'issue** (pas seulement en commentaire : l'issue doit rester complète), puis recommentez `@claude`. Objectif : zéro aller-retour en semaine 3.

## 7. Bien demander de l'aide

Même principe : **le contexte, ce que j'ai essayé, ce que j'observe, ce que j'attendais.**

| ❌ | ✅ |
|---|---|
| `@claude indice ça marche pas` | `@claude indice partie 2` : mon héros traverse les murs en diagonale ; je ne teste qu'un coin du carré ; `testNeTraversePasLesBatiments` échoue. |
| `@claude explique` | `@claude explique` la ligne 92 de `moteur/affichage.c` : pourquoi tourne-t-on de `-cameraAngle - PI/2` ? |

> [!NOTE]
> Les indices ont 3 niveaux : une question, puis la démarche, puis l'algorithme en français. Jamais le code.
