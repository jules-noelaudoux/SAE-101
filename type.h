#ifndef TYPE_H
#define TYPE_H

#include <string>
#include <vector>
#include "constantes.h"

using namespace std;

typedef vector<char> ligne;      // un type représentant une ligne de la grille
typedef vector<ligne> matrice2D; // un type représentant la grille

struct position {
    unsigned abscisse;
    unsigned ordonnee;
}; // un type représentant une coordonnée dans la grille

struct parametres {
    char toucheHaut   = kToucheHautDefaut;   // ex: 'z'
    char toucheBas    = kToucheBasDefaut;    // ex: 's'
    char toucheGauche = kToucheGaucheDefaut; // ex: 'a'
    char toucheDroite = kToucheDroiteDefaut; // ex: 'e'
    char symboleJoueur     = kSymboleJoueur1;
    char symboleDrapeau    = kSymboleArrivee;
    char symboleMur        = kMur;
    char symboleVide       = kEmpty;
    char symboleBrouillard = kSymboleBrouillard;
    unsigned couleurJoueur  = KRouge;
    unsigned couleurDrapeau = KBleu;
    unsigned couleurMur     = KMagenta;
};

struct score {
    string pseudo;
    unsigned nbCoups;
    string niveau; // ex: "niveau1.yaml" ou "Aleatoire 11x11"
};

#endif // TYPE_H
