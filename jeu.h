#ifndef JEU_H
#define JEU_H

#include <map>
#include <string>
#include "type.h"

/**
 * @brief Charge une configuration depuis un fichier YAML, ou retourne configDefaut si absent.
 */
map<string, char> chargerConfigYAML (const string & nomFichier,
                                     const map<string, char> & configDefaut);

/**
 * @brief Initialise la structure parametres à partir d'un fichier YAML.
 */
void initParams (parametres & params, const string & nomFichierConfig);

/**
 * @brief Initialise une grille vide avec le joueur en haut à droite et le drapeau en bas à gauche.
 */
void initmat (matrice2D & mat, unsigned nbLigne, unsigned nbColumn,
              position & positionJoueur, position & posDrapeau);

/**
 * @brief Déplace le joueur 1 ou 2 selon la touche pressée en respectant les murs,les bords.
 * et l'autre joueur
 * @return true si le joueur a bougé, false sinon
 */
bool moveToken (matrice2D & mat, char deplacement, position & pos,
                unsigned short & nbCoup, const parametres & params, unsigned numJoueur);

/**
 * @brief Lit un caractère depuis l'entrée standard sans validation par Entrée et sans écho.
 */
char getch ();

#endif // JEU_H
