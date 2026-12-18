    #include "scores.h"
#include <algorithm>
#include <fstream>

using namespace std;

vector<score> chargerScores (const string & nomFichier) {
    vector<score> listeScores;
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        return listeScores;
    }

    score courant;
    bool enCours = false;
    string ligneCourante;

    while (getline(ifs, ligneCourante)) {
        if (!ligneCourante.empty() && ligneCourante.back() == '\r') {
            ligneCourante.pop_back();
        }

        size_t posDeuxPoints = ligneCourante.find(':');
        if (posDeuxPoints == string::npos) continue;

        string cle = ligneCourante.substr(0, posDeuxPoints);
        string val = ligneCourante.substr(posDeuxPoints + 1);
        while (!val.empty() && (val.front() == ' ' || val.front() == '\t')) {
            val.erase(val.begin());
        }

        if (cle.find("pseudo") != string::npos) {
            if (enCours) {
                listeScores.push_back(courant);
            }
            courant = score();
            courant.pseudo = val;
            enCours = true;
        } else if (cle.find("nbCoups") != string::npos && enCours) {
            courant.nbCoups = stoi(val);
        } else if (cle.find("niveau") != string::npos && enCours) {
            courant.niveau = val;
        }
    }

    if (enCours) {
        listeScores.push_back(courant);
    }
    return listeScores;
}

void ajouterScore (vector<score> & listeScores, const score & nouveauScore) {
    listeScores.push_back(nouveauScore);
    sort(listeScores.begin(), listeScores.end(), [](const score & a, const score & b) {
        return a.nbCoups < b.nbCoups;
    });
    if (listeScores.size() > 10) {
        listeScores.resize(10);
    }
}

bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores) {
    ofstream ofs(nomFichier);
    if (!ofs.is_open()) {
        return false;
    }

    ofs << "scores:" << endl;
    for (const score & s : listeScores) {
        ofs << "  - pseudo: " << s.pseudo << endl;
        ofs << "    nbCoups: " << s.nbCoups << endl;
        ofs << "    niveau: " << s.niveau << endl;
    }
    return true;
}
