# Simulateur d'équations différentielles en C++20

Résolution numérique d'une équation différentielle ordinaire du premier ordre avec les schémas d'Euler explicite et de Runge-Kutta 2, comparés à la solution exacte.

Projet réalisé en Master 1 de Mathématiques Appliquées (parcours AMS, Université Paris-Saclay), à partir des travaux dirigés du cours « Programmation Orientée Objet pour le Calcul Scientifique ». Le sujet et l'architecture générale viennent de l'énoncé du cours.

## Problème résolu

Le code traite l'équation modèle

$$y'(t) = t, \qquad y(t_0) = t_0,$$

dont la solution exacte est $y(t) = t_0 + (t^2 - t_0^2)/2$. Elle sert à valider les schémas.

| Schéma | Formule |
|---|---|
| Euler explicite | $y_{n+1} = y_n + \Delta t \, t_n$ |
| Runge-Kutta 2 (point milieu) | $y_{n+1} = y_n + \Delta t \, (t_n + \Delta t / 2)$ |

## Résultats

Erreur au temps final sur l'intervalle [0, 4], où la solution exacte vaut 8 :

| Pas de temps | Erreur Euler | Erreur RK2 |
|---|---|---|
| 1 | 2 | 0 |
| 0,5 | 1 | 0 |
| 0,1 | 0,2 | 0 (à la précision machine) |
| 0,01 | 0,02 | 0 (à la précision machine) |

L'erreur d'Euler est proportionnelle au pas de temps, comme attendu pour un schéma d'ordre 1. RK2 est exact ici, car la règle du point milieu intègre exactement les fonctions affines.

## Architecture

| Classe | Rôle |
|---|---|
| `Problem` | Pilote la résolution et la boucle en temps |
| `Equation` | Condition initiale et avancée d'un pas de temps |
| `EulerIntegrator`, `RK2Integrator` | Schémas d'intégration, passés en paramètre template |
| `ITimeDiscretization` | Interface abstraite de la discrétisation en temps |
| `UniformTimeDiscretization` | Discrétisation à pas constant |
| `Variable` | Stockage de la solution discrète et export dans un fichier `.dat` |
| `Timer` | Mesure des temps de calcul avec `std::chrono` |

Le choix du schéma se fait à la compilation (templates) et celui de la discrétisation à l'exécution (polymorphisme).

## Compiler et exécuter

Il faut un compilateur C++20, CMake (3.10 ou plus) et GoogleTest. Sous Ubuntu ou WSL :

```bash
sudo apt install build-essential cmake libgtest-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/Simulator
```

Le programme affiche les solutions et écrit `euler.dat`, `rk2.dat` et `exact.dat` (deux colonnes : temps, valeur).

## Tests

```bash
ctest --test-dir build
```

Les tests unitaires (GoogleTest) couvrent la discrétisation, le stockage, les deux schémas, la gestion d'un pointeur nul et le chronomètre.

## Limites et suite possible

Le second membre est fixé à $f(t) = t$. L'étape suivante serait de passer $f(t, y)$ en paramètre pour traiter d'autres équations.
