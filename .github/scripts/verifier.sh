#!/usr/bin/env bash
# Vérification du projet, utilisée par GitHub Actions et par Claude.
#   1. Compile chaque fichier tests/test_*.c avec toute la logique (logique/*.c), SANS Allegro,
#      puis lance le programme de test obtenu.
#   2. Si le moteur existe et qu'Allegro est installé, vérifie que le jeu complet compile.
# Code de retour : 0 si tout est bon, 1 sinon.
# Vous pouvez aussi le lancer chez vous (Git Bash, macOS, Linux) : bash .github/scripts/verifier.sh

set -u
shopt -s nullglob

OPTIONS="-std=c99 -Wall -Wextra -g"
SORTIE="build_ci"
mkdir -p "$SORTIE"

logique=(logique/*.c)
tests=(tests/test_*.c)
echec=0

# ---------- 1. Tests de la logique ----------
if [ ${#tests[@]} -eq 0 ]; then
  echo "Aucun fichier tests/test_*.c pour le moment : rien à tester."
fi

for fichier in "${tests[@]}"; do
  nom=$(basename "$fichier" .c)
  echo ""
  echo "=== $nom ==="
  if ! gcc $OPTIONS -I logique -I tests "${logique[@]}" "$fichier" -o "$SORTIE/$nom" -lm; then
    echo "❌ $nom : ERREUR DE COMPILATION (lisez les messages de gcc ci-dessus)"
    echec=1
    continue
  fi
  if "./$SORTIE/$nom"; then
    echo "✅ $nom : tous les tests passent"
  else
    echo "❌ $nom : des tests échouent (détails ci-dessus)"
    echec=1
  fi
done

# ---------- 2. Compilation du jeu complet ----------
moteur=(moteur/*.c)
if [ -f main.c ] && [ ${#moteur[@]} -gt 0 ] && command -v pkg-config >/dev/null && pkg-config --exists allegro-5; then
  modules=()
  # Les mêmes modules que CMakeLists.txt (aucun autre n'est compilé sur les machines des étudiants)
  for m in allegro-5 allegro_main-5 allegro_primitives-5 allegro_image-5 allegro_font-5 allegro_ttf-5; do
    pkg-config --exists "$m" && modules+=("$m")
  done
  echo ""
  echo "=== Compilation du jeu complet ==="
  # shellcheck disable=SC2046
  if gcc $OPTIONS -I logique -I moteur main.c "${moteur[@]}" "${logique[@]}" -o "$SORTIE/jeu" \
       $(pkg-config --cflags --libs "${modules[@]}") -lm; then
    echo "✅ Le jeu compile"
  else
    echo "❌ Le jeu ne compile pas"
    echec=1
  fi
fi

echo ""
if [ $echec -eq 0 ]; then
  echo "🎉 Vérification réussie"
else
  echo "⛔ Vérification échouée"
fi
exit $echec
