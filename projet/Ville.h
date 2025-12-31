#ifndef VILLE_H
#define VILLE_H

#include "raylib.h"

// Classe pour gérer le rendu de la ville (routes, maisons, arbres)
class Ville {
private:
    static const int LARGEUR_ECRAN = 1200;
    static const int HAUTEUR_ECRAN = 800;

public:
    Ville();
    
    // Méthodes pour dessiner les éléments de la ville
    void dessinerArbres() const;
    void dessinerMaisons() const;
    void dessinerRoutes() const;
    void dessiner() const; // Dessine tous les éléments de la ville
    
    // Getters pour les dimensions
    static int getLargeur() { return LARGEUR_ECRAN; }
    static int getHauteur() { return HAUTEUR_ECRAN; }
};

#endif // VILLE_H

