#include "jeu.h"
#include <cctype>
#include <fstream>
#include <termios.h>
#include <unistd.h>

using namespace std;

map<string, char> chargerConfigYAML (const string & nomFichier,
                                     const map<string, char> & configDefaut) {
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        return configDefaut;
    }

    map<string, char> resultat = configDefaut;
    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        size_t posDeuxPoints = ligneCourante.find(':');
        if (posDeuxPoints == string::npos) continue;

        string cle = ligneCourante.substr(0, posDeuxPoints);
        string reste = ligneCourante.substr(posDeuxPoints + 1);

        while (!cle.empty() && (cle.back() == ' ' || cle.back() == '\t')) {
            cle.pop_back();
        }
        for (char c : reste) {
            if (c != ' ' && c != '\t' && c != '\r') {
                resultat[cle] = c;
                break;
            }
        }
    }
    return resultat;
}

void initParams (parametres & params, const string & nomFichierConfig) {
    map<string, char> cfg = chargerConfigYAML(nomFichierConfig, kConfigDefaut);
    params.toucheHaut     = cfg["toucheHaut"];
    params.toucheBas      = cfg["toucheBas"];
    params.toucheGauche   = cfg["toucheGauche"];
    params.toucheDroite   = cfg["toucheDroite"];
    params.toucheHautJ2     = cfg["toucheHautJ2"];
    params.toucheBasJ2      = cfg["toucheBasJ2"];
    params.toucheGaucheJ2   = cfg["toucheGaucheJ2"];
    params.toucheDroiteJ2   = cfg["toucheDroiteJ2"];
    params.symboleJoueur1  = cfg["symboleJoueur1"];
    params.symboleDrapeau = cfg["symboleDrapeau"];
    params.symboleJoueur2  = cfg["symboleJoueur2"];
}

void initmat (matrice2D & mat, unsigned nbLigne, unsigned nbColumn,
              position & positionJoueur, position & posDrapeau) {
    positionJoueur.abscisse = nbColumn - 1;
    positionJoueur.ordonnee = 0;

    posDrapeau.abscisse = 0;
    posDrapeau.ordonnee = nbLigne - 1;

    mat.resize(nbLigne, ligne(nbColumn, kEmpty));
    mat[positionJoueur.ordonnee][positionJoueur.abscisse] = kSymboleJoueur1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = kSymboleArrivee;
}

bool moveToken(matrice2D & mat, char deplacement, position & pos, unsigned short & nbCoup, const parametres & params, unsigned numJoueur) {
    const bool j1 = (numJoueur == 1);
    const char haut = j1 ? params.toucheHaut : params.toucheHautJ2;
    const char bas = j1 ? params.toucheBas : params.toucheBasJ2;
    const char gauche = j1 ? params.toucheGauche : params.toucheGaucheJ2;
    const char droite = j1 ? params.toucheDroite : params.toucheDroiteJ2;
    const char symbole = j1 ? params.symboleJoueur1 : params.symboleJoueur2;
    const char adverse = j1 ? params.symboleJoueur2 : params.symboleJoueur1;
    unsigned nouvelleX = pos.abscisse;
    unsigned nouvelleY = pos.ordonnee;
    char touche = tolower(deplacement);
    
    if (touche == tolower(gauche)) {
        if (pos.abscisse > 0) --nouvelleX;
    } else if (touche == tolower(haut)) {
        if (pos.ordonnee > 0) --nouvelleY;
    } else if (touche == tolower(droite)) {
        if (pos.abscisse < mat[0].size() - 1) ++nouvelleX;
    } else if (touche == tolower(bas)) {
        if (pos.ordonnee < mat.size() - 1) ++nouvelleY;
    } else {
        return false;
    }
    
    if ((nouvelleX != pos.abscisse || nouvelleY != pos.ordonnee) && mat[nouvelleY][nouvelleX] != params.symboleMur && mat[nouvelleY][nouvelleX] != adverse) {
        mat[pos.ordonnee][pos.abscisse] = params.symboleVide;
        pos.abscisse = nouvelleX;
        pos.ordonnee = nouvelleY;
        mat[pos.ordonnee][pos.abscisse] = symbole;
        ++nbCoup;
        return true;
    }
    return false;
}


char getch () {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio);
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);

    if (read(STDIN_FILENO, &buf, 1) <= 0) {
        buf = 0;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);
    return buf;
}
