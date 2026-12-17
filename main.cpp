#include <iostream>
#include <limits>
#include <string>
#include "affichage.h"
#include "constantes.h"
#include "jeu.h"
#include "labyrinthe.h"
#include "scores.h"
#include "type.h"

using namespace std;

void ppal (matrice2D & mat, position & joueur, position & joueur2, position & drapeau,
           const parametres & params, const string & nomNiveau) {
    unsigned short nbCoups1 (0);
    unsigned short nbCoups2 (0);
    unsigned tour (1); // joueur dont c'est le tour
    unsigned gagnant (0); // 0 = personne pour l'instant

    clearScreen();
    while (gagnant == 0) {
        showmatrice2D(mat, params);
        cout << "Au tour du joueur " << tour << endl;
        char deplacement = getch();
        if (deplacement == '\0') break;

        position & pos = (tour == 1) ? joueur : joueur2;
        unsigned short & nbCoups = (tour == 1) ? nbCoups1 : nbCoups2;
        
        // On change de tour seulement si le joueur a vraiment bougé
        if (moveToken(mat, deplacement, pos, nbCoups, params, tour)) {
            if (pos.abscisse == drapeau.abscisse && pos.ordonnee == drapeau.ordonnee)
                gagnant = tour;
            else
                tour = (tour == 1) ? 2 : 1;
        }  
        clearScreen();
    }

    showmatrice2D(mat, params);
    if (gagnant != 0) {
        unsigned short nbCoups = (gagnant == 1) ? nbCoups1 : nbCoups2;
        cout << "Le joueur " << gagnant << " a gagne en " << nbCoups << " coups." << endl;
        string pseudo;
        cout << "Entrez votre pseudo (sans espace) : ";
        cin >> pseudo;

        vector<score> listeScores = chargerScores(kFichierScores);
        ajouterScore(listeScores, {pseudo, nbCoups, nomNiveau});
        sauvegarderScores(kFichierScores, listeScores);

        cout << endl;
        afficherTop10(listeScores);
        cout << endl;
    }
}

int main () {
    parametres params;
    initParams(params, kFichierConfig);

    int choix = -1;
    while (choix != 0) {
        cout << "=== CAPTURE THE FLAG ===" << endl;
        cout << "1. Labyrinthe aleatoire" << endl;
        cout << "2. Charger un niveau YAML" << endl;
        cout << "3. Afficher le Top 10" << endl;
        cout << "0. Quitter" << endl;
        cout << "Votre choix : ";

        if (!(cin >> choix)) {
            break;
        }

        if (choix == 1) {
            size_t taille;
            cout << "Entrer la taille du labyrinthe : ";
            if (!(cin >> taille)) break;

            matrice2D grille;
            position joueur;
            position joueur2;
            position drapeau;
            unsigned nbLignes = (taille / 2 > 1) ? static_cast<unsigned>(taille / 2 - 1) : 5;
            unsigned nbColonnes = static_cast<unsigned>(taille + 1);
            genererLabyrinthe(grille, nbLignes, nbColonnes, joueur, joueur2, drapeau);

            string nomNiveau = "Aleatoire " + to_string(grille.size()) + "x" + to_string(grille[0].size());
            ppal(grille, joueur, joueur2, drapeau, params, nomNiveau);
        } else if (choix == 2) {
            string nomFichier;
            cout << "Nom du fichier YAML (ex: niveau1.yaml) : ";
            cin >> nomFichier;

            matrice2D grille;
            position joueur;
            position joueur2;
            position drapeau;
            if (initJeuFichier(nomFichier, grille, joueur, joueur2, drapeau, params)) {
                ppal(grille, joueur, joueur2, drapeau, params, nomFichier);
            }
        } else if (choix == 3) {
            vector<score> listeScores = chargerScores(kFichierScores);
            afficherTop10(listeScores);
            cout << endl;
        }
    }

    return 0;
}
