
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
    while (current != nullptr){
        if (current->data->GetDepart() == dep) break;
        else current = current->next;
    }

    if (current->data->GetDestination() == arr) return;
    else{
        if ((current->data)->GetDestination() == dep && (current->data).Depart == arr){
            (current->data)->Afficher();
        }
        else{
            Rechercher((current->data).Depart == arr, );
        }
    }


} */



void Catalogue::afficher(){
    Cell* current = listeTrajet.head;
    while (current != nullptr){
        current->data->Afficher();
        current = current->next;
    }  
}

