#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <vector>
#include "type.h"

/**
 * @brief Efface l'écran du terminal (séquence VT100).
 */
void clearScreen ();

/**
 * @brief Change la couleur d'affichage dans le terminal (séquence VT100).
 * @param coul Code couleur VT100.
 */
void couleur (const unsigned & coul);

/**
 * @brief Affiche la matrice 2D encadrée et colorée selon les paramètres.
 * @param mat Grille à afficher.
 * @param params Paramètres de symboles et couleurs.
 */
void showmatrice2D (const matrice2D & mat, const parametres & params);

/**
 * @brief Affiche le classement Top 10 des meilleurs scores.
 * @param listeScores Vecteur des scores triés.
 */
void afficherTop10 (const vector<score> & listeScores);

#endif // AFFICHAGE_H
