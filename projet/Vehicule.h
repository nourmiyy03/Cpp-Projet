#ifndef VEHICULE_H
#define VEHICULE_H

#include "raylib.h"
#include <string>

// Classe de base pour tous les véhicules
class Vehicule {
protected:
    float x, y;              // Position du véhicule
    float vitesse;           // Vitesse du véhicule
    Color couleur;           // Couleur du véhicule
    bool estUrgence;         // Indique si c'est un véhicule d'urgence
    std::string type;        // Type de véhicule
    bool directionVerticale; // Direction verticale (true) ou horizontale (false)
    bool sensInverse;        // Sens inverse (de droite à gauche ou de bas en haut)

public:
    Vehicule(float x, float y, Color couleur, bool estUrgence, std::string type, bool directionVerticale = false, bool sensInverse = false);
    virtual ~Vehicule() = default;
    
    // Méthodes virtuelles
    virtual void deplacer(float deltaTime);
    virtual void dessiner() const;
    virtual bool peutPasserFeu(Color couleurFeu) const;
    
    // Getters
    float getX() const { return x; }
    float getY() const { return y; }
    Color getCouleur() const { return couleur; }
    bool estVehiculeUrgence() const { return estUrgence; }
    std::string getType() const { return type; }
    bool estDirectionVerticale() const { return directionVerticale; }
    
    // Setters
    void setPosition(float newX, float newY);
    void setVitesse(float newVitesse);
};

// Classe pour les véhicules de police
class VehiculePolice : public Vehicule {
public:
    VehiculePolice(float x, float y, bool directionVerticale = false, bool sensInverse = false);
    void dessiner() const override;
};

// Classe pour les véhicules d'ambulance
class VehiculeAmbulance : public Vehicule {
public:
    VehiculeAmbulance(float x, float y, bool directionVerticale = false, bool sensInverse = false);
    void dessiner() const override;
};

// Classe pour les véhicules de pompiers
class VehiculePompiers : public Vehicule {
public:
    VehiculePompiers(float x, float y, bool directionVerticale = false, bool sensInverse = false);
    void dessiner() const override;
};

// Classe pour les véhicules normaux
class VehiculeNormal : public Vehicule {
public:
    VehiculeNormal(float x, float y, bool directionVerticale = false, bool sensInverse = false);
    void dessiner() const override;
};

#endif // VEHICULE_H

