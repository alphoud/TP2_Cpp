#include <iostream>
#include <limits>
#include <string>
#include <fstream>
#include "Catalogue.hpp"
#include "TrajetSimple.hpp"
#include "TrajetCompose.hpp"
#include <typeinfo>
using namespace std;

static void libererCatalogue(Catalogue*& cat) {
    if (cat == nullptr) {
        return;
    }

    Cell* current = cat->getListeTrajet().head;
    while (current != nullptr) {
        Cell* next = current->next;
        delete current->data; // Appel polymorphique de ~TrajetSimple() ou ~TrajetCompose()
        delete current;
        current = next;
    }

    delete cat;
    cat = nullptr;
}


int main(void){
    
    TrajetSimple t1(Voiture,"Paris","Bruxelles");
    Cell c(&t1,NULL);
    Liste l = &c;
    Catalogue *cat = new Catalogue(l,1);

    cat->Ajouter(new Cell(new TrajetSimple(Train, "Amsterdal", "Berlin"), nullptr));

    // 2 : TC1 = B -> Y -> C
    TrajetCompose* tc1 = new TrajetCompose("Berlin", "Chambéry");
    tc1->AjouterEtape(TrajetSimple(Voiture, "Berlin", "Yaoundé"));
    tc1->AjouterEtape(TrajetSimple(Train, "Yaoundé", "Chambéry"));
    cat->Ajouter(new Cell(tc1, nullptr));

    // 3 : TS2 = B -> C en Avion
    cat->Ajouter(new Cell(new TrajetSimple(Avion, "Bruxelles", "Caire"), nullptr));

    // 4 : TC2 = A -> Z -> C
    TrajetCompose* tc2 = new TrajetCompose("Abidjan", "Caire");
    tc2->AjouterEtape(TrajetSimple(Train, "Abidjan", "Zurich"));
    tc2->AjouterEtape(TrajetSimple(Voiture, "Zurich", "Caire"));
    cat->Ajouter(new Cell(tc2, nullptr));

    while(1) {
        printf("menu:\n");
        printf("\t1: ajouter un trajet simple\n");
        printf("\t2: afficher le catalogue\n");
        printf("\t3: rechercher un trajet\n");
        printf("\t4: ajouter un trajet composé\n");
        //printf("\t5: supprimer un trajet\n");
        printf("\t6: Sauvegarder tout les trajets\n");
        printf("\t0: quitter\n");

        int choix;
        cin >> choix;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(choix) {
            case 0:
                goto fin;
            case 1:
                {
                    string dep, arr;
                    cout << "Saisissez un départ: ";
                    getline(cin,dep);
                    cout << "Saisissez une arrivée: ";
                    getline(cin,arr);
                    Cell* newC = new Cell(
                        new TrajetSimple(Voiture,dep,arr),NULL);
                    cat->Ajouter(newC);
                    cat->afficher();
                }
                break;
            case 2:
                cat->afficher();
                break;
            case 3:
                {
                    string dep, arr;
                    cout << "Saisissez un départ: ";
                    getline(cin,dep);
                    cout << "Saisissez une arrivée: ";
                    getline(cin,arr);
                    cat->Rechercher(dep,arr);
                }
                break;
            case 4:
                {
                    string dep, arr;
                    cout << "Saisissez un départ: ";
                    getline(cin,dep);
                    cout << "Saisissez une arrivée: ";
                    getline(cin,arr);
                    auto* compose = new TrajetCompose(dep, arr);
                    string departEtape = dep;
                    while (departEtape != arr) {
                        string arriveeEtape;
                        cout << "Arrivée de l'étape depuis " << departEtape << " : ";
                        getline(cin, arriveeEtape);

                        if (arriveeEtape.empty() || arriveeEtape == departEtape) {
                            cout << "Cette arrivée ne permet pas de continuer le trajet.\n";
                            continue;
                        }

                        TrajetSimple etape(Voiture, departEtape, arriveeEtape);
                        compose->AjouterEtape(etape);
                        departEtape = arriveeEtape;
                    }

                    cat->Ajouter(new Cell(compose, nullptr));
                }
                break;
            case 5:
                //supprimer(&list);
                break;
            case 6:
                {     
                    printf("type de sauvegarde:\n");
                    printf("\t1: sans critére\n");
                    printf("\t2: juste trajets simples\n");
                    printf("\t3: juste trajets composés\n");

                    int choix2;
                    cin >> choix2;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch(choix2) {
                    case 0:
                        goto menu1;
                    case 1:
                        {
                      ofstream fichier("donnees.csv"); 
                        Cell* current = cat->getListeTrajet().head;
                        if (fichier.is_open()) {

                        while (current != nullptr){
                            fichier << current->data->Sauvegarder();
                            current = current->next;
                        }
                        cout << "Données écrites dans donnees.csv" << endl;
                        fichier.close(); 
                        } else {
                            cout << "Erreur : Impossible d'ouvrir le fichier." << endl;
                        }
                        }
                    case 2: {
                        ofstream fichier("donnees.csv"); 
                        Cell* current = cat->getListeTrajet().head;
                        if (fichier.is_open()) {

                        while (current != nullptr){
                            if (typeid(current->data) != typeid(TrajetSimple)) continue;
                            fichier << current->data->Sauvegarder();
                            current = current->next;
                        }
                        cout << "Données écrites dans donnees.csv" << endl;
                        fichier.close(); 
                        } else {
                            cout << "Erreur : Impossible d'ouvrir le fichier." << endl;
                        }
                    }

                    case 3:{
                        ofstream fichier("donnees.csv"); 
                        Cell* current = cat->getListeTrajet().head;
                        if (fichier.is_open()) {

                        while (current != nullptr){
                            if (typeid(current->data) == typeid(TrajetSimple)) continue;
                            fichier << current->data->Sauvegarder();
                            current = current->next;
                        }
                        cout << "Données écrites dans donnees.csv" << endl;
                        fichier.close(); 
                        } else {
                            cout << "Erreur : Impossible d'ouvrir le fichier." << endl;
                        }
                    }
                }
                break;
            default:
                printf("choix incorrect\n");
                continue ; // revenir au menu
        }
        menu1:
    }
    fin:
    //libererCatalogue(cat);
    printf("au revoir\n");
    return 0;
}