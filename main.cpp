#include <iostream>
#include <limits>
#include <string>
#include <fstream>
#include "Catalogue.hpp"
#include "TrajetSimple.hpp"
#include "TrajetCompose.hpp"
using namespace std;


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
                      ofstream fichier("donnees.csv"); 
                        Cell* current = cat->getListeTrajet().head;
                        if (fichier.is_open()) {

                        while (current != nullptr){
                            fichier << current->data->GetDepart() << ",";
                            fichier << current->data->GetDestination() << "\n";
                            fichier.close();
                            current = current->next;
                        }
                        cout << "Données écrites dans donnees.csv" << endl; 
                        } else {
                            cout << "Erreur : Impossible d'ouvrir le fichier." << endl;
                        }

                }
                break;
            default:
                printf("choix incorrect\n");
                continue ; // revenir au menu
        }
    }
    fin:
    printf("au revoir\n");
    return 0;
}