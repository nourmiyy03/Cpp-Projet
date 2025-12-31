#ifndef SIMULATION_H
#define SIMULATION_H

#include "raylib.h"
#include "Vehicule.h"
#include "FeuCirculation.h"
#include "Ville.h"
#include <vector>
#include <memory>

// Classe pour gérer la simulation de circulation
class Simulation {
private:
    Ville ville;
    std::vector<FeuCirculation> feux;
    std::vector<std::unique_ptr<Vehicule>> vehicules;
    
    // Méthodes privées pour la gestion des collisions et dépassements
    void mettreAJourFeux(float deltaTime);
    void mettreAJourVehicules(float deltaTime);
    void dessinerInterface() const;
    void dessinerFeux() const;
    void dessinerVehicules() const;
    
    // Gestion des collisions pour un véhicule
    struct CollisionInfo {
        bool vehiculeDevant;
        bool vehiculeNormalArreteDevant;
        float xVehiculeDevant;
        float yVehiculeDevant;
    };
    CollisionInfo verifierCollisions(const std::unique_ptr<Vehicule>& vehicule) const;
    bool verifierFeuxRouge(const std::unique_ptr<Vehicule>& vehicule) const;
    void gererVehiculeNormal(std::unique_ptr<Vehicule>& vehicule, float deltaTime);
    void gererVehiculeUrgence(std::unique_ptr<Vehicule>& vehicule, float deltaTime, const CollisionInfo& collisionInfo);
    void prevenirCollisions(std::unique_ptr<Vehicule>& vehicule) const;
    void deplacerVehiculeNormalParUrgence(std::unique_ptr<Vehicule>& vehiculeNormal, float deltaTime);

public:
    Simulation();
    ~Simulation() = default;
    
    void initialiser();
    void executer();
    void mettreAJour(float deltaTime);
    void dessiner() const;
};

#endif // SIMULATION_H

