#include <iostream>
#include <limits>
#include <string>
#include "affichage.h"
#include "constantes.h"
#include "jeu.h"
#include "labyrinthe.h"
#include "scores.h"
#include "type.h"
#include "audio.h"

using namespace std;

void ppal (matrice2D & mat, position & joueur, position & drapeau,
           const parametres & params, const string & nomNiveau) {
    unsigned short nbCoups (0);

    clearScreen();
    while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
        showmatrice2D(mat, params);
        char deplacement = getch();
        if (deplacement == '\0') break;

        moveToken(mat, deplacement, joueur, nbCoups, params);

        clearScreen();
    }

    showmatrice2D(mat, params);
    if (joueur.abscisse == drapeau.abscisse && joueur.ordonnee == drapeau.ordonnee) {
        playSound(":/assets/angry.mp3");

        cout << "Vous avez gagne en " << nbCoups << " coups." << endl;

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
    initAudio();

    playMusic("assets/menu.mp3"); // Démarre la musique du menu en boucle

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
            position drapeau;
            unsigned nbLignes = (taille / 2 > 1) ? static_cast<unsigned>(taille / 2 - 1) : 5;
            unsigned nbColonnes = static_cast<unsigned>(taille + 1);
            genererLabyrinthe(grille, nbLignes, nbColonnes, joueur, drapeau);

            string nomNiveau = "Aleatoire " + to_string(grille.size()) + "x" + to_string(grille[0].size());

            stopMusic(); // Coupe la musique du menu pendant la partie
            ppal(grille, joueur, drapeau, params, nomNiveau);
            playMusic("assets/menu.mp3"); // Relance la musique au retour dans le menu

        } else if (choix == 2) {
            string nomFichier;
            cout << "Nom du fichier YAML (ex: niveau1.yaml) : ";
            cin >> nomFichier;

            matrice2D grille;
            position joueur;
            position drapeau;
            if (initJeuFichier(nomFichier, grille, joueur, drapeau, params)) {
                stopMusic();
                ppal(grille, joueur, drapeau, params, nomFichier);
                playMusic("assets/menu.mp3");
            }
        } else if (choix == 3) {
            vector<score> listeScores = chargerScores(kFichierScores);
            afficherTop10(listeScores);
            cout << endl;
        }
    }

    uninitAudio();
    return 0;
}
