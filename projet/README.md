# Simulation de Circulation - Projet C++ avec Raylib

Ce projet simule la circulation de véhicules dans une ville avec des feux de circulation. Les véhicules respectent les règles de circulation et les véhicules d'urgence ont la priorité.

## Structure du Projet

### Fichiers de Véhicules
- **Vehicule.h / Vehicule.cpp** : Classes pour les différents types de véhicules
  - `Vehicule` : Classe de base pour tous les véhicules
  - `VehiculePolice` : Véhicule de police (bleu) - priorité
  - `VehiculeAmbulance` : Ambulance (blanc avec croix rouge) - priorité
  - `VehiculeNormal` : Véhicules normaux avec différentes couleurs

### Fichiers de Feux de Circulation
- **FeuCirculation.h / FeuCirculation.cpp** : Gestion des feux de circulation
  - États : ROUGE, ORANGE, VERT
  - Changement automatique des couleurs selon le temps

### Fichier Principal
- **main.cpp** : Simulation principale avec :
  - Routes de la ville
  - Feux de circulation
  - Véhicules qui circulent
  - Logique de priorité pour les véhicules d'urgence

## Fonctionnalités

✅ **Véhicules avec couleurs** : Chaque type de véhicule a sa propre couleur
- Police : Bleu
- Ambulance : Blanc avec croix rouge
- Véhicules normaux : Couleurs variées (rouge, vert, jaune, violet, etc.)

✅ **Feux de circulation** : Trois couleurs
- 🔴 Rouge : Arrêt obligatoire
- 🟠 Orange : Arrêt obligatoire
- 🟢 Vert : Passage autorisé

✅ **Respect des feux** : Les véhicules normaux s'arrêtent au rouge et à l'orange

✅ **Priorité aux véhicules d'urgence** : Les véhicules de police et les ambulances peuvent toujours passer, même au feu rouge

✅ **Circulation fluide** : Les véhicules circulent sur les routes sans erreur

## Compilation

### Prérequis
- Compilateur C++ (g++ ou MinGW sur Windows)
- Bibliothèque Raylib (déjà incluse dans le projet)

### Compilation avec Makefile

```bash
make
```

### Compilation manuelle

```bash
g++ -std=c++11 -Iinclude -c main.cpp -o main.o
g++ -std=c++11 -Iinclude -c Vehicule.cpp -o Vehicule.o
g++ -std=c++11 -Iinclude -c FeuCirculation.cpp -o FeuCirculation.o
g++ main.o Vehicule.o FeuCirculation.o -o simulation_circulation -Llib -lraylib -lopengl32 -lgdi32 -lwinmm
```

## Exécution

```bash
./simulation_circulation
```

ou sur Windows :

```bash
simulation_circulation.exe
```

## Utilisation

- La simulation démarre automatiquement
- Observez les véhicules circuler sur les routes
- Les feux changent automatiquement de couleur
- Les véhicules normaux s'arrêtent au rouge/orange
- Les véhicules d'urgence (police et ambulance) passent toujours

## Nettoyage

Pour supprimer les fichiers compilés :

```bash
make clean
```

## Auteur

Projet créé pour la simulation de circulation avec C++ et Raylib.

