#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include <string>
#include "type.h"

/**
 * @brief Vérifie si la cellule cible est dans les limites intérieures du labyrinthe.
 */
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);

/**
 * @brief Génère un labyrinthe aléatoire et place le joueur et le drapeau.
 */
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes,
                       position& joueur, position& joueur2, position& drapeau);

/**
 * @brief Charge un niveau depuis un fichier YAML et valide sa cohérence.
 * @return true si le chargement et la validation ont réussi, false sinon.
 */
bool initJeuFichier (const string & nomFichier,
                     matrice2D & mat,
                     position & posJoueur,
                     position & posJoueur2,
                     position & posDrapeau,
                     const parametres & params);

#endif // LABYRINTHE_H
