#include "TrajetCompose.hpp"
#include <iostream>
#include "Cell.hpp"

TrajetCompose::TrajetCompose(string dep, string arr)
    : Trajet(dep, arr), listeTrajet(nullptr) {}

void TrajetCompose::AjouterEtape(const TrajetSimple& trajet) {
    Cell* nouvelle = new Cell(new TrajetSimple(trajet), nullptr);

    if (listeTrajet.head == nullptr) {
        listeTrajet.head = nouvelle;
        return;
    }

    Cell* dernier = listeTrajet.head;
    while (dernier->next != nullptr)
        dernier = dernier->next;
    dernier->next = nouvelle;
}

TrajetCompose::~TrajetCompose() {
    Cell* current = listeTrajet.head;
    while (current != nullptr) {
        Cell* next = current->next;
        delete current;
        current = next;
    }
}

void TrajetCompose::Afficher() {
    std::cout << "Trajet composé de " << Depart << " à " << Destination << '\n';
    std::cout << "Étapes :" << '\n';
    for (Cell* current = listeTrajet.head; current != nullptr; current = current->next) {
        current->data->Afficher();
    }
}

string TrajetCompose::Sauvegarder(){
    string result = "";
    result = "" + listeTrajet.head->data->GetDepart() + "," + listeTrajet.head->data->GetDestination() + ":";
    for (Cell* current = listeTrajet.head; current != nullptr; current = current->next) {
        result += current->data->GetDepart() + "," + current->data->GetDestination() + "%"; 
    }
    result = result + "\n";
    return result;
}



