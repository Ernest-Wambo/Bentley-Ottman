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
    echo "Erreur : Utilisation incorrecte. Syntaxe : $0 <repertoire_instances> <fichier_resultats>"
    echo "Exemple : $0 collection resultats.txt"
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

# Vérifier que le répertoire contient des fichiers
if [ -z "$(ls -A "$instance_dir")" ]; then
    echo "Erreur : Le répertoire des instances est vide."
    exit 1
fi

> "$result_file"
#fonction de traitement des erreurs
for file in "$instance_dir"/*; do
    # Vérifier que c'est un fichier
    if [ ! -f "$file" ]; then
        continue
    fi

# Extraire les paramètres du nom de fichier
    filename=$(basename "$file")

    # Vérification du format du nom de fichier
    if [[ ! "$filename" =~ ^[0-9]+_[0-9]+_[0-9]+$ ]]; then
        log_error "Format de nom de fichier incorrect : $filename"
        continue
    fi

    # Décomposer le nom de fichier
    IFS='_' read -r nb_vertices density instance_number <<< "$filename"

    # Vérifier le contenu du fichier
    if [ ! -s "$file" ]; then
        log_error "Fichier vide : $file"
        continue
    fi

    # Récupérer le sommet de départ (2ème ligne du fichier)
    start_vertex=$(sed -n '2p' "$file")

    # Vérifier que le sommet de départ est valide
    if [ -z "$start_vertex" ]; then
        log_error "Impossible de lire le sommet de départ dans $file"
        continue
    fi

    # Exécution du programme et capture des résultats
    set -o pipefail
    result=$(./expe "$file" "$start_vertex" 2>/dev/null)
    execution_status=$?

    # Vérifier le statut de l'exécution
    if [ $execution_status -ne 0 ]; then
        log_error "Échec de l'exécution pour $file"
        continue
    fi

    # Vérifier que le résultat n'est pas vide
    if [ -z "$result" ]; then
        log_error "Résultat vide pour $file"
        continue
    fi

    # Écrire les résultats dans le fichier
    echo "$nb_vertices $density $instance_number $result" >> "$result_file"
done

# Vérifier que des résultats ont été générés
if [ ! -s "$result_file" ]; then
    echo "Aucun résultat n'a pu être généré."
    exit 1
fi

echo "Campagne expérimentale terminée. Résultats enregistrés dans : $result_file"
echo "Les résultats ont été enregistrés dans : $out_filename"