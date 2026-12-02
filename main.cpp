#include <iostream>
#include <limits>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <utility>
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

static Catalogue* creerCatalogueVide() {
    Liste listeVide(nullptr);
    return new Catalogue(listeVide, 0);
}


int main(void){
    
    TrajetSimple t1(Voiture,"Paris","Bruxelles");
    Cell c(&t1,NULL);
    Liste l = &c;
    Catalogue *cat = new Catalogue(l,1);

   
    while(1) {
        printf("menu:\n");
        printf("\t1: ajouter un trajet simple\n");
        printf("\t2: afficher le catalogue\n");
        printf("\t3: rechercher un trajet\n");
        printf("\t4: ajouter un trajet composé\n");
        //printf("\t5: supprimer un trajet\n");
        printf("\t6: Sauvegarder tout les trajets\n");
        printf("\t7: Charger\n");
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
            case 7:
                {
                    ifstream fichier("donnees.csv");
                    string ligne;

                    if (fichier.is_open()) {

                    while (getline(fichier, ligne)) {
                        size_t separateur = ligne.find(':');

                        if (separateur == string::npos) {
                            stringstream ss(ligne);
                            string depart, arrivee;

                            if (!getline(ss, depart, ',') || !getline(ss, arrivee, ',')) {
                                cerr << "Ligne CSV invalide : " << ligne << '\n';
                                continue;
                            }

                            cat->Ajouter(new Cell(
                                new TrajetSimple(Voiture, depart, arrivee),
                                nullptr
                            ));
                            continue;
                        }

                        string contenuEtapes = ligne.substr(separateur + 1);
                        stringstream ssEtapes(contenuEtapes);
                        string segment;
                        vector<pair<string, string>> etapes;
                        bool invalide = false;

                        while (getline(ssEtapes, segment, '%')) {
                            if (segment.empty()) {
                                continue; 
                            }

                            stringstream ssSegment(segment);
                            string depart, arrivee;

                            if (!getline(ssSegment, depart, ',') ||
                                !getline(ssSegment, arrivee, ',')) {
                                invalide = true;
                                break;
                            }

                            etapes.emplace_back(depart, arrivee);
                        }

                        if (invalide || etapes.empty()) {
                            cerr << "Trajet composé invalide : " << ligne << '\n';
                            continue;
                        }

                        auto* compose = new TrajetCompose(
                            etapes.front().first,
                            etapes.back().second
                        );

                        for (const auto& etape : etapes) {
                            TrajetSimple trajet(Voiture, etape.first, etape.second);
                            compose->AjouterEtape(trajet);
                        }

                        cat->Ajouter(new Cell(compose, nullptr));
                    }

                    fichier.close();
                    } else {
                        cout << "Erreur : Impossible de lire le fichier." << endl;
                    }
                }
                break;
            default:
                printf("choix incorrect\n");
                continue ; // revenir au menu
        }
        menu1:
    }
    }
    fin:
    //libererCatalogue(cat);
    printf("au revoir\n");
    return 0;
}
