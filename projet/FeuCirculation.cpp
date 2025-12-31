#include "FeuCirculation.h"
#include "raylib.h"
#include <algorithm>

FeuCirculation::FeuCirculation(float x, float y)
    : x(x), y(y), etat(EtatFeu::ROUGE), tempsEcoule(0.0f),
      dureeRouge(5.0f), dureeOrange(5.0f), dureeVert(5.0f) {
}

void FeuCirculation::mettreAJour(float deltaTime) {
    tempsEcoule += deltaTime;
    
    // Changer l'état du feu selon le temps écoulé
    switch (etat) {
        case EtatFeu::ROUGE:
            if (tempsEcoule >= dureeRouge) {
                etat = EtatFeu::VERT;
                tempsEcoule = 0.0f;
            }
            break;
            
        case EtatFeu::VERT:
            if (tempsEcoule >= dureeVert) {
                etat = EtatFeu::JAUNE;
                tempsEcoule = 0.0f;
            }
            break;
            
        case EtatFeu::JAUNE:
            if (tempsEcoule >= dureeOrange) {
                etat = EtatFeu::ROUGE;
                tempsEcoule = 0.0f;
            }
            break;
    }
}

Color FeuCirculation::getCouleur() const {
    switch (etat) {
        case EtatFeu::ROUGE:
            return RED;
        case EtatFeu::JAUNE:
            return ORANGE;  // Utilise la macro ORANGE de Raylib pour la couleur
        case EtatFeu::VERT:
            return GREEN;
        default:
            return RED;
    }
}

bool FeuCirculation::peutPasser() const {
    return etat == EtatFeu::VERT;
}

void FeuCirculation::dessiner() const {
    // Dessiner le support du feu
    DrawRectangle(x - 5, y, 10, 60, DARKGRAY);
    
    // Dessiner les trois cercles du feu
    // Feu rouge
    Color couleurRouge = (etat == EtatFeu::ROUGE) ? RED : DARKGRAY;
    DrawCircle(x, y + 10, 8, couleurRouge);
    DrawCircleLines(x, y + 10, 8, BLACK);
    
    // Feu orange (jaune)
    Color couleurOrange = (etat == EtatFeu::JAUNE) ? ORANGE : DARKGRAY;
    DrawCircle(x, y + 25, 8, couleurOrange);
    DrawCircleLines(x, y + 25, 8, BLACK);
    
    // Feu vert
    Color couleurVert = (etat == EtatFeu::VERT) ? GREEN : DARKGRAY;
    DrawCircle(x, y + 40, 8, couleurVert);
    DrawCircleLines(x, y + 40, 8, BLACK);
}

