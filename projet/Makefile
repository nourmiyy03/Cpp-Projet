# Makefile pour le projet de simulation de circulation
# Utilise Raylib pour l'affichage graphique

# Compilateur
CXX = g++

# Dossiers
INCLUDE_DIR = include
LIB_DIR = lib
SRC_DIR = .

# Fichiers sources
SOURCES = main.cpp Vehicule.cpp FeuCirculation.cpp Ville.cpp Simulation.cpp

# Nom de l'exécutable
TARGET = simulation_circulation

# Flags de compilation
CXXFLAGS = -std=c++14 -Wall -Wextra -I$(INCLUDE_DIR)
LDFLAGS = -L$(LIB_DIR) -lraylib -lopengl32 -lgdi32 -lwinmm

# Règle par défaut
all: $(TARGET)

# Compilation directe sans fichiers objets intermédiaires
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

# Nettoyage
clean:
	rm -f $(TARGET)

# Réexécution
rebuild: clean all

.PHONY: all clean rebuild

