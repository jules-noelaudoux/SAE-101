#include "labyrinthe.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <random>
#include <stack>

using namespace std;

bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes)
{
    return (ordonnee > 0 && ordonnee < static_cast<int>(nbLignes) - 1 &&
            abscisse > 0 && abscisse < static_cast<int>(nbColonnes) - 1);
}

void genererLabyrinthe(matrice2D &labyrinthe, unsigned nbLignes, unsigned nbColonnes,
                       position &joueur, position &joueur2, position &drapeau)
{
    if (nbLignes < 5)
        nbLignes = 5;
    if (nbColonnes < 5)
        nbColonnes = 5;
    if (nbLignes % 2 == 0)
        ++nbLignes;
    if (nbColonnes % 2 == 0)
        ++nbColonnes;

    // 1. Initialiser toute la grille avec des murs
    labyrinthe.assign(nbLignes, ligne(nbColonnes, MUR));

    // Moteur aléatoire standard
    random_device generateurMateriel;
    mt19937 moteurAleatoire(generateurMateriel());

    // Déplacements cardinaux (haut, bas, gauche, droite) de 2 cases
    const int deltaOrdonnee[4] = {-2, 2, 0, 0};
    const int deltaAbscisse[4] = {0, 0, -2, 2};

    // 2. Point de départ pour creuser (abscisse = 1, ordonnee = 1)
    position depart = {1, 1};
    labyrinthe[depart.ordonnee][depart.abscisse] = CHEMIN;

    stack<position> pile;
    pile.push(depart);

    // 3. Boucle principale de retour sur trace (Backtracking)
    while (!pile.empty())
    {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions)
        {
            int nouvelleOrdonnee = static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir];
            int nouvelleAbscisse = static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir];

            // Si la case à distance 2 est valide et n'a pas encore été visitée (est un mur)
            if (estValide(nouvelleOrdonnee, nouvelleAbscisse, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleOrdonnee][nouvelleAbscisse] == MUR)
            {

                unsigned murOrdonnee = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir] / 2);
                unsigned murAbscisse = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir] / 2);

                // Abattre le mur intermédiaire
                labyrinthe[murOrdonnee][murAbscisse] = CHEMIN;

                // Ouvrir la nouvelle case
                position suivante = {
                    static_cast<unsigned>(nouvelleAbscisse),
                    static_cast<unsigned>(nouvelleOrdonnee)};
                labyrinthe[suivante.ordonnee][suivante.abscisse] = CHEMIN;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        // Si aucune direction n'est possible, on dépile
        if (!aAvance)
        {
            pile.pop();
        }
    }

    // 4. Placer les deux joueurs en haut (un de chaque côté)
    joueur = {1, 0};
    labyrinthe[joueur.ordonnee][joueur.abscisse] = kSymboleJoueur1;
    joueur2 = {nbColonnes - 2, 0};
    labyrinthe[joueur2.ordonnee][joueur2.abscisse] = kSymboleJoueur2;
     // La sortie est au milieu en bas (colonne impaire = toujours un passage au-dessus)
    unsigned milieu = nbColonnes / 2;
    if (milieu % 2 == 0) ++milieu;
    drapeau = {milieu, nbLignes - 1};
    labyrinthe[drapeau.ordonnee][drapeau.abscisse] = kSymboleArrivee;
}

bool initJeuFichier(const string &nomFichier,
                    matrice2D &mat,
                    position &posJoueur,
                    position &posJoueur2,
                    position &posDrapeau,
                    const parametres &params)
{
    ifstream ifs(nomFichier);
    if (!ifs.is_open())
    {
        cerr << "Erreur : impossible d'ouvrir le fichier " << nomFichier << endl;
        return false;
    }

    unsigned nbLignes = 0;
    unsigned nbColonnes = 0;
    bool lectureJoueur = false;
    bool lectureDrapeau = false;
    bool lectureJoueur2 = false;
    // Valeur hors grille : détecte un joueur2 absent du fichier
    posJoueur2 = {static_cast<unsigned>(-1), static_cast<unsigned>(-1)};
    bool grilleTrouvee = false;

    string ligneCourante;
    while (getline(ifs, ligneCourante))
    {
        if (!ligneCourante.empty() && ligneCourante.back() == '\r')
        {
            ligneCourante.pop_back();
        }

        if (ligneCourante == "grille:")
        {
            grilleTrouvee = true;
            break;
        }

        size_t posDeuxPoints = ligneCourante.find(':');
        if (posDeuxPoints == string::npos)
            continue;

        string cle = ligneCourante.substr(0, posDeuxPoints);
        string val = ligneCourante.substr(posDeuxPoints + 1);

        // Retirer les espaces autour de la clé
        while (!cle.empty() && cle.front() == ' ')
            cle.erase(cle.begin());

        if (cle == "nbLignes")
        {
            nbLignes = static_cast<unsigned>(stoi(val));
        }
        else if (cle == "nbColonnes")
        {
            nbColonnes = static_cast<unsigned>(stoi(val));
        }
        else if (cle == "joueur")
        {
            lectureJoueur = true;
            lectureJoueur = false;
            lectureDrapeau = false;
        }
        else if (cle == "joueur2") 
        { 
            lectureJoueur = false;
            lectureJoueur2 = true;
        }
        else if (cle == "drapeau")
        {
            lectureJoueur = false;
            lectureJoueur2 = false;
            lectureDrapeau = true;
        }
        else if (cle == "ordonnee")
        {
            unsigned y = static_cast<unsigned>(stoi(val));
            if (lectureJoueur)
                posJoueur.ordonnee = y;
            else if (lectureJoueur2) 
                posJoueur2.ordonnee = y;
            else if (lectureDrapeau)
                posDrapeau.ordonnee = y;
        }
        else if (cle == "abscisse")
        {
            unsigned x = static_cast<unsigned>(stoi(val));
            if (lectureJoueur)
                posJoueur.abscisse = x;
            else if (lectureDrapeau)
                posDrapeau.abscisse = x;
        }
    }

    if (!grilleTrouvee || nbLignes == 0 || nbColonnes == 0)
    {
        cerr << "Erreur : format YAML invalide dans " << nomFichier << endl;
        return false;
    }

    mat.assign(nbLignes, ligne(nbColonnes, params.symboleVide));
    for (unsigned i = 0; i < nbLignes; ++i)
    {
        if (!getline(ifs, ligneCourante))
        {
            cerr << "Erreur : nombre de lignes insuffisant dans la grille." << endl;
            return false;
        }
        if (!ligneCourante.empty() && ligneCourante.back() == '\r')
        {
            ligneCourante.pop_back();
        }
        if (ligneCourante.size() < 2)
        {
            cerr << "Erreur : indentation de grille invalide." << endl;
            return false;
        }
        string contenu = ligneCourante.substr(2);
        if (contenu.size() != nbColonnes)
        {
            cerr << "Erreur : la ligne " << i << " n'a pas " << nbColonnes << " colonnes." << endl;
            return false;
        }
        for (unsigned j = 0; j < nbColonnes; ++j)
        {
            if (contenu[j] == '#')
            {
                mat[i][j] = params.symboleMur;
            }
            else
            {
                mat[i][j] = params.symboleVide;
            }
        }
    }

    if (posJoueur.ordonnee >= nbLignes || posJoueur.abscisse >= nbColonnes ||
        posJoueur2.ordonnee >= nbLignes || posJoueur2.abscisse >= nbColonnes ||
        posDrapeau.ordonnee >= nbLignes || posDrapeau.abscisse >= nbColonnes)
    {
        cerr << "Erreur : joueur ou drapeau hors des limites de la grille." << endl;
        return false;
    }

    if (mat[posJoueur.ordonnee][posJoueur.abscisse] == params.symboleMur ||
        mat[posJoueur2.ordonnee][posJoueur2.abscisse] == params.symboleMur ||
        mat[posDrapeau.ordonnee][posDrapeau.abscisse] == params.symboleMur)
    {
        cerr << "Erreur : joueur ou drapeau place sur un mur." << endl;
        return false;
    }

    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur1;
    mat[posJoueur2.ordonnee][posJoueur2.abscisse] = params.symboleJoueur2;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
    return true;
}
