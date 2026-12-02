#include "Catalogue.hpp"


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

void Catalogue::Rechercher(string dep, string arr) {
    for (int i=0; i<nbEl; i++){
        if (listeTrajet)
    }
}