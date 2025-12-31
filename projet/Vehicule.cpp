#include "Vehicule.h"
#include "raylib.h"
#include <cmath>

// Implémentation de la classe de base Vehicule
Vehicule::Vehicule(float x, float y, Color couleur, bool estUrgence, std::string type, bool directionVerticale, bool sensInverse)
    : x(x), y(y), couleur(couleur), estUrgence(estUrgence), type(type), vitesse(2.0f), directionVerticale(directionVerticale), sensInverse(sensInverse) {
}

void Vehicule::deplacer(float deltaTime) {
    if (directionVerticale) {
        // Déplacement vertical
        if (sensInverse) {
            // De bas en haut
            y -= vitesse * deltaTime * 60.0f;
            if (y < -50) {
                y = 850;
            }
        } else {
            // De haut en bas
            y += vitesse * deltaTime * 60.0f;
            if (y > 850) {
                y = -50;
            }
        }
    } else {
        // Déplacement horizontal
        if (sensInverse) {
            // De droite à gauche
            x -= vitesse * deltaTime * 60.0f;
            if (x < -50) {
                x = 1250;
            }
        } else {
            // De gauche à droite
            x += vitesse * deltaTime * 60.0f;
            if (x > 1200) {
                x = -50;
            }
        }
    }
}

void Vehicule::dessiner() const {
    // Dessiner un rectangle simple pour représenter le véhicule
    DrawRectangle(x, y, 40, 20, couleur);
    DrawRectangleLines(x, y, 40, 20, BLACK);
}

bool Vehicule::peutPasserFeu(Color couleurFeu) const {
    // Les véhicules d'urgence peuvent toujours passer
    if (estUrgence) {
        return true;
    }
    
    // Vérifier la couleur du feu
    if (couleurFeu.r == 255 && couleurFeu.g == 0 && couleurFeu.b == 0) {
        // Rouge - arrêt
        return false;
    } else if (couleurFeu.r == 255 && couleurFeu.g > 200 && couleurFeu.b == 0) {
        // Orange/Jaune - arrêt
        return false;
    } else if (couleurFeu.r == 0 && couleurFeu.g == 255 && couleurFeu.b == 0) {
        // Vert - passage
        return true;
    }
    
    return false;
}

void Vehicule::setPosition(float newX, float newY) {
    x = newX;
    y = newY;
}

void Vehicule::setVitesse(float newVitesse) {
    vitesse = newVitesse;
}

// Implémentation de VehiculePolice
VehiculePolice::VehiculePolice(float x, float y, bool directionVerticale, bool sensInverse)
    : Vehicule(x, y, BLUE, true, "Police", directionVerticale, sensInverse) {
    vitesse = 3.0f; // Les véhicules de police sont plus rapides
}

void VehiculePolice::dessiner() const {
    // Dessiner le véhicule de police avec une couleur bleue
    DrawRectangle(x, y, 40, 20, BLUE);
    DrawRectangleLines(x, y, 40, 20, BLACK);
    // Ajouter un gyrophare
    DrawCircle(x + 20, y - 5, 5, WHITE);
    DrawText("POLICE", x + 5, y + 5, 8, WHITE);
}

// Implémentation de VehiculeAmbulance
VehiculeAmbulance::VehiculeAmbulance(float x, float y, bool directionVerticale, bool sensInverse)
    : Vehicule(x, y, WHITE, true, "Ambulance", directionVerticale, sensInverse) {
    vitesse = 3.0f; // Les ambulances sont plus rapides
}

void VehiculeAmbulance::dessiner() const {
    // Dessiner l'ambulance avec une croix rouge
    DrawRectangle(x, y, 40, 20, WHITE);
    DrawRectangleLines(x, y, 40, 20, BLACK);
    // Croix rouge
    DrawRectangle(x + 15, y + 5, 10, 3, RED);
    DrawRectangle(x + 18, y + 2, 3, 10, RED);
    DrawText("AMB", x + 5, y + 5, 8, RED);
}

// Implémentation de VehiculePompiers
VehiculePompiers::VehiculePompiers(float x, float y, bool directionVerticale, bool sensInverse)
    : Vehicule(x, y, RED, true, "Pompiers", directionVerticale, sensInverse) {
    vitesse = 3.0f; // Les véhicules de pompiers sont plus rapides
}

void VehiculePompiers::dessiner() const {
    // Dessiner le véhicule de pompiers en rouge
    DrawRectangle(x, y, 40, 20, RED);
    DrawRectangleLines(x, y, 40, 20, BLACK);
    // Ajouter une échelle
    DrawLine(x + 10, y - 3, x + 10, y - 8, YELLOW);
    DrawLine(x + 30, y - 3, x + 30, y - 8, YELLOW);
    DrawText("POMP", x + 5, y + 5, 8, WHITE);
}

// Implémentation de VehiculeNormal
VehiculeNormal::VehiculeNormal(float x, float y, bool directionVerticale, bool sensInverse)
    : Vehicule(x, y, BLACK, false, "Normal", directionVerticale, sensInverse) {
    vitesse = 2.0f; // Vitesse un peu moins que les urgences (3.0f)
}

void VehiculeNormal::dessiner() const {
    // Dessiner un véhicule normal en noir
    DrawRectangle(x, y, 40, 20, BLACK);
    DrawRectangleLines(x, y, 40, 20, WHITE);
    // Fenêtres
    DrawRectangle(x + 5, y + 3, 8, 6, SKYBLUE);
    DrawRectangle(x + 27, y + 3, 8, 6, SKYBLUE);
}

