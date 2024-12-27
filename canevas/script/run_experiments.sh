#!/bin/bash

# OBJECTIF :
#
# Réaliser une campagne expérimentale sur une collection des instances.

# PARAMÈTRES DU SCRIPT :
#
# $1 nom du répertoire contenant la collection des instances
# $2 nom du fichier avec les résultats


# GESTION DE PARAMÈTRES
#
# Testez si le nombre de paramètres est correct et affichez un message dans
# le cas contraire.
# Assurez vous que le premier paramètre correspond bien à un répertoire.

# TODO
if [ "$#" -ne 2 ]; then
  echo "Erreur : Le nombre de paramètres est incorrect."
  exit 1
fi

if [ ! -d "$1" ]; then
  echo "Erreur : Le paramètre '$1' n'est pas un répertoire valide."
  exit 1
fi

# Affectation des paramètres aux variables.

# TODO
instance_dir="$1"
result_file="$2"


# EXÉCUTION DE L'EXPÉRIENCE
#
# Pour toutes les instances de la collection, exécutez le programme "./expe".
# Il faut choisir comme sommet de depart le premier sommet du graphe
# (2eme ligne de chaque fichier).
# Pour chaque exécution, vous devez écrire une ligne dans le fichier
# $out_filename avec 6 colonnes :
# Colonne 1 : nombre des sommets du graphe
# Colonne 2 : paramètre concernant la densité du graphe
# Colonne 3 : numéro de l'instance avec ces paramètres
# Colonnes 4-5 : résultats obtenus par l'exécution du programme "./expe"
# Les colonnes sont séparées par une espace.

# TODO
if [ ! -x "./expe" ]; then
  echo "Erreur : Le programme './expe' n'existe pas ou n'est pas exécutable."
  exit 1
fi

> "$out_filename"

# Parcourir tous les fichiers dans le répertoire des instances
for file in "$instance_dir"/*; do
  if [ -f "$file" ]; then
    # Lire les paramètres depuis le nom du fichier
    base_name=$(basename "$file")
    IFS="_" read -r nb_vertices density instance_number <<< "${base_name}"

    # Lire la deuxième ligne du fichier pour obtenir le sommet de départ
    start_vertex=$(sed -n '2p' "$file")

    # Exécuter le programme "./expe" avec le fichier et le sommet de départ
    result=$(./expe "$file" "$start_vertex")

    # Vérifier si le programme "./expe" s'est exécuté avec succès
    if [ $? -ne 0 ]; then
      echo "Erreur : Échec lors de l'exécution de './expe' sur l'instance $file."
      continue
    fi

    # Écrire les résultats dans le fichier de sortie
    echo "$nb_vertices $density $instance_number $result" >> "$out_filename"
  fi
done

echo "Les résultats ont été enregistrés dans : $out_filename"