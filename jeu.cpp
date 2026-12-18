#include "jeu.h"
#include <cctype>
#include <fstream>
#include <termios.h>
#include <unistd.h>
#include <random>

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
    params.symboleJoueur  = cfg["symboleJoueur"];
    params.symboleDrapeau = cfg["symboleDrapeau"];
    params.symboleEnnemi  = cfg["symboleEnnemi"];
}

void initmat (matrice2D & mat, unsigned nbLigne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau , position & posEnnemi) {
    positionJoueur.abscisse = nbColumn - 1;
    positionJoueur.ordonnee = 0;

    posDrapeau.abscisse = 0;
    posDrapeau.ordonnee = nbLigne - 1;

    posEnnemi.abscisse=0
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

void mouvementEnnemi(matrice2D & mat, position & ennemi, position & joueur, const parametres & params){

    unsigned nouvelleX_Ennemi=ennemi.abscisse;
    unsigned nouvelleY_Ennemi=ennemi.ordonnee;
    while(ennemi.abscisse !=joueur.abscisse && ennemi.ordonnee != joueur.ordonnee){
        unsigned int deplacement=rand()%4+1;
        if(deplacement == 1){
            if(mat[ennemi.ordonnee][ennemi.abscisse-1] == params.symboleVide){
                nouvelleX_Ennemi-=1;// si le deplacement vaut 1 alors si il n y a pas de mur alors  l ennemi avance
            }
        }
        if(deplacement == 2){
            if(mat[ennemi.ordonnee][ennemi.abscisse+1]  == params.symboleVide){
                nouvelleX_Ennemi+=1;
            }
        }
        if(deplacement == 3){
            if(mat[ennemi.ordonnee-1][ennemi.abscisse] == params.symboleVide){
                nouvelleY_Ennemi-=1;
            }
        }
        if(deplacement==4){
            if(mat[ennemi.ordonnee+1][ennemi.abscisse] == params.symboleVide){
                nouvelleY_Ennemi+=1;
            }
        }
        //if(nouvelleX_Ennemi !=ennemi.abscisse
        if ((nouvelleX_Ennemi != ennemi.abscisse || nouvelleY_Ennemi != ennemi.ordonnee) && mat[nouvelleY_Ennemi][nouvelleX_Ennemi] != params.symboleMur) {
            mat[ennemi.ordonnee][ennemi.abscisse] = params.symboleVide;
            ennemi.abscisse = nouvelleX_Ennemi;
            ennemi.ordonnee = nouvelleY_Ennemi;
            mat[ennemi.ordonnee][ennemi.abscisse] = params.symboleEnnemi;

        }
    }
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
