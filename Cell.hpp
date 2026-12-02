#pragma once
#include "Trajet.hpp"


class Cell{
    public:
    Trajet* data;
    Cell * next;
    Cell();
    Cell(Trajet* ts, Cell* ptr): data(ts), next(ptr){};
};