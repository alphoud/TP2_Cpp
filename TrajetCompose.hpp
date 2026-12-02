#pragma once
#include "Liste.hpp"


class TrajetCompose : public Trajet{
    private:
    Liste listeTrajet;

    public:
    TrajetCompose(Liste liste, string dep, string arr);

};

