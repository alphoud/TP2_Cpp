#pragma once
#include "Transport.hpp"
#include "Trajet.hpp"

class TrajetSimple : public Trajet{
    protected:
    Transport Tr;
    
    public:
    TrajetSimple();
    TrajetSimple(Transport t, string dep, string arr): Trajet(dep,arr), Tr(t){};
    void Afficher() override;
    string Sauvegarder() override;
};