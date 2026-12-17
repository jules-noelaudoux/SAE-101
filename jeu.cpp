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
    params.toucheHaut        = cfg["toucheHaut"];
    params.toucheBas         = cfg["toucheBas"];
    params.toucheGauche      = cfg["toucheGauche"];
    params.toucheDroite      = cfg["toucheDroite"];
    params.symboleJoueur     = cfg["symboleJoueur"];
    params.symboleDrapeau    = cfg["symboleDrapeau"];
    params.symboleBrouillard = cfg["symboleBrouillard"];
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

void moveToken(matrice2D & mat, char deplacement, position & pos, unsigned short & nbCoup, const parametres & params) {
    unsigned nouvelleX = pos.abscisse;
    unsigned nouvelleY = pos.ordonnee;
    char touche = tolower(deplacement);
    
    if (touche == tolower(params.toucheGauche)) {
        if (pos.abscisse > 0) --nouvelleX;
    } else if (touche == tolower(params.toucheHaut)) {
        if (pos.ordonnee > 0) --nouvelleY;
    } else if (touche == tolower(params.toucheDroite)) {
        if (pos.abscisse < mat[0].size() - 1) ++nouvelleX;
    } else if (touche == tolower(params.toucheBas)) {
        if (pos.ordonnee < mat.size() - 1) ++nouvelleY;
    } else {
        return;
    }
    
    if ((nouvelleX != pos.abscisse || nouvelleY != pos.ordonnee) && mat[nouvelleY][nouvelleX] != params.symboleMur) {
        mat[pos.ordonnee][pos.abscisse] = params.symboleVide;
        pos.abscisse = nouvelleX;
        pos.ordonnee = nouvelleY;
        mat[pos.ordonnee][pos.abscisse] = params.symboleJoueur;
        ++nbCoup;
    }
}

bool estNuit (unsigned short nbCoups) {
    if (kDureeCycleJourNuit == 0) return false;
    return ((nbCoups / kDureeCycleJourNuit) % 2) == 1;
}

unsigned calculerRayonVisibilite (unsigned short nbCoups) {
    if (estNuit(nbCoups)) {
        return kRayonVisibiliteNuit;
    }
    return kRayonVisibiliteJour;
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
