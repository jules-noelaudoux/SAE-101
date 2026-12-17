#include "affichage.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>

using namespace std;

void clearScreen () {
    cout << "\033[H\033[2J";
}

void couleur (const unsigned & coul) {
    cout << "\033[" << coul << "m";
}

bool estCaseVisible (unsigned ligneCase, unsigned colCase,
                     const position & joueur, unsigned rayon) {
    int dx = abs(static_cast<int>(colCase) - static_cast<int>(joueur.abscisse));
    int dy = abs(static_cast<int>(ligneCase) - static_cast<int>(joueur.ordonnee));
    return static_cast<unsigned>(max(dx, dy)) <= rayon;
}

static void afficherCase (char c, const parametres & params) {
    if (c == params.symboleJoueur) {
        couleur(params.couleurJoueur);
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

void showmatrice2D (const matrice2D & mat, const parametres & params) {
    if (mat.empty() || mat[0].empty()) return;

    cout << string(mat[0].size() + 2, '-') << endl;

    for (const ligne & l : mat) {
        cout << '|';
        for (const char & c : l) {
            afficherCase(c, params);
        }
        cout << '|' << endl;
    }

    cout << string(mat[0].size() + 2, '-') << endl;
}

void showmatrice2DBrouillard (const matrice2D & mat, const position & joueur,
                              unsigned rayon, const parametres & params) {
    if (mat.empty() || mat[0].empty()) return;

    cout << string(mat[0].size() + 2, '-') << endl;

    for (unsigned i = 0; i < mat.size(); ++i) {
        cout << '|';
        for (unsigned j = 0; j < mat[i].size(); ++j) {
            if (estCaseVisible(i, j, joueur, rayon)) {
                afficherCase(mat[i][j], params);
            } else {
                cout << params.symboleBrouillard;
            }
        }
        cout << '|' << endl;
    }

    cout << string(mat[0].size() + 2, '-') << endl;
}

void afficherHUD (unsigned short nbCoups, bool nuit, unsigned rayon,
                  bool fogActif, const parametres & params) {
    cout << "Coups : " << nbCoups;
    if (fogActif) {
        unsigned coupsRestants = kDureeCycleJourNuit - (nbCoups % kDureeCycleJourNuit);
        cout << " | Moment : ";
        if (nuit) {
            couleur(KCyan);
            cout << "NUIT";
        } else {
            couleur(KJaune);
            cout << "JOUR";
        }
        couleur(KReset);
        cout << " (rayon " << rayon << ", bascule dans " << coupsRestants
             << (coupsRestants > 1 ? " coups)" : " coup)");
    }
    cout << endl;
    cout << "Touches : " << params.toucheHaut << " (haut), "
         << params.toucheBas << " (bas), "
         << params.toucheGauche << " (gauche), "
         << params.toucheDroite << " (droite)" << endl;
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
