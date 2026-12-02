#pragma once

#include <string>
using namespace std;


class Trajet {
    protected:
        string Depart;
        string Destination;
       
    public:
        Trajet();
        Trajet(string depart, string destination): Depart(depart), Destination(destination){};
        virtual ~Trajet()=0;
        virtual void Afficher() = 0;
        virtual string Sauvegarder() = 0;
        const string& GetDepart() const;
        const string& GetDestination() const;

};




