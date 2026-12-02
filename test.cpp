#include <iostream>
#include <string>
#include "Catalogue.hpp"
#include "TrajetSimple.hpp"
#include "TrajetCompose.hpp"

using namespace std;

// Libère tous les trajets, toutes les cellules puis le catalogue lui-même.
// Prérequis : tous les Trajet* et Cell* ajoutés au catalogue doivent avoir été alloués avec new.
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

static void afficherSeparateur(const string& titre) {
    cout << "\n============================================================" << endl;
    cout << titre << endl;
    cout << "============================================================" << endl;
}

static void testCatalogueVide() {
    afficherSeparateur("TEST 1 : Catalogue vide");

    Catalogue* cat = creerCatalogueVide();

    cout << "[Affichage sur catalogue vide]" << endl;
    cat->afficher();

    cout << "[Recherche simple Paris -> Lyon]" << endl;
    cat->Rechercher("Paris", "Lyon");

    cout << "[Recherche avancee Paris -> Lyon]" << endl;
    cat->RechercherAvancee("Paris", "Lyon");

    libererCatalogue(cat);
    cout << "[Memoire liberee : OK]" << endl;
}

static void testExempleSujet() {
    afficherSeparateur("TEST 2 : Exemple officiel du sujet (A -> C)");

    Catalogue* cat = creerCatalogueVide();

    // 1 : TS1 = A -> B en Train
    cat->Ajouter(new Cell(new TrajetSimple(Train, "A", "B"), nullptr));

    // 2 : TC1 = B -> Y -> C
    TrajetCompose* tc1 = new TrajetCompose("B", "C");
    tc1->AjouterEtape(TrajetSimple(Voiture, "B", "Y"));
    tc1->AjouterEtape(TrajetSimple(Train, "Y", "C"));
    cat->Ajouter(new Cell(tc1, nullptr));

    // 3 : TS2 = B -> C en Avion
    cat->Ajouter(new Cell(new TrajetSimple(Avion, "B", "C"), nullptr));

    // 4 : TC2 = A -> Z -> C
    TrajetCompose* tc2 = new TrajetCompose("A", "C");
    tc2->AjouterEtape(TrajetSimple(Train, "A", "Z"));
    tc2->AjouterEtape(TrajetSimple(Voiture, "Z", "C"));
    cat->Ajouter(new Cell(tc2, nullptr));

    cout << "[Contenu complet du catalogue]" << endl;
    cat->afficher();

    cout << "\n[Recherche simple A -> C (attendu : uniquement TC2)]" << endl;
    cat->Rechercher("A", "C");

    cout << "\n[Recherche avancee A -> C (attendu : 3 parcours : TS1+TC1, TS1+TS2, TC2)]" << endl;
    cat->RechercherAvancee("A", "C");

    cout << "\n[Recherche vers une escale interne A -> Z (attendu : aucun parcours)]" << endl;
    cat->Rechercher("A", "Z");
    cat->RechercherAvancee("A", "Z");

    libererCatalogue(cat);
    cout << "[Memoire liberee : OK]" << endl;
}

static void testCyclesEtCheminsMultiples() {
    afficherSeparateur("TEST 3 : Cycles, embranchements et cas impossibles");

    Catalogue* cat = creerCatalogueVide();

    // Réseau avec cycle (Paris <-> Lyon) et plusieurs chemins vers Nice
    cat->Ajouter(new Cell(new TrajetSimple(Train, "Paris", "Lyon"), nullptr));
    cat->Ajouter(new Cell(new TrajetSimple(Train, "Lyon", "Paris"), nullptr)); // Cycle potentiel
    cat->Ajouter(new Cell(new TrajetSimple(Voiture, "Lyon", "Marseille"), nullptr));
    cat->Ajouter(new Cell(new TrajetSimple(Train, "Marseille", "Nice"), nullptr));
    cat->Ajouter(new Cell(new TrajetSimple(Avion, "Paris", "Bordeaux"), nullptr));
    cat->Ajouter(new Cell(new TrajetSimple(Train, "Bordeaux", "Lyon"), nullptr));
    cat->Ajouter(new Cell(new TrajetSimple(Avion, "Lyon", "Nice"), nullptr));

    cout << "[Recherche simple Paris -> Nice (attendu : aucun trajet direct)]" << endl;
    cat->Rechercher("Paris", "Nice");

    cout << "\n[Recherche avancee Paris -> Nice (attendu : 4 parcours sans boucle infinie)]" << endl;
    cat->RechercherAvancee("Paris", "Nice");

    cout << "\n[Recherche avancee en sens inverse Nice -> Paris (attendu : aucun parcours)]" << endl;
    cat->RechercherAvancee("Nice", "Paris");

    cout << "\n[Recherche avancee vers ville absente Paris -> Tokyo (attendu : aucun parcours)]" << endl;
    cat->RechercherAvancee("Paris", "Tokyo");

    libererCatalogue(cat);
    cout << "[Memoire liberee : OK]" << endl;
}

static void testPolymorphismeEtTrajetComposeLong() {
    afficherSeparateur("TEST 4 : Polymorphisme Trajet* et TrajetCompose a 3 etapes");

    Trajet* simple = new TrajetSimple(Avion, "Paris", "Londres");
    TrajetCompose* compose = new TrajetCompose("Londres", "Edimbourg");
    compose->AjouterEtape(TrajetSimple(Train, "Londres", "York"));
    compose->AjouterEtape(TrajetSimple(Voiture, "York", "Newcastle"));
    compose->AjouterEtape(TrajetSimple(Train, "Newcastle", "Edimbourg"));

    Catalogue* cat = creerCatalogueVide();
    cat->Ajouter(new Cell(simple, nullptr));
    cat->Ajouter(new Cell(compose, nullptr));

    cout << "GetDepart/GetDestination via Trajet* :" << endl;
    cout << " - " << simple->GetDepart() << " -> " << simple->GetDestination() << endl;
    cout << " - " << compose->GetDepart() << " -> " << compose->GetDestination() << endl;

    cout << "\n[Recherche avancee Paris -> Edimbourg (attendu : simple + compose)]" << endl;
    cat->RechercherAvancee("Paris", "Edimbourg");

    libererCatalogue(cat);
    cout << "[Memoire liberee : OK]" << endl;
}

int main() {
    testCatalogueVide();
    testExempleSujet();
    testCyclesEtCheminsMultiples();
    testPolymorphismeEtTrajetComposeLong();

    cout << "\nTous les tests se sont termines proprement." << endl;
    return 0;
}
