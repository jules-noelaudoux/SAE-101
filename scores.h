#ifndef SCORES_H
#define SCORES_H

#include <string>
#include <vector>
#include "type.h"

/**
 * @brief Charge la liste des scores depuis un fichier YAML (retourne un vecteur vide si absent).
 */
vector<score> chargerScores (const string & nomFichier);

/**
 * @brief Ajoute un score, trie par ordre croissant de nbCoups et garde au plus 10 scores.
 */
void ajouterScore (vector<score> & listeScores, const score & nouveauScore);

/**
 * @brief Sauvegarde la liste des scores dans un fichier YAML.
 */
bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores);

#endif // SCORES_H
