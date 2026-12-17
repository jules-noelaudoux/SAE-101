#include "affichage.h"
#include <iostream>

using namespace std;

void clearScreen () {
    cout << "\033[H\033[2J";
}

void couleur (const unsigned & coul) {
    cout << "\033[" << coul << "m";
}

void showmatrice2D (const matrice2D & mat, const parametres & params) {
    if (mat.empty()) return;

    cout << string(mat[0].size() + 2, '-') << endl;

    for (const ligne & l : mat) {
        cout << '|';
        for (const char & c : l) {
            if (c == params.symboleJoueur1) {
                couleur(params.couleurJoueur);
                cout << c;
                couleur(KReset);
            } else if (c == params.symboleJoueur2) { 
                couleur(params.couleurJoueur2);
                cout << c;
                couleur(KReset);
            } else if (c == params.symboleDrapeau) {
                couleur(params.couleurDrapeau);
                cout << c;
                couleur(KReset);
            } else if (c == params.symboleMur) {
                couleur(params.couleurMur);
                cout << c;
                couleur(KReset);
            } else {
                cout << c;
            }
        }
        cout << '|' << endl;
    }

    cout << string(mat[0].size() + 2, '-') << endl;
}

void afficherTop10 (const vector<score> & listeScores) {
    cout << "=== TOP 10 DES SCORES ===" << endl;
    if (listeScores.empty()) {
        cout << "Aucun score enregistre pour le moment." << endl;
        return;
    }

    for (size_t i = 0; i < listeScores.size(); ++i) {
        if (i == 0) couleur(KJaune);
        cout << (i + 1) << ". " << listeScores[i].pseudo
             << " - " << listeScores[i].nbCoups << " coups"
             << " (" << listeScores[i].niveau << ")" << endl;
        if (i == 0) couleur(KReset);
    }
}
