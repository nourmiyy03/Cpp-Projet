#include "Ville.h"

Ville::Ville() {
}

void Ville::dessinerArbres() const {
    // Arbres en haut (placés entre les maisons pour éviter les collisions)
    // Maisons à X=100, 300, 500, 700... donc arbres à X=180, 380, 580, 780...
    for (int i = 100; i < LARGEUR_ECRAN - 100; i += 200) {
        int xArbre = i + 80; // Milieu entre deux maisons (100+60=160, donc 180 est au centre)
        if (xArbre < LARGEUR_ECRAN - 20) {
            DrawRectangle(xArbre, 150, 8, 20, (Color){101, 67, 33, 255});
            DrawCircle(xArbre + 4, 145, 15, (Color){34, 139, 34, 255});
            DrawCircle(xArbre + 4, 145, 12, GREEN);
        }
    }
    
    // Arbres entre les routes (pas de maisons ici, donc on peut garder l'espacement régulier)
    for (int i = 50; i < LARGEUR_ECRAN - 50; i += 120) {
        DrawRectangle(i, 350, 8, 20, (Color){101, 67, 33, 255});
        DrawCircle(i + 4, 345, 15, (Color){34, 139, 34, 255});
        DrawCircle(i + 4, 345, 12, GREEN);
    }
    
    // Arbres en bas (placés entre les maisons pour éviter les collisions)
    // Maisons en bas à X=150, 330, 510, 690... donc arbres à X=240, 420, 600, 780...
    for (int i = 150; i < LARGEUR_ECRAN - 100; i += 180) {
        int xArbre = i + 90; // Milieu entre deux maisons (150+60=210, donc 240 est au centre)
        if (xArbre < LARGEUR_ECRAN - 20) {
            DrawRectangle(xArbre, 650, 8, 20, (Color){101, 67, 33, 255});
            DrawCircle(xArbre + 4, 645, 15, (Color){34, 139, 34, 255});
            DrawCircle(xArbre + 4, 645, 12, GREEN);
        }
    }
}

void Ville::dessinerMaisons() const {
    // Maisons en haut (au-dessus de la première route)
    for (int i = 100; i < LARGEUR_ECRAN - 100; i += 200) {
        // Corps de la maison
        DrawRectangle(i, 50, 60, 80, (Color){200, 150, 100, 255});
        DrawRectangleLines(i, 50, 60, 80, (Color){150, 100, 50, 255});
        // Toit
        DrawTriangle((Vector2){(float)i, 50.0f}, (Vector2){(float)(i + 30), 20.0f}, (Vector2){(float)(i + 60), 50.0f}, (Color){139, 69, 19, 255});
        // Porte
        DrawRectangle(i + 20, 100, 20, 30, (Color){101, 67, 33, 255});
        // Fenêtres
        DrawRectangle(i + 5, 70, 15, 15, (Color){135, 206, 250, 255});
        DrawRectangle(i + 40, 70, 15, 15, (Color){135, 206, 250, 255});
    }
    
    // Maisons en bas (en-dessous de la deuxième route)
    for (int i = 150; i < LARGEUR_ECRAN - 100; i += 180) {
        // Corps de la maison
        DrawRectangle(i, 650, 60, 80, (Color){180, 130, 80, 255});
        DrawRectangleLines(i, 650, 60, 80, (Color){130, 80, 30, 255});
        // Toit
        DrawTriangle((Vector2){(float)i, 650.0f}, (Vector2){(float)(i + 30), 620.0f}, (Vector2){(float)(i + 60), 650.0f}, (Color){139, 69, 19, 255});
        // Porte
        DrawRectangle(i + 20, 700, 20, 30, (Color){101, 67, 33, 255});
        // Fenêtres
        DrawRectangle(i + 5, 670, 15, 15, (Color){135, 206, 250, 255});
        DrawRectangle(i + 40, 670, 15, 15, (Color){135, 206, 250, 255});
    }
}

void Ville::dessinerRoutes() const {
    // Route horizontale principale avec un design amélioré
    DrawRectangle(0, 200, LARGEUR_ECRAN, 100, DARKGRAY);
    DrawRectangle(0, 500, LARGEUR_ECRAN, 100, DARKGRAY);
    
    // Lignes blanches pointillées au milieu des routes (design amélioré)
    for (int i = 0; i < LARGEUR_ECRAN; i += 30) {
        // Lignes plus longues et plus espacées
        DrawRectangle(i, 247, 15, 6, WHITE);
        DrawRectangle(i, 547, 15, 6, WHITE);
    }
    
    // Bordures des routes avec double ligne (design professionnel)
    // Ligne extérieure jaune
    DrawLine(0, 200, LARGEUR_ECRAN, 200, YELLOW);
    DrawLine(0, 300, LARGEUR_ECRAN, 300, YELLOW);
    DrawLine(0, 500, LARGEUR_ECRAN, 500, YELLOW);
    DrawLine(0, 600, LARGEUR_ECRAN, 600, YELLOW);
    
    // Ligne intérieure blanche pour un effet de bordure double
    DrawLine(0, 201, LARGEUR_ECRAN, 201, WHITE);
    DrawLine(0, 299, LARGEUR_ECRAN, 299, WHITE);
    DrawLine(0, 501, LARGEUR_ECRAN, 501, WHITE);
    DrawLine(0, 599, LARGEUR_ECRAN, 599, WHITE);
    
    // Lignes latérales pour séparer les voies (optionnel)
    DrawLine(0, 250, LARGEUR_ECRAN, 250, WHITE);
    DrawLine(0, 550, LARGEUR_ECRAN, 550, WHITE);
}

void Ville::dessiner() const {
    // Dessiner les maisons et arbres (en arrière-plan)
    dessinerMaisons();
    dessinerArbres();
    
    // Dessiner les routes
    dessinerRoutes();
}

