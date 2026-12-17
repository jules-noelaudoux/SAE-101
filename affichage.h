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
 * @brief Détermine si une case est visible depuis la position du joueur pour un rayon donné.
 * @param ligneCase Indice de ligne de la case.
 * @param colCase Indice de colonne de la case.
 * @param joueur Position actuelle du joueur.
 * @param rayon Rayon de visibilité autour du joueur.
 * @return true si la case est dans le rayon de visibilité, false sinon.
 */
bool estCaseVisible (unsigned ligneCase, unsigned colCase,
                     const position & joueur, unsigned rayon);

/**
 * @brief Affiche la matrice 2D encadrée et colorée selon les paramètres.
 * @param mat Grille à afficher.
 * @param params Paramètres de symboles et couleurs.
 */
void showmatrice2D (const matrice2D & mat, const parametres & params);

/**
 * @brief Affiche la matrice 2D avec brouillard de guerre autour du joueur.
 * @param mat Grille à afficher.
 * @param joueur Position actuelle du joueur.
 * @param rayon Rayon de visibilité en cases.
 * @param params Paramètres de symboles et couleurs.
 */
void showmatrice2DBrouillard (const matrice2D & mat, const position & joueur,
                              unsigned rayon, const parametres & params);

/**
 * @brief Affiche les informations de partie (coups, cycle jour/nuit, touches).
 * @param nbCoups Nombre de coups effectués.
 * @param nuit true si la phase actuelle est la nuit.
 * @param rayon Rayon de visibilité actuel.
 * @param fogActif true si le brouillard de guerre est activé.
 * @param params Paramètres contenant les touches configurées.
 */
void afficherHUD (unsigned short nbCoups, bool nuit, unsigned rayon,
                  bool fogActif, const parametres & params);

/**
 * @brief Affiche le classement Top 10 des meilleurs scores.
 * @param listeScores Vecteur des scores triés.
 */
void afficherTop10 (const vector<score> & listeScores);

#endif // AFFICHAGE_H
