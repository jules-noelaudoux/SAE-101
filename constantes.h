#ifndef CONSTANTES_H
#define CONSTANTES_H

#include <map>
#include <string>

using namespace std;

const unsigned KReset (0);
const unsigned KNoir (30);
const unsigned KRouge (31);
const unsigned KVert (32);
const unsigned KJaune (33);
const unsigned KBleu (34);
const unsigned KMagenta (35);
const unsigned KMAgenta (35);
const unsigned KCyan (36);

const unsigned KFReset (10);
const unsigned KFNoir (40);
const unsigned KFRouge (41);
const unsigned KFVert (42);
const unsigned KFJaune (43);
const unsigned KFBleu (44);
const unsigned KFMagenta (45);
const unsigned KFMAgenta (45);
const unsigned KFCyan (46);

const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kSymboleBrouillard = '?';
const char kEmpty          = ' ';
const char kMur            = '#';
constexpr char MUR         = '#';
constexpr char CHEMIN      = ' ';
constexpr char ENTREE      = 'E';
constexpr char SORTIE      = 'S';

const unsigned kDureeCycleJourNuit  = 10;
const unsigned kRayonVisibiliteJour = 3;
const unsigned kRayonVisibiliteNuit = 1;

const char kToucheHautDefaut   = 'z';
const char kToucheBasDefaut    = 's';
const char kToucheGaucheDefaut = 'a';
const char kToucheDroiteDefaut = 'e';

const string kFichierConfig = "config.yaml";
const string kFichierScores = "scores.yaml";

// Configuration par défaut
const map<string, char> kConfigDefaut = {
    {"toucheHaut",        kToucheHautDefaut},
    {"toucheBas",         kToucheBasDefaut},
    {"toucheGauche",      kToucheGaucheDefaut},
    {"toucheDroite",      kToucheDroiteDefaut},
    {"symboleJoueur",     kSymboleJoueur1},
    {"symboleDrapeau",    kSymboleArrivee},
    {"symboleBrouillard", kSymboleBrouillard}
};

#endif // CONSTANTES_H
