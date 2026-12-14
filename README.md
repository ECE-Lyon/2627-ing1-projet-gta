# 🌴 Vice Circuit — projet C en équipe (ING1 2026-2027)

![Vice Circuit](docs/images/vice-circuit.jpg)

> **Un jeu en 2D vu du dessus, inspiré des premiers *GTA*, dans une grande ville** (par défaut, une ville qui ressemble à Lyon), en C avec Allegro 5.
> **Équipes de 3 à 5. Durée : 4 semaines, environ 10 h par personne et par semaine (40 h au maximum).**
> **Évaluation : soutenance d'équipe, notée à 100 % sur votre compréhension** ([§ 9](#9-évaluation)).

| À garder sous la main | |
|---|---|
| 📄 [Le sujet en PDF](docs/sujet.pdf) | ce README et toutes les annexes, à télécharger ou à imprimer |
| 📘 [Guide Git](docs/guide-git.md) | travailler à plusieurs sur le même code |
| ✍️ [Guide du bon prompt](docs/guide-prompt.md) | rédiger une demande claire pour Claude |
| 📝 [Guide Markdown](docs/guide-markdown.md) | mettre en forme un fichier `.md`, une issue, un commentaire |
| 🔄 [Mettre à jour votre dépôt](docs/guide-mise-a-jour.md) | récupérer une correction du sujet, quand votre dépôt est déjà créé |
| 🏃 [SCRUM.md](SCRUM.md) | le suivi de l'équipe : rôles, réunions |
| 🔤 [NOTIONS.md](NOTIONS.md) | les notions de C utilisées dans le projet |
| ⚙️ [moteur/README.md](moteur/README.md) | la partie graphique, écrite par Claude |

> [!IMPORTANT]
> **Avant de commencer, lisez tous les fichiers `.md` du dépôt**, c'est fortement recommandé : ce README, les guides du dossier `docs/`, `EQUIPE.md`, `SCRUM.md`, `UNIVERS.md`, `NOTIONS.md`, `CLAUDE.md` (les règles que suit Claude) et `moteur/README.md`. Ils répondent à la plupart de vos questions. Ils sont tous réunis dans [le PDF du sujet](docs/sujet.pdf).

> [!TIP]
> **Les petits triangles ▸ cachent de l'aide.** Sur GitHub, cliquez sur une ligne précédée d'un triangle ▸ pour la déplier : exemples, explications pas à pas, réponses de la FAQ… Le triangle devient ▾ ; cliquez à nouveau pour replier.

![1. Le principe](docs/images/bandeaux/01-principe.jpg)

## 1. Le principe

**Vous codez la logique du jeu. Claude, une IA, est votre coéquipier-tuteur.** À chaque fonctionnalité, il écrit la partie graphique (avec Allegro, une bibliothèque de dessin pour le C), le squelette du code (les structures et les fonctions encore vides) et les tests (de petits programmes qui vérifient automatiquement vos fonctions), puis il laisse **une partie à coder pour chacun de vous**, avec sa spécification et des questions de compréhension.

1. Vous rédigez une **issue** sur GitHub (un ticket qui décrit une fonctionnalité) : c'est votre *prompt*, c'est-à-dire la demande que lit l'IA ([guide](docs/guide-prompt.md)).
2. Vous écrivez `@claude` dans un commentaire : Claude prépare une **branche** (une copie du code où l'on travaille sans toucher à `main`, la version qui marche).
3. Chacun code **sa** partie, répond à **ses** questions et fait passer les tests au vert.
4. Vous ouvrez une **Pull Request** (**PR** : la demande d'intégrer une branche dans `main`, où l'on relit et discute le code) ; un coéquipier relit, puis on fusionne.

> [!IMPORTANT]
> **Il faut un compte Claude payant (Pro ou plus) dans l'équipe.** Votre équipe peut aussi choisir de faire le projet **sans IA**, avec le dépôt [`2627-ing1-projet-gta-sans-ia`](https://github.com/ECE-Lyon/2627-ing1-projet-gta-sans-ia) : même jeu, même oral, mais le code est déjà écrit, avec des fonctions à compléter. C'est votre choix, à faire avant de créer votre dépôt (et le seul possible sans compte Claude).

### Les règles avec l'IA

- ✅ Claude écrit le moteur graphique, le squelette, les tests et les questions. Dans une PR, il vous donne des **indices gradués** (`@claude indice partie 2`), **relit** votre code en vous posant des questions (`@claude relis partie 2`) et vous **explique** une notion ou une erreur (`@claude explique …`).
- ❌ **Aucune IA n'écrit le code d'une partie `TODO(etudiant)`** (une fonction laissée vide par Claude, avec le nom de celui qui doit l'écrire), ni Claude (il refusera), ni ChatGPT, ni Copilot. **Désactivez l'IA de CLion** dès la semaine 1 ([§ 6, étape 5](#étape-5--couper-lia-de-clion-chacun)).
- ❌ Personne ne code la partie d'un autre, et personne ne modifie `CLAUDE.md` (les règles que suit Claude) ni `.github/`.
- Chaque ligne a un auteur, que Git retrouve (`git blame`) : à l'oral, on vous interroge d'abord sur les vôtres.

![2. Le jeu](docs/images/bandeaux/02-jeu.jpg)

## 2. Le jeu

Dans l'univers par défaut, Volt, petit escroc au grand cœur, sort du **campus ECE** et parcourt *Vice Circuit*, une ville qui ressemble beaucoup à Lyon : la Presqu'île et Bellecour, le Vieux Lyon et Fourvière, la Croix-Rousse, la Part-Dieu, la Tête d'Or, Confluence… Il « emprunte » des voitures, décroche les cabines téléphoniques qui sonnent pour obtenir des missions, et sème la police à coups de pistolet à peinture.

**La caméra tourne avec le héros** : il (ou sa voiture) regarde toujours vers le haut de l'écran, c'est la ville qui tourne. Par-dessus, l'**affichage à l'écran** (le **HUD**, de l'anglais *head-up display*, comme les instruments projetés sur le pare-brise d'un avion) ne tourne pas : il donne le temps, l'argent, les étoiles, le quartier et une mini-carte.

| Touche | Action |
|---|---|
| ↑ / ↓ | avancer / reculer (en voiture : accélérer / freiner) |
| ← / → | tourner |
| E | monter dans un véhicule, en descendre |
| Espace | pause et plan de la ville — Échap : menu |

**Le cadre.** Ton de dessin animé : personne n'est blessé (un passant touché est éclaboussé ou voit des étoiles). Ni arme réaliste, ni sang, ni drogue, ni alcool, ni moquerie visant un groupe, ni nom ou logo d'un autre jeu, film ou marque. En cas de doute, demandez à votre enseignant.

![3. Votre univers](docs/images/bandeaux/03-univers.jpg)

## 3. Votre univers

Par défaut, votre jeu est *Vice Circuit*, avec Volt et sa police cartoon. Vous pouvez le garder tel quel : c'est le plus rapide. Vous pouvez aussi en faire **votre** jeu : c'est plus motivant, et à l'oral vous expliquerez vos choix.

**La règle : la mécanique est imposée, l'habillage est libre.** Chaque bloc fait travailler des notions de C précises : on ne peut donc pas supprimer les missions du bloc E ni la poursuite du bloc F. En revanche, ce que *sont* ces missions, qui poursuit le héros et à quoi tout cela ressemble, c'est vous qui le décidez.

| | Imposé (pareil pour toutes les équipes) | Libre (à vous de choisir) |
|---|---|---|
| **Le jeu** | 2D vu du dessus, caméra qui tourne avec le héros | le nom et le slogan (`logique/parametres.h`), le ton (comique, rétro, polar cartoon…), les couleurs |
| **La ville** | une grande ville avec des rues à double sens, des carrefours, des cabines et des garages | Lyon par défaut. Vous pouvez renommer ses quartiers et ses monuments, changer son ambiance (nuit, hiver, néon…) et son apparence, ou la remplacer par une autre ville, réelle ou inventée (voir ci-dessous) |
| **Le héros** (B) | il marche, tourne, ne traverse pas les murs | qui il est, ce qu'il veut, son nom, son apparence, sa vitesse |
| **Les véhicules** (C) | au moins 2 modèles qui ne se conduisent pas pareil | lesquels (voiturette, scooter, camion de glaces…), leurs vitesses, leurs couleurs |
| **La ville vivante** (D) | trafic, feux, passants, autour du héros | qui sont les passants, comment ils réagissent |
| **Les missions** (E) | un appel déclenche une mission tirée au hasard, avec des étapes, un chrono et une récompense | qui appelle (une cabine, un pigeon voyageur…), au moins 2 types de missions, ce qu'il faut livrer et à qui, les montants |
| **Recherché !** (F) | un niveau de recherche qui monte et baisse, des poursuivants, l'arrestation, les meilleurs scores | qui poursuit (police, contrôleurs, gardes du parc…), pourquoi, ce qui fait monter le niveau |
| **Les actions** | les touches ↑ ↓ ← → E et Espace | au bloc G, de nouvelles actions (klaxon, gadget…) |
| **Le gadget** (G) | toujours inoffensif (voir *Le cadre*) | pistolet à peinture, à confettis, à bulles… |

**Comment faire :**
1. En semaine 1, discutez-en un quart d'heure et remplissez [`UNIVERS.md`](UNIVERS.md) : une ligne par choix.
2. Ouvrez une PR et ajoutez votre enseignant comme relecteur (*Reviewers*, colonne de droite de la PR) : il valide votre univers.
3. Dans chaque issue, rappelez l'habillage dans la *user story* (la phrase « En tant que…, je veux… ») et les critères d'acceptation (« le héros livre des pizzas »). Claude lit `UNIVERS.md` et adapte les noms dans le code (`Pizza` plutôt que `Colis`), les textes et les dessins.
4. Pour les images, demandez-les à Claude dans une issue (modèle « Habillage »), ou remplacez vous-mêmes des fichiers de `assets/images/` en gardant le même nom et la même taille ([détails](assets/images/LISEZMOI.md)). Attention au temps : l'oral porte sur le code, pas sur les images.

<details>
<summary><b>Changer de ville</b> (facultatif)</summary>

Le plan n'est pas dessiné à la main : il est fabriqué par un programme, [`assets/carte/generer_carte.py`](assets/carte/generer_carte.py). Pour une autre ville (la vôtre, Paris, une ville inventée…), ouvrez une issue avec le modèle **« Habillage »** et décrivez-la : ses fleuves ou sa côte, ses grands axes, ses quartiers, 5 à 10 lieux connus, le point de départ du héros. Claude modifie le générateur et le relance ; cette issue ne contient pas de partie à coder. Faites-le **avant le bloc B**, car les blocs suivants s'appuient sur le plan. Plus simple et plus rapide : garder le plan de Lyon et renommer ses lieux.

</details>

> [!WARNING]
> **Décidez tôt.** Un changement d'univers ne s'applique qu'aux blocs suivants : renommer ce qui existe déjà coûte du temps.

![4. Ce que vous allez apprendre](docs/images/bandeaux/04-apprendre.jpg)

## 4. Ce que vous allez apprendre

| | |
|---|---|
| **Le C** | écrire des **fonctions** (paramètres, valeur de retour, pointeurs en paramètre) ; structures, tableaux 1D et 2D ; **chaînes de caractères** (textes du HUD, `snprintf`) ; `switch`, `enum`, le hasard, `math.h` ; un programme en plusieurs fichiers |
| **Lire et tester du code** | comprendre un code que vous n'avez pas écrit, lire un test, comprendre pourquoi il échoue |
| **Git et GitHub** | branches, commits, PR, relectures, conflits (deux personnes ont modifié les mêmes lignes), GitHub Actions (les tests que GitHub lance tout seul), tags |
| **Le travail en équipe** | Scrum allégé (une méthode où l'on avance par petites étapes) : planning, rôles tournants, revue, rétrospective (ce qui a marché, ce qui a coincé) |
| **Rédiger une demande** | une issue claire, avec des critères vérifiables : un bon *prompt* |

![5. Les 4 semaines](docs/images/bandeaux/05-semaines.jpg)

## 5. Les 4 semaines

| Semaine | Blocs | À la fin, dans le jeu |
|---|---|---|
| **1** | mise en route (≈ 3 h) · **A** la boîte à outils · **B** le héros à pied | le héros marche dans la ville, la caméra tourne avec lui |
| **2** | **C** en voiture ! · **D** une ville vivante | on conduit ; trafic, feux et passants — 🚩 **jalon : tag `v0.5`** (une étiquette posée sur une version du code) |
| **3** | **E** les missions · **F** recherché ! | cabines, missions, chrono ; étoiles, police, scores |
| **4** | **G** un bloc au choix · préparation de l'oral | 🏁 **date finale : tag `v1.0`** et Release (la version publiée sur GitHub) |

Un **bloc** = une fonctionnalité = une issue = **une partie par membre**, de 2 à 3 h. Une semaine, c'est donc deux parties, leurs questions, deux relectures et deux courtes réunions. Le jalon et la date finale sont fixés par votre enseignant ; entre les deux, vous pouvez aller plus vite.

> [!TIP]
> Fini en avance ? Ajoutez des blocs « au choix ».

![6. Semaine 1 : la mise en route](docs/images/bandeaux/06-mise-en-route.jpg)

## 6. Semaine 1 : la mise en route

> [!IMPORTANT]
> Comptez environ 3 h. Faites ces étapes **dans l'ordre et ensemble** (dans la même salle ou en appel vidéo). Les étapes 1 à 3 sont faites par **un seul membre** pendant que les autres regardent : tout le monde doit comprendre comment le dépôt est réglé.

### Étape 1 — Créer le dépôt de l'équipe (un membre)

Un **dépôt** (*repository*) est le projet sur GitHub : le code et tout son historique. Celui-ci est un **modèle** : vous allez en faire une copie pour votre équipe.

1. En haut de cette page, cliquez sur le bouton vert **Use this template** → **Create a new repository**.
2. *Owner* : `ECE-Lyon` (s'il n'est pas proposé, demandez à votre enseignant de vous ajouter à l'organisation). *Repository name* : `2627-ing1-gta-equipe-XX`, avec votre numéro d'équipe. Choisissez **Private**. Laissez *Include all branches* décoché. Cliquez sur **Create repository**.
3. Dans votre nouveau dépôt : onglet **Settings** → **Collaborators and teams** → **Add people**. Ajoutez chaque membre avec le rôle **Write**, et votre enseignant avec le rôle **Admin**. Chacun accepte l'invitation reçue par e-mail.
4. Envoyez le lien du dépôt à votre enseignant : il vérifie que Claude peut y intervenir.

### Étape 2 — Protéger la branche `main` (un membre)

Une **branche** est une ligne de travail parallèle. `main` est la branche principale : elle doit toujours contenir un jeu qui compile et dont les tests passent. Chacun travaillera donc sur **sa propre branche**, puis demandera à l'intégrer dans `main` par une **Pull Request** (PR), qu'un coéquipier relira. Une **ruleset** (un ensemble de règles) oblige tout le monde à passer par ce circuit, même par erreur.

1. Onglet **Settings** → dans le menu de gauche, **Rulesets** → **Rulesets** → **New ruleset** → **New branch ruleset**.
2. *Ruleset name* : `Protéger main`. *Enforcement status* : **Active**.
3. *Bypass list* : laissez-la vide (personne ne peut contourner les règles).
4. *Target branches* : **Add target** → **Include default branch** (la branche par défaut, c'est `main`).
5. Dans *Branch rules*, cochez (ou laissez cochées) :
   - **Restrict deletions** : personne ne peut supprimer `main` ;
   - **Require a pull request before merging** : on ne modifie `main` que par une PR. Dans les options qui apparaissent, mettez *Required approvals* à **1** : un coéquipier doit approuver (on ne peut pas approuver sa propre PR) ;
   - **Require status checks to pass** : une PR ne peut être fusionnée que si les tests passent. Cliquez sur **Add checks**, tapez `tests` et choisissez-le, en laissant *Any source* à droite ;
   - **Block force pushes** : personne ne peut réécrire l'historique de `main`.
6. Tout en bas : **Create**.

### Étape 3 — Brancher Claude (le membre qui a le compte Claude)

Claude intervient sur GitHub grâce à un **jeton** : une clé secrète qui permet à GitHub d'utiliser l'abonnement Claude de ce membre.

1. Le membre qui a un compte Claude Pro installe [Claude Code](https://code.claude.com/docs/en/setup) dans son terminal (PowerShell sous Windows, Terminal sur Mac) et y exécute la commande `claude setup-token`. Une page s'ouvre dans le navigateur pour se connecter à son compte Claude, puis le terminal affiche le jeton (il commence par `sk-ant-oat`).
2. Sur GitHub : onglet **Settings** → **Secrets and variables** → **Actions** → **New repository secret**. *Name* : `CLAUDE_CODE_OAUTH_TOKEN`. *Secret* : collez le jeton. Cliquez sur **Add secret**. Un secret est un réglage caché : personne, pas même vous, ne pourra le relire.

> [!CAUTION]
> Ce jeton donne accès à l'abonnement : ne le collez nulle part ailleurs (ni dans le code, ni dans un message).

### Étape 4 — Récupérer le projet dans CLion (chacun)

1. Sur la page du dépôt, bouton vert **Code** → copiez l'adresse **HTTPS**.
2. Dans CLion : **File → New → Project from Version Control**, collez l'adresse, puis **Clone**. Si CLion le demande, connectez-vous à GitHub (*Log In via GitHub*).
3. Au premier chargement, CMake (l'outil qui prépare la compilation) télécharge et compile Allegro : quelques minutes, avec Internet.
4. En haut de la fenêtre, choisissez **`viceCircuit`** dans la liste déroulante et cliquez sur ▶ : explorez la ville avec les flèches, Espace pour le plan. Choisissez ensuite **`test_carte`** et lancez-le : les tests doivent passer.

### Étape 5 — Couper l'IA de CLion (chacun)

1. *Settings* (`Ctrl+Alt+S` ; sur Mac `⌘ ,`) → *Plugins* → onglet *Installed* : décochez **AI Assistant**, **Junie** et **Full Line Code Completion** (et *GitHub Copilot* ou tout autre plugin d'IA, si vous en avez installé un), puis redémarrez CLion.
2. Vérifiez : dans *Settings*, tapez `inline` dans la recherche (*Editor → General → Code Completion → Inline*, ou *Inline Completion* dans les versions plus anciennes) : aucune complétion par modèle de langage ne doit être cochée. En tapant du code, plus aucune suggestion grise ne doit apparaître en fin de ligne.
3. Le fichier vide `.noai`, à la racine du dépôt, coupe aussi l'AI Assistant de JetBrains pour ce projet : ne le supprimez pas.

### Étape 6 — Votre première branche, votre première PR, votre premier conflit (chacun)

Chacun ajoute sa ligne dans [`EQUIPE.md`](EQUIPE.md), sur sa propre branche. Tout le monde écrit au même endroit (la fin du tableau) : Git ne saura pas quelle ligne mettre en premier. C'est un **conflit**, et il est voulu : vous apprenez à le résoudre maintenant, sur un fichier sans risque.

1. Dans CLion, cliquez sur le nom de la branche, en haut à gauche de la fenêtre (`main`) → **New Branch…** → nommez-la `prenom/equipe` (votre prénom, sans accent ni espace) → **Create**. Vous êtes maintenant sur votre branche : `main` n'est pas modifiée.
2. Ouvrez `EQUIPE.md` et ajoutez votre ligne au tableau : prénom, nom, login GitHub exact, et les 2 types de parties que vous aimeriez coder (déplacements, collisions, hasard, règles du jeu, textes à l'écran). Ce fichier est écrit en **[Markdown](docs/guide-markdown.md)**, un format de texte simple que GitHub met en forme.

   <details>
   <summary>Comment écrire une ligne dans un tableau Markdown ?</summary>

   - chaque ligne du tableau est une ligne du fichier, qui commence et finit par une barre verticale `|` (`Alt Gr + 6` sous Windows, `⌥ + ⇧ + L` sur Mac) ;
   - les cases sont séparées par des `|`, et il en faut autant que dans la ligne des titres (ici 4) ;
   - la ligne `|---|---|---|---|` sépare les titres du contenu : ne la touchez pas ;
   - ajoutez votre ligne **juste sous la dernière ligne du tableau**, sans ligne vide entre les deux (une ligne vide coupe le tableau).

   ```
   | Prénom | Nom | Login GitHub | Ce que j'aimerais coder |
   |---|---|---|---|
   | Toto | Tata | ttata | déplacements, hasard |
   ```
   Pour voir le résultat, cliquez sur l'icône d'aperçu en haut à droite de l'éditeur de CLion (*Preview*).

   </details>

3. `Ctrl+K` (sur Mac `⌘ K`) : cochez `EQUIPE.md`, écrivez un message (« Ajout de Toto dans EQUIPE.md »), puis **Commit and Push…** → **Push**.
4. Sur GitHub, un bandeau jaune propose **Compare & pull request** : cliquez dessus. Vérifiez *base : `main`* ← *compare : `prenom/equipe`*. Remplissez ensuite le formulaire :
   - **le titre** : ce que fait la PR, par exemple « Ajout de Toto dans EQUIPE.md » ;
   - **la description** : GitHub la pré-remplit avec le **modèle de PR** du dépôt (issue liée, vérifications, usage de l'IA). C'est ce modèle que vous remplirez **à chaque bloc**, pour la PR de la fonctionnalité. Pour cette petite PR, il ne sert pas : **effacez-le entièrement** et écrivez une phrase, par exemple « J'ajoute ma ligne dans le tableau de l'équipe. » ;
   - cliquez sur **Create pull request**.
5. Un coéquipier ouvre la PR → onglet **Files changed**, vérifie le code proposé, puis, si tout est bon, valide avec le bouton vert **Submit review**. Cette **relecture** est la dernière vérification avant que le changement n'entre dans `main`, la version que toute l'équipe utilise : un deuxième regard repère les erreurs que l'auteur ne voit plus, et chacun connaît ainsi le code des autres (c'est aussi ce qu'on vous demandera à l'oral). C'est pour cela que `main` est protégée : sans l'accord d'un coéquipier, impossible de fusionner. Quand les tests sont verts (✅ en bas de la PR), cliquez sur **Merge pull request** → **Confirm merge**, puis **Delete branch**.
6. Les PR suivantes affichent *This branch has conflicts* : résolvez-les ensemble, en suivant le [guide Git, § 5](docs/guide-git.md#5-résoudre-un-conflit).
7. Quand toutes les lignes sont dans `main`, chacun revient sur `main` (nom de la branche → `main` → **Checkout**) et la met à jour (`Ctrl+T`, sur Mac `⌘ T`).

### Étape 7 — S'organiser : Scrum et le tableau de suivi (toute l'équipe, 30 min)

**Scrum** est une façon de travailler en équipe, très utilisée en entreprise. On découpe le projet en petits morceaux (ici, les blocs) et, pour chacun, on fait deux courtes réunions :
- au début, le **planning** : on lit le bloc, on rédige l'issue, on répartit les parties ;
- à la fin, la **revue** (on montre ce qui marche à l'écran, chacun explique sa partie aux autres), puis la **rétrospective** (ce qui a marché, ce qui a coincé, ce qu'on change pour le bloc suivant).

À chaque bloc, chacun prendra aussi un **rôle** : Scrum Master, rédacteur, intégrateur ou testeur (voir [`SCRUM.md`](SCRUM.md)). Les rôles changeront d'un bloc à l'autre.

1. **Les rôles** : remplissez **tout** le tableau des rôles de [`SCRUM.md`](SCRUM.md), du bloc A au bloc G : pour chaque bloc, qui sera Scrum Master, rédacteur, intégrateur et testeur. Faites tourner les rôles pour que chacun les occupe tous au moins une fois. Vous pourrez ajuster le tableau en cours de route (une absence, un échange). Pour enregistrer ce changement dans `main`, procédez comme à l'étape 6 : une nouvelle branche, un commit, une PR relue par un coéquipier.
2. **Le tableau de suivi** : c'est un tableau à colonnes où chaque carte est une tâche, que l'on fait glisser de colonne en colonne au fil du travail. D'un coup d'œil, tout le monde voit qui fait quoi et ce qui bloque.
   - Sur la page du dépôt : onglet **Projects** → **New project** → modèle **Board** → nommez-le `Équipe XX` → **Create project**.
   - Les colonnes s'appellent *Todo*, *In Progress* et *Done*. Renommez-les si vous voulez (menu **…** en haut d'une colonne) et ajoutez une colonne *En relecture* (bouton **+** à droite des colonnes).
   - Ensuite, à chaque bloc, vous ajouterez l'issue au tableau (dans l'issue, colonne de droite : **Projects** → votre tableau), puis une carte par partie : **+ Add item** en bas de *Todo*, « Bloc A - partie 2 - Toto », Entrée. Vous ouvrirez la carte pour l'assigner à la bonne personne (*Assignees*).
   - Chacun déplacera ses cartes quand il commencera sa partie, quand il demandera une relecture et quand elle sera fusionnée. Le Scrum Master jettera un œil au tableau à chaque réunion.

### Étape 8 — Choisir votre univers (toute l'équipe, facultatif)

Gardez *Vice Circuit*, ou remplissez [`UNIVERS.md`](UNIVERS.md) et faites-le valider par votre enseignant ([§ 3](#3-votre-univers)).

### Étape 9 — Lancer le bloc A

Faites la réunion de planning du bloc A et rédigez son issue : un exemple complet est dans le [guide du prompt](docs/guide-prompt.md#4-exemple--lissue-du-bloc-a). Ensuite, suivez le [§ 7](#7-un-bloc-pas-à-pas).

![7. Un bloc, pas à pas](docs/images/bandeaux/07-bloc.jpg)

## 7. Un bloc, pas à pas

1. **Planning (20 min)** : lisez le bloc à faire dans le backlog ([§ 8](#8-le-backlog)) **et sa fiche « Rédiger l'issue »**, tranchez ensemble les questions qu'elle pose, rédigez l'issue, répartissez les parties.
2. Commentez `@claude` dans l'issue. Claude commence par un **« Retour sur votre prompt »** ; s'il manque quelque chose, il pose ses questions : complétez l'issue et relancez-le.
3. Claude pousse une branche : ouvrez la PR **en brouillon** (*Create draft pull request*) et récupérez la branche dans CLion ([guide Git, § 3](docs/guide-git.md#3-récupérer-une-branche-dans-clion)).
4. Chacun cherche le `TODO(etudiant)` à son nom (`Ctrl+Shift+F`), lit la spécification **et les tests**, code sa partie et répond à ses questions dans `reponses/issue-N.md`.
5. Quand toutes les parties sont codées et les tests verts, cliquez sur **Ready for review** en bas de la PR : **Claude relit alors automatiquement** chaque partie, en vous posant des questions sur les lignes à revoir (une seule fois par PR ; `@claude relis` reste possible à tout moment). Répondez à ses questions et corrigez si besoin.
6. Un coéquipier relit et approuve, puis on fusionne dans `main`.
7. **Revue et rétrospective (20 min)** : chacun explique sa partie aux autres ; notez ce qui a coincé dans `SCRUM.md`.

![8. Le backlog](docs/images/bandeaux/08-backlog.jpg)

## 8. Le backlog

Le *backlog*, c'est la liste des fonctionnalités à réaliser. Chaque bloc impose une **mécanique**, la même pour tous, parce qu'elle fait travailler les notions de C. Les **détails** sont libres : écrivez vos choix dans les critères d'acceptation.

> [!TIP]
> **Pour rédiger l'issue d'un bloc, ouvrez sa fiche « Rédiger l'issue du bloc… »**, sous son tableau. Elle dit ce que le jeu doit faire à la fin du bloc et les questions à trancher en équipe (vitesses, distances, durées…), avec des exemples de réponses. Vos réponses deviennent vos critères d'acceptation. **Vous n'avez pas à nommer les fonctions** (sauf au bloc A, où les fonctions sont le résultat) : décrivez ce que le jeu doit faire ; Claude choisit les fonctions et les décrit dans la spécification de chaque partie.

Chaque bloc propose **5 parties**. **Répartissez-les en équipe, en en discutant** pendant la réunion de planning. Deux règles :
- **personne ne fait deux fois de suite le même type de partie** (déplacements, collisions, hasard, règles du jeu, textes à l'écran) ;
- **à 3 ou 4, regroupez des parties** dans l'issue (« parties 1 et 5 : @alice-m ») : Claude équilibre le travail, et **ce n'est pas toujours la même personne** qui prend le regroupement.

Si votre répartition ne respecte pas ces règles, Claude vous proposera un échange.

**A — La boîte à outils** *(semaine 1)* : des fonctions dont tous les blocs suivants auront besoin.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| borner une valeur ; tester un intervalle | passer des pixels aux cases, et inversement | distance ; rectangles qui se chevauchent | entier au hasard ; pourcentage de chances | direction vers un point ; écart entre deux angles |

<details>
<summary><b>Rédiger l'issue du bloc A</b> : ce qu'il faut décider et écrire</summary>

**À la fin du bloc**, rien ne bouge encore à l'écran, mais l'équipe a des fonctions testées, réutilisées dans tous les blocs suivants. Seul changement visible : le nom de l'équipe s'affiche à côté du temps.

**Ici, et seulement ici, les fonctions sont le résultat** : vous pouvez les nommer dans l'issue. Un exemple complet est dans le [guide du prompt, § 4](docs/guide-prompt.md#4-exemple--lissue-du-bloc-a).

**À décider en équipe** (chaque réponse devient un critère d'acceptation) :
- borner une valeur : que renvoyer si `min` est plus grand que `max` ?
- pixels et cases : que vaut la case d'un pixel négatif ?
- rectangles : deux rectangles qui se touchent par un bord se chevauchent-ils ?
- hasard : les deux bornes sont-elles incluses ? Que se passe-t-il pour 0 % et 100 % ?
- angles : en radians ou en degrés ? Entre quelles valeurs l'écart entre deux angles doit-il être ?

**Le piège** : oublier les cas limites. Pour chaque fonction, écrivez au moins un exemple « au bord » (0, une valeur négative, deux valeurs égales).

</details>

**B — Le héros à pied** *(semaine 1)* : il marche dans la ville sans traverser les murs ; la caméra tourne avec lui.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| avancer, reculer, selon son regard | les cases où l'on peut marcher (`switch`) | ne pas traverser les murs, glisser le long | la caméra qui le suit et tourne en douceur | tourner ; l'animation de marche |

<details>
<summary><b>Rédiger l'issue du bloc B</b> : ce qu'il faut décider et écrire</summary>

**À la fin du bloc**, le héros apparaît au point de départ. ↑ le fait avancer dans la direction où il regarde, ↓ reculer, ← → tourner. Il ne traverse ni les bâtiments ni l'eau et glisse le long des murs. La caméra le suit et tourne avec lui en douceur, et il s'anime quand il marche. Le mode « drone » provisoire disparaît.

**Vous n'avez pas à nommer les fonctions** : décrivez ce que fait le héros, avec des nombres. Claude choisit les fonctions et les écrit dans la spécification de chaque partie. Un exemple complet d'issue pour ce bloc est dans le [guide du prompt, § 5](docs/guide-prompt.md#5-exemple--lissue-dun-autre-bloc-le-bloc-b) : il montre aussi comment écrire celle des blocs suivants.

**À décider en équipe** :
| Question | Exemple de réponse (à adapter) |
|---|---|
| Vitesse de marche ? Et en reculant ? | 120 pixels par seconde (presque 2 cases) ; moitié moins en reculant |
| Vitesse pour tourner ? | un demi-tour par seconde (180° par seconde) |
| Sur quelles cases peut-on marcher ? | route, trottoir, herbe, place, parking ; pas les bâtiments, l'eau, les arbres, les rails |
| Quelle taille fait le héros pour les collisions ? | un carré de 24 pixels de côté, centré sur lui |
| La caméra rattrape le héros en combien de temps ? | environ une demi-seconde, sans à-coup |
| Quand l'animation de marche s'arrête-t-elle ? | dès qu'on lâche les flèches du haut et du bas |

**Exemples de critères** :
- [ ] Maintenir la flèche du haut pendant 1 s fait avancer le héros d'environ 120 px dans la direction où il regarde.
- [ ] Le héros ne peut jamais entrer sur une case bâtiment ou eau, même en diagonale ; contre un mur en biais, il glisse le long.
- [ ] Après un demi-tour, la caméra tourne par le chemin le plus court et se stabilise en moins de 1 s.

**Les pièges** : confondre « par seconde » et « par image » (le jeu fait 60 images par seconde) ; confondre degrés et radians ; ne tester que le centre du héros contre les murs.

</details>

**C — En voiture !** *(semaine 2)* : prendre un véhicule et le conduire de façon réaliste.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| le véhicule le plus proche ; monter, descendre | accélérer, freiner, reculer, frottement | le volant | plusieurs modèles ; chocs contre le décor | chocs entre véhicules ; dégâts |

<details>
<summary><b>Rédiger l'issue du bloc C</b> : ce qu'il faut décider et écrire</summary>

**À la fin du bloc**, des voitures sont garées dans la ville. E près de l'une d'elles fait monter le héros, et la caméra suit alors la voiture. ↑ accélère, ↓ freine puis recule, ← → tournent, et la voiture ralentit toute seule quand on lâche tout. Elle s'arrête contre les murs et se cabosse dans les chocs. E fait descendre le héros.

**À décider en équipe** :
| Question | Exemple de réponse (à adapter) |
|---|---|
| À quelle distance peut-on monter ? | à moins de 90 pixels du centre de la voiture |
| Quels modèles, et en quoi diffèrent-ils ? | berline (moyenne en tout), sportive (rapide, tourne mal), camionnette (lente, solide) |
| Vitesse maximale, accélération, freinage ? | berline : 400 px/s, de 0 à 400 en 3 s, s'arrête en 1 s |
| Peut-on tourner à l'arrêt ? | non : plus on roule vite, plus on tourne |
| Que fait un choc contre un mur ? Contre une autre voiture ? | la voiture s'arrête net ; entre deux voitures, chacune perd la moitié de sa vitesse |
| Comment comptez-vous les dégâts ? Que se passe-t-il au maximum ? | 100 points ; un choc en enlève selon la vitesse ; à 0, la voiture fume et ne roule plus |
| Où descend le héros ? | sur la case praticable la plus proche, à gauche de la voiture |

**Exemples de critères** :
- [ ] À l'arrêt, les flèches de gauche et de droite ne font pas tourner la voiture.
- [ ] Lancée à pleine vitesse, la berline s'arrête en moins de 1 s quand on maintient la flèche du bas, puis se met à reculer.
- [ ] Une voiture à 0 point de vie fume et n'avance plus ; le héros peut en descendre.

**Les pièges** : une vitesse négative en marche arrière qu'on oublie de gérer ; une voiture si rapide qu'elle traverse un mur entre deux images.

</details>

**D — Une ville vivante** *(semaine 2)* : la ville est grande, voitures et passants vivent autour du héros.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| faire apparaître des voitures au hasard autour du héros | rouler à droite ; choisir sa route aux carrefours | les feux tricolores | des passants qui flânent et s'écartent | garder ses distances ; faire disparaître ce qui est loin |

<details>
<summary><b>Rédiger l'issue du bloc D</b> : ce qu'il faut décider et écrire</summary>

**À la fin du bloc**, autour du héros, des voitures roulent à droite sur leur voie, choisissent une direction aux carrefours et s'arrêtent aux feux rouges. Des passants flânent sur les trottoirs et s'écartent quand une voiture approche. Ce qui s'éloigne trop disparaît et réapparaît plus loin, hors de la vue.

**À décider en équipe** :
| Question | Exemple de réponse (à adapter) |
|---|---|
| Combien de voitures et de passants au plus ? | 25 voitures, 40 passants |
| Où apparaissent-ils ? Quand disparaissent-ils ? | entre 15 et 30 cases du héros (jamais à l'écran) ; disparaissent au-delà de 32 cases |
| Que choisit une voiture à un carrefour ? | au hasard : tout droit 50 %, à droite 30 %, à gauche 20 % ; jamais demi-tour |
| Durée des feux ? | vert 6 s, orange 2 s, rouge 8 s |
| Distance de sécurité entre voitures ? | elles freinent à moins d'une case et demie de celle de devant |
| Vitesse et réaction des passants ? | 40 px/s ; ils s'écartent quand une voiture est à moins de 2 cases |

**Exemples de critères** :
- [ ] Aucune voiture ni aucun passant n'apparaît dans la partie visible de l'écran.
- [ ] Une voiture ne franchit jamais un feu rouge ; elle s'arrête avant le passage piéton.
- [ ] Deux voitures ne se chevauchent jamais sur la même voie.

**Les pièges** : faire apparaître sur toute la carte (la ville est grande : presque tout tombe trop loin) ; une voiture qui reste coincée à un carrefour.

</details>

**E — Les missions** *(semaine 3)* : une cabine sonne ; récupérer une mallette, livrer une voiture au receleur…

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| tirer une mission au hasard | les étapes d'une mission (`enum`, `switch`) | chrono, récompenses, pénalités | les textes du HUD (chaînes, `snprintf`) | la cabine qui sonne ; la flèche vers l'objectif |

<details>
<summary><b>Rédiger l'issue du bloc E</b> : ce qu'il faut décider et écrire</summary>

**À la fin du bloc**, une cabine téléphonique sonne près du héros, et une flèche indique où elle est. E devant la cabine lance une mission tirée au hasard, par exemple récupérer une mallette et la livrer, ou amener une voiture au receleur. L'affichage à l'écran (HUD) donne l'objectif, le temps restant et l'argent. Une mission réussie rapporte de l'argent, une mission ratée fait perdre quelque chose, puis une autre cabine sonne.

**À décider en équipe** (l'habillage vient de votre [`UNIVERS.md`](UNIVERS.md)) :
| Question | Exemple de réponse (à adapter) |
|---|---|
| Quels types de missions (au moins 2) ? Quelles étapes pour chacune ? | "Mallette" : aller au point A, puis au point B. "Livraison" : voler une voiture, l'amener au receleur |
| Où sont les objectifs ? | à pied ou en voiture, entre 20 et 40 cases du héros ; le receleur est une case déjà placée sur la carte |
| Combien de temps pour réussir ? | 30 s, plus 2 s par case de distance |
| Récompense et pénalité ? | +500 $ si réussie ; -100 $ si le temps est écoulé |
| Quels textes exactement, à chaque étape ? | "Récupérez la mallette", "Livrez-la au parc de la Tête d'Or", "Mission réussie ! +500 $" |

**Exemples de critères** :
- [ ] Une seule cabine sonne à la fois, à moins de 30 cases du héros.
- [ ] Le temps restant s'affiche en secondes et diminue d'une unité chaque seconde.
- [ ] Le texte de l'objectif tient sur une ligne de l'écran, même pour le nom de lieu le plus long.

**Les pièges** : un objectif placé dans un bâtiment ou dans l'eau, donc impossible à atteindre ; un texte plus long que la place prévue.

</details>

**F — Recherché !** *(semaine 3)* : les vols font monter les étoiles, la police poursuit le héros.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| les étoiles, qui baissent avec le temps | faire apparaître la police | la poursuite | l'arrestation ; la fin de partie | le tableau des 5 meilleurs scores |

<details>
<summary><b>Rédiger l'issue du bloc F</b> : ce qu'il faut décider et écrire</summary>

**À la fin du bloc**, les délits du héros font monter son niveau de recherche (des étoiles, de 0 à 5), qui redescend s'il se fait oublier. Plus il y a d'étoiles, plus la police est nombreuse autour de lui : elle le poursuit et finit par l'arrêter. La partie s'arrête alors, le score s'affiche, et le tableau des 5 meilleurs scores est mis à jour (tant que le jeu reste ouvert : il n'y a pas de sauvegarde).

**À décider en équipe** :
| Question | Exemple de réponse (à adapter) |
|---|---|
| Qu'est-ce qui fait monter les étoiles, et de combien ? | voler une voiture : +1 ; bousculer un passant : +1 ; percuter la police : +2 ; au plus 5 |
| Quand redescendent-elles ? | -1 toutes les 20 s sans nouveau délit ni policier à moins de 10 cases |
| Combien de policiers selon les étoiles ? Où apparaissent-ils ? | 2 par étoile, entre 15 et 25 cases du héros |
| La police roule-t-elle plus vite que le héros ? | un peu moins vite que la sportive, plus vite que la berline |
| Quand le héros est-il arrêté ? | quand une voiture de police le touche alors qu'il est presque à l'arrêt, ou à pied |
| Comment calculez-vous le score ? | l'argent gagné, plus 10 points par seconde de jeu |

**Exemples de critères** :
- [ ] Sans délit pendant 20 s, et sans policier à moins de 10 cases, le héros perd une étoile.
- [ ] À 0 étoile, aucun policier ne poursuit le héros.
- [ ] Après une arrestation, le score apparaît à sa place dans le tableau des 5 meilleurs, s'il en fait partie.

**Les pièges** : une police qui fonce en ligne droite à travers les bâtiments ; un tableau des scores mal décalé quand le nouveau score s'insère au milieu.

</details>

**G — Au choix** *(semaine 4)*, avec les mêmes règles : pistolet à peinture qui aveugle la police, garage qui efface les étoiles, voitures qui tombent en panne, mode nuit, fête de quartier, funiculaire ou tramway, nouvelles missions… Gardez du temps pour relire tout le code, finir vos réponses et publier la Release `v1.0` ([guide Git, § 7](docs/guide-git.md#7-tags-et-release)).

<details>
<summary><b>Rédiger l'issue du bloc G</b> : ce qu'il faut décider et écrire</summary>

Ici, c'est vous qui inventez la mécanique, avec les mêmes règles : une partie par membre, de difficulté comparable, avec des tests.
1. **Choisissez une idée** qui s'appuie sur ce qui existe déjà, par exemple le pistolet à peinture qui aveugle la police, ou le garage qui efface les étoiles.
2. **Décrivez le comportement attendu** dans la *user story* et les critères, avec des nombres, comme pour les autres blocs.
3. **Pour le découpage**, si vous ne savez pas faire 5 parties, écrivez dans « Questions ouvertes » : « Propose-nous un découpage en parties de difficulté comparable. » Claude vous le proposera avant de coder.

Exemple de découpage pour le pistolet à peinture : tirer une boule (déplacement) ; toucher une voiture de police (collision) ; l'effet sur le policier aveuglé (règles) ; les munitions et leur recharge au garage (règles) ; l'affichage des munitions (texte).

</details>

![9. Évaluation](docs/images/bandeaux/09-evaluation.jpg)

## 9. Évaluation

**100 % de la note porte sur votre compréhension**, évaluée individuellement pendant la soutenance d'équipe. On peut vous demander :
- d'**expliquer votre code** ligne par ligne ;
- de **décoder** un morceau du code de Claude ou d'un coéquipier (« que vaut `x` ici ? », « que se passe-t-il sans ce `break` ? ») ;
- de **modifier le jeu en direct**, sans IA (« la police abandonne au bout de 10 s ») ;
- d'expliquer vos **réponses écrites** (`reponses/`), un commit, une relecture ou un conflit.

> [!TIP]
> Le meilleur entraînement : expliquer sa partie aux autres à chaque revue.

![10. Architecture et conventions](docs/images/bandeaux/10-architecture.jpg)

## 10. Architecture et conventions

```
main.c        point d'entrée
moteur/       le graphisme avec Allegro, écrit par Claude (fenêtre, clavier, dessin, caméra)
logique/      le jeu en C pur, SANS Allegro : c'est là que vous codez
tests/        un fichier de tests par thème (test_*.c)
assets/       images, polices, plan de la ville
reponses/     vos réponses aux questions de compréhension
```

**La règle d'or : `logique/` n'inclut jamais Allegro.** La logique met à jour des structures (héros, véhicules, carte…) et le moteur les dessine : c'est pour cela que la logique se teste automatiquement, sans écran.

**Conventions :** noms en français ; `camelCase` pour les fonctions et les variables, `pNom` pour les pointeurs, `PascalCase` pour les types, `MAJUSCULES` pour les `#define` ; pas de variable globale, pas d'allocation dynamique (des tableaux de taille fixe avec un champ `actif`) ; `srand` seulement dans `main.c` ; un code qui compile **sans avertissement**.

![11. FAQ](docs/images/bandeaux/11-faq.jpg)

## 11. FAQ

<details>
<summary><b>Claude ne répond pas.</b></summary>

Votre commentaire contient-il `@claude` ? Regardez l'onglet *Actions* : une exécution en rouge affiche la cause (jeton absent ou expiré, application Claude pas installée sur le dépôt…). Prévenez votre enseignant si besoin.

</details>
<details>
<summary><b>Claude refuse de coder.</b></summary>

Votre issue est sans doute incomplète : lisez son « Retour sur votre prompt », complétez l'issue, relancez-le.

</details>
<details>
<summary><b>Ma PR n'apparaît pas dans la liste.</b></summary>

L'onglet *Pull requests* affiche « 1 », mais la liste est vide ? Votre PR existe : la liste s'appuie sur la recherche de GitHub, qui peut avoir quelques minutes (parfois plus) de retard sur un dépôt tout neuf. En attendant, ouvrez-la directement par son adresse, `https://github.com/ECE-Lyon/<nom-du-dépôt>/pull/1` (le numéro de la PR à la fin), ou depuis le lien donné par Claude. Vérifiez aussi que la barre de filtre de la liste ne contient que `is:pr is:open`.

</details>
<details>
<summary><b>Les tests sont rouges juste après le passage de Claude.</b></summary>

C'est normal : ils vérifient les parties `TODO(etudiant)`. Votre travail, c'est de les faire passer au vert.

</details>
<details>
<summary><b>Un test échoue et je ne comprends pas.</b></summary>

Ouvrez le test : il est court. Refaites-le à la main, ajoutez des `printf` provisoires, ou utilisez le débogueur de CLion. Sinon : `@claude explique` avec le message exact.

</details>
<details>
<summary><b>« undefined reference » après le passage de Claude.</b></summary>

Rechargez CMake (*File → Reload CMake Project*) : CLion doit voir les nouveaux fichiers.

</details>
<details>
<summary><b>CMake : « La compilation d'Allegro a échoué ».</b></summary>

- **Sous Windows, avec « Windows port requires DirectInput » ou « Compilateur trop ancien »** : CLion utilise un vieux MinGW (souvent `C:\MinGW`). Dans CLion : *File → Settings → Build, Execution, Deployment → Toolchains*, choisissez le MinGW fourni avec CLion (*Toolset* : **Bundled MinGW**) et remontez-le en premier avec la flèche vers le haut. Puis supprimez `cmake-build-debug` et rechargez CMake (*File → Reload CMake Project*).
- **Sinon** : vérifiez la connexion Internet, supprimez `cmake-build-debug`, rechargez CMake. Si l'erreur revient, envoyez le message complet à votre enseignant.

</details>
<details>
<summary><b>« Merging is blocked » : impossible de fusionner la PR.</b></summary>

Une règle de protection de `main` n'est pas remplie : une approbation manque, les tests tournent encore ou échouent, ou la branche n'est pas à jour. GitHub dit laquelle sous le message ; le [guide Git, § 4](docs/guide-git.md#4-pull-requests--ouvrir-relire-fusionner) explique que faire dans chaque cas, et comment traiter les modifications demandées par un relecteur.

</details>
<details>
<summary><b>Le sujet a été corrigé : comment récupérer la correction dans notre dépôt ?</b></summary>

Votre dépôt ne reçoit pas les corrections du sujet tout seul. Suivez le [guide de mise à jour](docs/guide-mise-a-jour.md) : il explique comment récupérer les fichiers corrigés et liste toutes les mises à jour du sujet.

</details>
<details>
<summary><b>Le jeu s'arrête : « impossible de charger les polices ».</b></summary>

- **Si le dossier indiqué dans le message existe bien** (sur Mac ou sous Windows) : Allegro a été compilé sans la bibliothèque libpng, qui lit les images PNG. Les dépôts créés avant le 14 décembre 2026 ont ce problème : récupérez le `CMakeLists.txt` du sujet (il compile libpng lui-même) en suivant le [guide de mise à jour](docs/guide-mise-a-jour.md), puis rechargez CMake (*File → Reload CMake Project*) : Allegro se recompile tout seul. Relancez ensuite le jeu.
- **Si le dossier indiqué n'existe pas** (projet déplacé ou renommé après son premier chargement) : supprimez `cmake-build-debug` et rechargez CMake.
- **Si le chemin contient OneDrive, iCloud ou des caractères spéciaux** : poussez votre travail, puis clonez à nouveau le dépôt dans un dossier simple (par exemple `C:\projets\`).

</details>
<details>
<summary><b>On n'a plus de crédits Claude.</b></summary>

Une issue bien rédigée du premier coup coûte bien moins qu'aller-retour sur aller-retour. Avancez sur vos parties en attendant.

</details>
<details>
<summary><b>Un membre ne travaille pas.</b></summary>

Notez-le dans `SCRUM.md` et prévenez votre enseignant **avant** la date finale.

</details>
