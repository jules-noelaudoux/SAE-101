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
 * @brief Déplace le joueur selon la touche pressée en respectant les murs et les bords.
 */
void moveToken (matrice2D & mat, char deplacement, position & pos,
                unsigned short & nbCoup, const parametres & params);

/**
 * @brief Lit un caractère depuis l'entrée standard sans validation par Entrée et sans écho.
 */
char getch ();
/**
 * @brief mouvementEnnemi
 * @param mat
 * @param ennemi
 * @param joueur
 * @param params
 */
void mouvementEnnemi(matrice2D & mat, position & ennemi, position & joueur, const parametres & params);

#endif // JEU_H
