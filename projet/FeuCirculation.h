#ifndef FEU_CIRCULATION_H
#define FEU_CIRCULATION_H

#include "raylib.h"

// Enumération pour les états du feu
enum class EtatFeu {
    ROUGE,
    JAUNE,  // Utilisé JAUNE au lieu de ORANGE pour éviter le conflit avec la macro ORANGE de Raylib
    VERT
};

// Classe pour représenter un feu de circulation
class FeuCirculation {
private:
    float x, y;              // Position du feu
    EtatFeu etat;            // État actuel du feu
    float tempsEcoule;       // Temps écoulé depuis le dernier changement
    float dureeRouge;        // Durée du feu rouge (en secondes)
    float dureeOrange;       // Durée du feu orange (en secondes)
    float dureeVert;         // Durée du feu vert (en secondes)

public:
    FeuCirculation(float x, float y);
    
    void mettreAJour(float deltaTime);
    void dessiner() const;
    
    // Getters
    EtatFeu getEtat() const { return etat; }
    Color getCouleur() const;
    float getX() const { return x; }
    float getY() const { return y; }
    
    // Vérifier si les véhicules peuvent passer
    bool peutPasser() const;
};

#endif // FEU_CIRCULATION_H

