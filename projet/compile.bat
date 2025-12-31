@echo off
echo Compilation du projet de simulation de circulation...
echo.

g++ -std=c++11 -Iinclude main.cpp Vehicule.cpp FeuCirculation.cpp Ville.cpp Simulation.cpp -o simulation_circulation.exe -Llib -lraylib -lopengl32 -lgdi32 -lwinmm

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Compilation reussie!
    echo Vous pouvez maintenant executer: simulation_circulation.exe
) else (
    echo.
    echo Erreur lors de la compilation!
)

pause

