
#include "Catalogue.hpp"
#include "Cell.hpp"


void Catalogue::Ajouter(Cell* c){
    c->next = NULL;
    if (listeTrajet.head == NULL) {
        listeTrajet.head = c;
    } else {
        Cell* cur = listeTrajet.head;
        while (cur->next != NULL) cur = cur->next;
        cur->next = c;
    }
    nbEl++;
}

 void Catalogue::Rechercher(string dep, string arr)  {
        Cell* current = listeTrajet.head;
        int nbTrouves = 0;
    
        while (current != nullptr) {
            if (current->data->GetDepart() == dep &&
                current->data->GetDestination() == arr) {
                ++nbTrouves;
                cout << "Parcours " << nbTrouves << " : ";
                current->data->Afficher();
                cout << endl;
            }
            current = current->next;
        }
    
        if (nbTrouves == 0) {
            cout << "Aucun parcours trouve entre " << dep << " et " << arr << "." << endl;
        }
    }

bool Catalogue::estVilleVisitee(string ville,
                                    string depInitial,
                                    string arrFinal,
                                    Trajet** chemin,
                                    int profondeur) {
        // Atteindre la destination finale est autorisé (la récursion s'arrêtera juste après)
        if (ville == arrFinal) {
            return false;
        }
        // Éviter de repasser par la ville de départ en cours de route
        if (ville == depInitial) {
            return true;
        }
        // Éviter de repasser par une escale déjà traversée
        for (int i = 0; i < profondeur; ++i) {
            if (chemin[i]->GetDestination() == ville) {
                return true;
            }
        }
        return false;
    }
    
    void Catalogue::rechercherAvanceeRec(string villeCourante,
                                         string arr,
                                         Trajet** chemin,
                                         int profondeur,
                                         bool* utilises,
                                         int& nbSolutions) {
        // Cas d'arrêt : on a atteint la destination avec au moins 1 trajet
        if (villeCourante == arr && profondeur > 0) {
            ++nbSolutions;
            cout << "Parcours " << nbSolutions << " :" << endl;
            for (int i = 0; i < profondeur; ++i) {
                cout << "  " << (i + 1) << ". ";
                chemin[i]->Afficher();
            }
            cout << endl;
            return;
        }
    
        string depInitial = (profondeur > 0) ? chemin[0]->GetDepart() : villeCourante;
        Cell* current = listeTrajet.head;
        int idx = 0;
    
        while (current != nullptr) {
            Trajet* t = current->data;
    
            if (!utilises[idx] && t->GetDepart() == villeCourante) {
                string prochaineVille = t->GetDestination();
    
                if (!estVilleVisitee(prochaineVille, depInitial, arr, chemin, profondeur)) {
                    utilises[idx] = true;
                    chemin[profondeur] = t;
    
                    rechercherAvanceeRec(prochaineVille, arr, chemin,
                                         profondeur + 1, utilises, nbSolutions);
    
                    utilises[idx] = false; // backtracking
                }
            }
    
            current = current->next;
            ++idx;
        }
    }
    
    void Catalogue::RechercherAvancee(string dep, string arr) {
        if (listeTrajet.head == nullptr || nbEl <= 0) {
            cout << "Le catalogue est vide." << endl;
            return;
        }
    
        Trajet** chemin = new Trajet*[nbEl];
        bool* utilises = new bool[nbEl](); // () initialise tout à false
        int nbSolutions = 0;
    
        rechercherAvanceeRec(dep, arr, chemin, 0, utilises, nbSolutions);
    
        if (nbSolutions == 0) {
            cout << "Aucun parcours trouve entre " << dep << " et " << arr << "." << endl;
        }
    
        delete[] chemin;
        delete[] utilises;
    }



void Catalogue::afficher(){
    Cell* current = listeTrajet.head;
    while (current != nullptr){
        current->data->Afficher();
        current = current->next;
    }  
}

