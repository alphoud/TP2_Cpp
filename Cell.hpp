#pragma once
#include "Trajet.hpp"

class Cell{
    public:
    Trajet* data;
    Cell * next;
    Cell(Trajet* trajet, Cell* ptr): data(trajet), next(ptr){};
};