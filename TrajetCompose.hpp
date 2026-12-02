#pragma once
#include "Liste.hpp"
#include "TrajetSimple.hpp"


class TrajetCompose : public Trajet{
    private:
    Liste listeTrajet;

    public:
    TrajetCompose(string dep, string arr);
    void AjouterEtape(const TrajetSimple& trajet);
    ~TrajetCompose() override;
    void Afficher() override;
    string Sauvegarder() override;
};

