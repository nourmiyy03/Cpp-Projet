#include "Simulation.h"
#include <cmath>

Simulation::Simulation() {
}

void Simulation::initialiser() {
    // Créer les feux de circulation
    feux.push_back(FeuCirculation(400, 200));  // Feu sur la route du haut
    feux.push_back(FeuCirculation(800, 200));  // Feu sur la route du haut
    feux.push_back(FeuCirculation(400, 500));  // Feu sur la route du bas
    feux.push_back(FeuCirculation(800, 500));  // Feu sur la route du bas
    
    // Créer les véhicules - Plus de cas pour tester différentes situations
    // Véhicules normaux (noirs) - plusieurs en file pour tester le déplacement en groupe
    vehicules.push_back(std::make_unique<VehiculeNormal>(-50, 250));      // Normal 1 - route du haut
    vehicules.push_back(std::make_unique<VehiculeNormal>(-200, 250));     // Normal 2 - route du haut (en file)
    vehicules.push_back(std::make_unique<VehiculeNormal>(-350, 250));     // Normal 3 - route du haut (en file)
    vehicules.push_back(std::make_unique<VehiculeNormal>(-350, 550));     // Normal 4 - route du bas
    vehicules.push_back(std::make_unique<VehiculeNormal>(-500, 550));      // Normal 5 - route du bas (en file)
    
    // Véhicules d'urgence - différentes positions pour tester différents cas
    vehicules.push_back(std::make_unique<VehiculePolice>(-100, 250));     // Police 1 - route du haut, derrière Normal 1
    vehicules.push_back(std::make_unique<VehiculeAmbulance>(-250, 550)); // Ambulance 1 - route du bas, derrière Normal 4
    vehicules.push_back(std::make_unique<VehiculePompiers>(-400, 250));  // Pompiers 1 - route du haut, derrière Normal 3
    vehicules.push_back(std::make_unique<VehiculePolice>(-600, 550));      // Police 2 - route du bas, loin pour test préventif
}

void Simulation::executer() {
    // Initialiser la fenêtre
    InitWindow(Ville::getLargeur(), Ville::getHauteur(), "Simulation de Circulation - Ville");
    SetTargetFPS(60);
    
    // Initialiser les éléments de la simulation
    initialiser();
    
    // Boucle principale
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        mettreAJour(deltaTime);
        dessiner();
    }
    
    // Fermer la fenêtre
    CloseWindow();
}

void Simulation::mettreAJour(float deltaTime) {
    mettreAJourFeux(deltaTime);
    mettreAJourVehicules(deltaTime);
}

void Simulation::mettreAJourFeux(float deltaTime) {
    for (auto& feu : feux) {
        feu.mettreAJour(deltaTime);
    }
}

Simulation::CollisionInfo Simulation::verifierCollisions(const std::unique_ptr<Vehicule>& vehicule) const {
    CollisionInfo info = {false, false, 0.0f, vehicule->getY()};
    float distanceMin = 50.0f; // Distance minimale entre véhicules (largeur véhicule = 40)
    
    for (const auto& autreVehicule : vehicules) {
        if (vehicule.get() != autreVehicule.get()) {
            float distanceX = autreVehicule->getX() - vehicule->getX();
            float distanceY = fabsf(vehicule->getY() - autreVehicule->getY());
            
            // Si un autre véhicule est devant (distanceX > 0) et proche (distanceX < distanceMin)
            // Et sur la même route (distanceY < 30)
            if (distanceX > 0 && distanceX < distanceMin && distanceY < 30) {
                // Pour les véhicules normaux : s'arrêter seulement si c'est un autre véhicule normal
                // Les véhicules normaux ont la priorité, ils ne s'arrêtent pas pour les urgences
                if (!vehicule->estVehiculeUrgence()) {
                    // Véhicule normal : s'arrêter seulement devant un autre véhicule normal
                    if (!autreVehicule->estVehiculeUrgence()) {
                        info.vehiculeDevant = true;
                        break;
                    }
                } else {
                    // Véhicule d'urgence : s'arrêter devant n'importe quel véhicule
                    info.vehiculeDevant = true;
                    // Si c'est un véhicule normal arrêté, noter pour dépassement
                    if (!autreVehicule->estVehiculeUrgence()) {
                        info.vehiculeNormalArreteDevant = true;
                        info.xVehiculeDevant = autreVehicule->getX();
                        info.yVehiculeDevant = autreVehicule->getY();
                    }
                    break;
                }
            }
        }
    }
    
    return info;
}

bool Simulation::verifierFeuxRouge(const std::unique_ptr<Vehicule>& vehicule) const {
    // Vérifier tous les feux AVANT de déplacer
    for (const auto& feu : feux) {
        float distanceX = vehicule->getX() - feu.getX();
        float distanceY = fabsf(vehicule->getY() - feu.getY());
        
        // Zone d'arrêt : le véhicule doit être AVANT le feu avec un petit intervalle
        // Entre -80 pixels (proche avant) et -20 pixels (petit intervalle avant le feu)
        // Et sur la même route (distanceY < 100 pour couvrir toute la route)
        // IMPORTANT : Si le véhicule a déjà dépassé l'intervalle (distanceX > -20), il continue
        if (distanceX >= -80 && distanceX <= -20 && distanceY < 100) {
            // Si le feu est rouge ou orange (jaune), le véhicule DOIT s'arrêter
            if (!feu.peutPasser()) {
                // S'assurer que le véhicule respecte le petit intervalle avant le feu
                if (distanceX > -25) {
                    // Le véhicule est trop proche, le reculer un peu pour respecter l'intervalle
                    vehicule->setPosition(feu.getX() - 25, vehicule->getY());
                }
                return true;
            }
        }
        // Si le véhicule a dépassé l'intervalle (distanceX > -20), il continue même si le feu change
    }
    
    return false;
}

void Simulation::prevenirCollisions(std::unique_ptr<Vehicule>& vehicule) const {
    float distanceMin = 50.0f;
    
    for (const auto& autreVehicule : vehicules) {
        if (vehicule.get() != autreVehicule.get()) {
            float distanceX = autreVehicule->getX() - vehicule->getX();
            float distanceY = fabsf(vehicule->getY() - autreVehicule->getY());
            
            // Si on a dépassé ou collé avec un autre véhicule
            if (distanceX >= -5 && distanceX < distanceMin && distanceY < 30) {
                // Remettre le véhicule juste derrière l'autre
                vehicule->setPosition(autreVehicule->getX() - distanceMin, vehicule->getY());
                vehicule->setVitesse(0.0f);
            }
        }
    }
}

void Simulation::deplacerVehiculeNormalParUrgence(std::unique_ptr<Vehicule>& vehiculeNormal, float deltaTime) {
    // CAS MULTIPLES : Déplacer le véhicule normal sur le côté pour laisser passer le véhicule d'urgence
    float yActuel = vehiculeNormal->getY();
    float vitesseDeplacement = 80.0f; // Vitesse de déplacement sur le côté (rapide mais visible)
    float yRouteOriginale = (yActuel < 400) ? 250.0f : 550.0f;
    float offsetCible = 40.0f; // Distance à déplacer sur le côté
    
    // CAS 5 : Vérifier s'il y a d'autres véhicules sur le côté pour éviter les collisions latérales
    bool peutSeDeplacer = true;
    float directionDeplacement = (yActuel < 400) ? -1.0f : 1.0f; // -1 = haut, +1 = bas
    float yCible = yRouteOriginale + (directionDeplacement * offsetCible);
    
    // Vérifier les collisions latérales avant de se déplacer
    for (const auto& autreVehicule : vehicules) {
        if (autreVehicule.get() != vehiculeNormal.get()) {
            float distanceX = fabsf(autreVehicule->getX() - vehiculeNormal->getX());
            float distanceY = autreVehicule->getY() - yCible;
            
            // Si un autre véhicule est sur le chemin latéral
            if (distanceX < 50 && fabsf(distanceY) < 30) {
                // Essayer l'autre direction
                directionDeplacement = -directionDeplacement;
                yCible = yRouteOriginale + (directionDeplacement * offsetCible);
                
                // Vérifier à nouveau
                distanceY = autreVehicule->getY() - yCible;
                if (distanceX < 50 && fabsf(distanceY) < 30) {
                    peutSeDeplacer = false; // Impossible de se déplacer des deux côtés
                    break;
                }
            }
        }
    }
    
    if (!peutSeDeplacer) {
        // CAS 6 : Si impossible de se déplacer latéralement, avancer légèrement pour créer de l'espace
        vehiculeNormal->setVitesse(1.0f);
        vehiculeNormal->deplacer(deltaTime);
        return;
    }
    
    // Déterminer la direction de déplacement selon la route
    if (yActuel < 400) {
        // Route du haut : déplacer vers le haut (hors de la route principale)
        float nouvelleY = yActuel + directionDeplacement * vitesseDeplacement * deltaTime;
        float yCibleFinal = yRouteOriginale - offsetCible;
        
        // Ajuster selon la direction choisie
        if (directionDeplacement < 0) {
            yCibleFinal = yRouteOriginale - offsetCible;
        } else {
            yCibleFinal = yRouteOriginale + offsetCible;
        }
        
        // Limiter le déplacement
        if (directionDeplacement < 0 && nouvelleY < yCibleFinal) {
            nouvelleY = yCibleFinal;
        } else if (directionDeplacement > 0 && nouvelleY > yCibleFinal) {
            nouvelleY = yCibleFinal;
        }
        if (nouvelleY < 200) nouvelleY = 200; // Limite supérieure absolue
        if (nouvelleY > 300) nouvelleY = 300; // Limite de la route
        
        vehiculeNormal->setPosition(vehiculeNormal->getX(), nouvelleY);
    } else {
        // Route du bas : déplacer vers le bas (hors de la route principale)
        float nouvelleY = yActuel + directionDeplacement * vitesseDeplacement * deltaTime;
        float yCibleFinal = yRouteOriginale + offsetCible;
        
        // Ajuster selon la direction choisie
        if (directionDeplacement > 0) {
            yCibleFinal = yRouteOriginale + offsetCible;
        } else {
            yCibleFinal = yRouteOriginale - offsetCible;
        }
        
        // Limiter le déplacement
        if (directionDeplacement > 0 && nouvelleY > yCibleFinal) {
            nouvelleY = yCibleFinal;
        } else if (directionDeplacement < 0 && nouvelleY < yCibleFinal) {
            nouvelleY = yCibleFinal;
        }
        if (nouvelleY > 600) nouvelleY = 600; // Limite inférieure absolue
        if (nouvelleY < 500) nouvelleY = 500; // Limite de la route
        
        vehiculeNormal->setPosition(vehiculeNormal->getX(), nouvelleY);
    }
    
    // Vérifier si un véhicule d'urgence est toujours proche ou devant
    bool urgenceProche = false;
    bool urgenceDevant = false;
    
    for (const auto& autreVehicule : vehicules) {
        if (autreVehicule->estVehiculeUrgence() && autreVehicule.get() != vehiculeNormal.get()) {
            float distanceX = vehiculeNormal->getX() - autreVehicule->getX(); // Si négatif, urgence est devant
            float distanceY = fabsf(vehiculeNormal->getY() - autreVehicule->getY());
            
            // Vérifier si l'urgence est proche (derrière ou à côté)
            if (distanceX > -30 && distanceX < 120 && distanceY < 50) {
                urgenceProche = true;
            }
            
            // Vérifier si l'urgence est passée devant (distanceX négative = urgence devant)
            if (distanceX < 0 && distanceX > -150 && distanceY < 50) {
                urgenceDevant = true;
            }
        }
    }
    
    // Si le véhicule d'urgence est passé (devant) ou n'est plus proche, revenir sur la route
    // IMPORTANT : Le véhicule normal doit TOUJOURS revenir à sa place après le passage de l'urgence
    float yActuelRetour = vehiculeNormal->getY();
    float ecartRoute = fabsf(yActuelRetour - yRouteOriginale);
    
    // Si le véhicule n'est pas sur sa route d'origine (écart > 5 pixels)
    if (ecartRoute > 5.0f) {
        // Si l'urgence est passée devant OU n'est plus proche, revenir sur la route
        if (urgenceDevant || !urgenceProche) {
            float vitesseRetour = 60.0f; // Vitesse de retour sur la route (plus rapide)
            
            if (yActuelRetour < 400) {
                // Route du haut : revenir vers le bas (yRouteOriginale = 250)
                if (yActuelRetour < yRouteOriginale) {
                    // Se déplacer vers le bas pour revenir sur la route
                    float nouvelleY = yActuelRetour + vitesseRetour * deltaTime;
                    if (nouvelleY > yRouteOriginale) nouvelleY = yRouteOriginale;
                    vehiculeNormal->setPosition(vehiculeNormal->getX(), nouvelleY);
                } else if (yActuelRetour > yRouteOriginale) {
                    // Se déplacer vers le haut pour revenir sur la route
                    float nouvelleY = yActuelRetour - vitesseRetour * deltaTime;
                    if (nouvelleY < yRouteOriginale) nouvelleY = yRouteOriginale;
                    vehiculeNormal->setPosition(vehiculeNormal->getX(), nouvelleY);
                }
            } else {
                // Route du bas : revenir vers le haut (yRouteOriginale = 550)
                if (yActuelRetour > yRouteOriginale) {
                    // Se déplacer vers le haut pour revenir sur la route
                    float nouvelleY = yActuelRetour - vitesseRetour * deltaTime;
                    if (nouvelleY < yRouteOriginale) nouvelleY = yRouteOriginale;
                    vehiculeNormal->setPosition(vehiculeNormal->getX(), nouvelleY);
                } else if (yActuelRetour < yRouteOriginale) {
                    // Se déplacer vers le bas pour revenir sur la route
                    float nouvelleY = yActuelRetour + vitesseRetour * deltaTime;
                    if (nouvelleY > yRouteOriginale) nouvelleY = yRouteOriginale;
                    vehiculeNormal->setPosition(vehiculeNormal->getX(), nouvelleY);
                }
            }
        }
    }
}

void Simulation::gererVehiculeNormal(std::unique_ptr<Vehicule>& vehicule, float deltaTime) {
    CollisionInfo collisionInfo = verifierCollisions(vehicule);
    bool doitSArreter = verifierFeuxRouge(vehicule);
    
    // CAS 3 : Vérifier si un véhicule d'urgence est derrière (plusieurs distances)
    bool vehiculeUrgenceDerriere = false;
    bool vehiculeUrgenceLoin = false; // CAS 4 : Urgence qui arrive de loin - déplacement préventif
    
    for (const auto& autreVehicule : vehicules) {
        if (autreVehicule->estVehiculeUrgence() && autreVehicule.get() != vehicule.get()) {
            float distanceX = vehicule->getX() - autreVehicule->getX(); // Distance entre véhicule normal et urgence
            float distanceY = fabsf(vehicule->getY() - autreVehicule->getY());
            
            // CAS 3A : Urgence très proche (moins de 60 pixels) - déplacement immédiat
            if (distanceX > 0 && distanceX < 60 && distanceY < 30) {
                vehiculeUrgenceDerriere = true;
                // Le véhicule normal sera déplacé par la fonction gererVehiculeUrgence
                break;
            }
            // CAS 4 : Urgence qui arrive de loin (60-150 pixels) - déplacement préventif
            else if (distanceX > 0 && distanceX < 150 && distanceY < 30) {
                vehiculeUrgenceLoin = true;
                // Le véhicule normal sera déplacé préventivement
            }
        }
    }
    
    // CAS 4 : Si urgence arrive de loin et véhicule est arrêté, déplacement préventif
    if (vehiculeUrgenceLoin && (doitSArreter || collisionInfo.vehiculeDevant)) {
        // Déplacer préventivement le véhicule normal sur le côté
        deplacerVehiculeNormalParUrgence(vehicule, deltaTime);
        vehicule->setVitesse(0.0f); // Rester arrêté mais se déplacer latéralement
    }
    // Appliquer l'arrêt - IMPORTANT : ne pas déplacer si doit s'arrêter ou si véhicule devant
    // SAUF si un véhicule d'urgence est derrière (il sera déplacé par l'urgence)
    else if ((doitSArreter || collisionInfo.vehiculeDevant) && !vehiculeUrgenceDerriere) {
        // Arrêter complètement le véhicule
        vehicule->setVitesse(0.0f);
        // NE PAS DÉPLACER le véhicule s'il doit s'arrêter ou s'il y a un véhicule devant
    } else {
        // Le feu est vert ou pas de feu proche, vitesse un peu moins que les urgences
        vehicule->setVitesse(2.0f); // Vitesse un peu moins que les urgences (3.0f)
        // Déplacer le véhicule seulement si le feu est vert et pas de véhicule devant
        vehicule->deplacer(deltaTime);
        prevenirCollisions(vehicule);
        // Correction automatique : retour progressif à la voie
        float yActuel = vehicule->getY();
        float yRouteOriginale = (yActuel < 400) ? 250.0f : 550.0f;
        float ecartY = fabsf(yActuel - yRouteOriginale);
        if (ecartY > 1.0f) {
            float vitesseRetour = 60.0f; // px/s
            if (yActuel < yRouteOriginale)
                vehicule->setPosition(vehicule->getX(), std::min(yRouteOriginale, yActuel + vitesseRetour * deltaTime));
            else
                vehicule->setPosition(vehicule->getX(), std::max(yRouteOriginale, yActuel - vitesseRetour * deltaTime));
        }
    }
}

void Simulation::gererVehiculeUrgence(std::unique_ptr<Vehicule>& vehicule, float deltaTime, const CollisionInfo& collisionInfo) {
    if (vehicule->getType() == "Police" || vehicule->getType() == "Ambulance" || vehicule->getType() == "Pompiers") {
        if (collisionInfo.vehiculeDevant && collisionInfo.vehiculeNormalArreteDevant) {
            // CAS 1 : Véhicule d'urgence peut déplacer un véhicule normal arrêté directement devant
            // Chercher le véhicule normal devant pour le déplacer
            bool vehiculeDeplace = false;
            for (auto& autreVehicule : vehicules) {
                if (!autreVehicule->estVehiculeUrgence()) {
                    float distanceX = autreVehicule->getX() - vehicule->getX();
                    float distanceY = fabsf(vehicule->getY() - autreVehicule->getY());
                    
                    // CAS 1A : Véhicule normal très proche (moins de 60 pixels) - déplacement immédiat
                    if (distanceX > 0 && distanceX < 60 && distanceY < 30) {
                        deplacerVehiculeNormalParUrgence(autreVehicule, deltaTime);
                        vehiculeDeplace = true;
                    }
                    // CAS 1B : Plusieurs véhicules normaux en file - déplacer tous ceux qui sont proches
                    else if (distanceX > 0 && distanceX < 120 && distanceY < 30) {
                        // Déplacer aussi les véhicules un peu plus loin pour créer un passage
                        deplacerVehiculeNormalParUrgence(autreVehicule, deltaTime);
                    }
                }
            }
            
            if (vehiculeDeplace) {
                // Le véhicule d'urgence continue sa route normalement
                vehicule->setVitesse(3.0f);
                vehicule->deplacer(deltaTime);
                return;
            }
            
            // CAS 2 : Véhicule normal arrêté à un feu rouge - vérifier et déplacer
            for (auto& autreVehicule : vehicules) {
                if (!autreVehicule->estVehiculeUrgence()) {
                    float distanceX = autreVehicule->getX() - vehicule->getX();
                    float distanceY = fabsf(vehicule->getY() - autreVehicule->getY());
                    
                    // Si le véhicule normal est arrêté à un feu rouge devant l'urgence
                    if (distanceX > 0 && distanceX < 100 && distanceY < 30) {
                        bool arreteAuFeu = verifierFeuxRouge(autreVehicule);
                        if (arreteAuFeu) {
                            // CAS 2A : Déplacer le véhicule normal arrêté au feu rouge
                            deplacerVehiculeNormalParUrgence(autreVehicule, deltaTime);
                            vehicule->setVitesse(3.0f);
                            vehicule->deplacer(deltaTime);
                            return;
                        }
                    }
                }
            }
            
            // Si le véhicule normal n'a pas été déplacé, utiliser la méthode de dépassement classique
            // Véhicule d'urgence rencontre un véhicule normal arrêté : DÉPASSER
            // Changer de trajectoire (déplacer vers le haut ou le bas pour dépasser)
            float yActuel = vehicule->getY();
            float nouvelleY = yActuel;
            float yRouteOriginale = (yActuel < 400) ? 250.0f : 550.0f;
            
            // Dépasser en changeant de ligne (vers le haut ou le bas)
            if (yActuel < 400) {
                // Route du haut : dépasser par le haut
                nouvelleY = yActuel - 30;
                if (nouvelleY < 200) nouvelleY = 200; // Limite supérieure
            } else {
                // Route du bas : dépasser par le bas
                nouvelleY = yActuel + 30;
                if (nouvelleY > 600) nouvelleY = 600; // Limite inférieure
            }
            
            // Changer de trajectoire pour dépasser
            vehicule->setPosition(vehicule->getX(), nouvelleY);
            vehicule->setVitesse(3.0f);
            vehicule->deplacer(deltaTime);
            
            // Après dépassement, revenir sur la route d'origine
            float distanceX = vehicule->getX() - collisionInfo.xVehiculeDevant;
            if (distanceX > 80) { // Après avoir dépassé (80 pixels après)
                // Revenir sur la route d'origine
                vehicule->setPosition(vehicule->getX(), yRouteOriginale);
            }
        } else if (collisionInfo.vehiculeDevant) {
            // Véhicule d'urgence devant un autre véhicule d'urgence : s'arrêter
            vehicule->setVitesse(0.0f);
        } else {
            // Pas de véhicule devant : vitesse normale
            vehicule->setVitesse(3.0f);
            vehicule->deplacer(deltaTime);
        }
        
        // Vérification APRÈS déplacement : empêcher collision
        float distanceMin = 50.0f;
        for (const auto& autreVehicule : vehicules) {
            if (vehicule.get() != autreVehicule.get()) {
                float distanceX = autreVehicule->getX() - vehicule->getX();
                float distanceY = fabsf(vehicule->getY() - autreVehicule->getY());
                
                // Si collision détectée
                if (distanceX >= -5 && distanceX < distanceMin && distanceY < 20) {
                    // Éviter la collision en changeant de trajectoire
                    if (!autreVehicule->estVehiculeUrgence()) {
                        // Dépasser le véhicule normal
                        float yActuel = vehicule->getY();
                        float nouvelleY = (yActuel < 400) ? 250 - 30 : 550 - 30;
                        vehicule->setPosition(vehicule->getX(), nouvelleY);
                    } else {
                        // S'arrêter si c'est un autre véhicule d'urgence
                        vehicule->setPosition(autreVehicule->getX() - distanceMin, vehicule->getY());
                        vehicule->setVitesse(0.0f);
                    }
                }
            }
        }
    }
}

void Simulation::mettreAJourVehicules(float deltaTime) {
    // Mettre à jour les véhicules
    for (auto& vehicule : vehicules) {
        if (!vehicule->estVehiculeUrgence()) {
            gererVehiculeNormal(vehicule, deltaTime);
        } else {
            CollisionInfo collisionInfo = verifierCollisions(vehicule);
            gererVehiculeUrgence(vehicule, deltaTime, collisionInfo);
        }
    }
}

void Simulation::dessiner() const {
    BeginDrawing();
    ClearBackground((Color){144, 238, 144, 255}); // Fond vert (herbe)
    
    // Dessiner la ville (routes, maisons, arbres)
    ville.dessiner();
    
    // Dessiner les feux
    dessinerFeux();
    
    // Dessiner les véhicules
    dessinerVehicules();
    
    // Dessiner l'interface
    dessinerInterface();
    
    EndDrawing();
}

void Simulation::dessinerFeux() const {
    for (const auto& feu : feux) {
        feu.dessiner();
    }
}

void Simulation::dessinerVehicules() const {
    for (const auto& vehicule : vehicules) {
        vehicule->dessiner();
    }
}

void Simulation::dessinerInterface() const {
    // Panneau d'information moderne en haut à droite (ajusté pour ne pas couper la route)
    int panelX = Ville::getLargeur() - 220;
    int panelY = 10;
    int panelWidth = 210;
    int panelHeight = 180; // Réduit pour ne pas couper la route
    
    // Fond du panneau avec ombre
    DrawRectangle(panelX - 2, panelY - 2, panelWidth + 4, panelHeight + 4, DARKGRAY);
    DrawRectangle(panelX, panelY, panelWidth, panelHeight, (Color){240, 240, 240, 255});
    DrawRectangleLines(panelX, panelY, panelWidth, panelHeight, (Color){200, 200, 200, 255});
    
    // Titre du panneau
    DrawText("SIMULATION", panelX + 10, panelY + 10, 18, (Color){50, 50, 50, 255});
    DrawText("DE CIRCULATION", panelX + 10, panelY + 30, 18, (Color){50, 50, 50, 255});
    DrawLine(panelX + 10, panelY + 50, panelX + panelWidth - 10, panelY + 50, (Color){200, 200, 200, 255});
    
    // Légende des véhicules - style moderne - 2 éléments par ligne
    int yLegende = panelY + 60;
    DrawText("LEGENDE", panelX + 10, yLegende, 14, (Color){80, 80, 80, 255});
    yLegende += 25;
    
    // Ligne 1 : Police (bleu) et Ambulance (blanc)
    // Police (bleu) - gauche
    DrawRectangle(panelX + 10, yLegende, 25, 18, BLUE);
    DrawRectangleLines(panelX + 10, yLegende, 25, 18, (Color){30, 30, 150, 255});
    DrawText("Police", panelX + 40, yLegende + 3, 12, (Color){50, 50, 50, 255});
    
    // Ambulance (blanc) - droite
    DrawRectangle(panelX + 110, yLegende, 25, 18, WHITE);
    DrawRectangleLines(panelX + 110, yLegende, 25, 18, (Color){150, 150, 150, 255});
    DrawText("Ambulance", panelX + 140, yLegende + 3, 12, (Color){50, 50, 50, 255});
    yLegende += 22;
    
    // Ligne 2 : Pompiers (rouge) et Normal (noir)
    // Pompiers (rouge) - gauche
    DrawRectangle(panelX + 10, yLegende, 25, 18, RED);
    DrawRectangleLines(panelX + 10, yLegende, 25, 18, (Color){150, 30, 30, 255});
    DrawText("Pompiers", panelX + 40, yLegende + 3, 12, (Color){50, 50, 50, 255});
    
    // Normal (noir) - droite
    DrawRectangle(panelX + 110, yLegende, 25, 18, BLACK);
    DrawRectangleLines(panelX + 110, yLegende, 25, 18, (Color){100, 100, 100, 255});
    DrawText("Normal", panelX + 140, yLegende + 3, 12, (Color){50, 50, 50, 255});
    
    // Panneau d'information des feux en bas à gauche
    int panelFeuxX = 10;
    int panelFeuxY = 650; // Position fixe au-dessus de la route du bas (qui se termine à Y=600)
    int panelFeuxWidth = 280;
    int panelFeuxHeight = 100; // Réduit pour ne pas couper la route
    
    // Fond du panneau feux
    DrawRectangle(panelFeuxX - 2, panelFeuxY - 2, panelFeuxWidth + 4, panelFeuxHeight + 4, DARKGRAY);
    DrawRectangle(panelFeuxX, panelFeuxY, panelFeuxWidth, panelFeuxHeight, (Color){240, 240, 240, 255});
    DrawRectangleLines(panelFeuxX, panelFeuxY, panelFeuxWidth, panelFeuxHeight, (Color){200, 200, 200, 255});
    
    // Titre
    DrawText("FEUX DE CIRCULATION", panelFeuxX + 10, panelFeuxY + 10, 16, (Color){50, 50, 50, 255});
    DrawLine(panelFeuxX + 10, panelFeuxY + 30, panelFeuxX + panelFeuxWidth - 10, panelFeuxY + 30, (Color){200, 200, 200, 255});
    
    // Informations sur les feux
    DrawCircle(panelFeuxX + 15, panelFeuxY + 50, 6, RED);
    DrawText("= Arret", panelFeuxX + 30, panelFeuxY + 45, 12, (Color){50, 50, 50, 255});
    
    DrawCircle(panelFeuxX + 15, panelFeuxY + 70, 6, ORANGE);
    DrawText("= Arret", panelFeuxX + 30, panelFeuxY + 65, 12, (Color){50, 50, 50, 255});
    
    DrawCircle(panelFeuxX + 120, panelFeuxY + 50, 6, GREEN);
    DrawText("= Passage", panelFeuxX + 135, panelFeuxY + 45, 12, (Color){50, 50, 50, 255});
    
    // Statistiques en bas à droite
    int nbUrgence = 0;
    int nbNormal = 0;
    for (const auto& vehicule : vehicules) {
        if (vehicule->estVehiculeUrgence()) {
            nbUrgence++;
        } else {
            nbNormal++;
        }
    }
    
    int statsX = Ville::getLargeur() - 220;
    int statsY = 650; // Position fixe au-dessus de la route du bas
    DrawText(TextFormat("Urgence: %d", nbUrgence), statsX + 10, statsY, 12, BLUE);
    DrawText(TextFormat("Normaux: %d", nbNormal), statsX + 10, statsY + 20, 12, (Color){50, 50, 50, 255});
}

