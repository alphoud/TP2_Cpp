// Trajet.cpp
#include "Trajet.hpp"

Trajet::Trajet() {}
Trajet::~Trajet() {}

const string& Trajet::GetDepart() const {
    return Depart;
}

const string& Trajet::GetDestination() const {
    return Destination;
}