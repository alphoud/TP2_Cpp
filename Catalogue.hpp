#pragma once

#include <iostream>
#include <string>
#include "Liste.hpp"
using namespace std;

class Catalogue {
    protected:
    Liste listeTrajet;
    int nbEl;

    public:
    Catalogue(Liste l, int n): listeTrajet(l), nbEl(n){};
    Liste getListeTrajet(){
        return this->listeTrajet;
    }
    void Ajouter(Cell* tr);
    void Rechercher(string dep, string arr);
    void construire();
    void RechercherAvancee(string dep, string arr);
    void afficher();

    private:
            bool estVilleVisitee(string ville,
                                 string depInitial,
                                 string arrFinal,
                                 Trajet** chemin,
                                 int profondeur);
    
            void rechercherAvanceeRec(string villeCourante,
                                      string arr,
                                      Trajet** chemin,
                                      int profondeur,
                                      bool* utilises,
                                      int& nbSolutions);
};
