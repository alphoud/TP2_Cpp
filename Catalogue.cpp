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

/* void Catalogue::Rechercher(string dep, string arr) {
    Cell* current = listeTrajet.head;
    while (current->next != NULL){
        if ((current->data).Depart == dep) break;
        else current = current->next;
    }

    if 


    for (int i=0; i<nbEl; i++){
        if (listeTrajet)
    }
} */

void Catalogue::afficher(){
    Cell* current = listeTrajet.head;
    while (current != NULL){
        current->data->Afficher();
        current = current->next;
    }  
}
