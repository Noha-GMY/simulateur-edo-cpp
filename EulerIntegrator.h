//
// Created by nohag on 26/11/2026.
//
#include "Variable.h"
#ifndef SIMULATOR_EULERINTEGRATOR_H
#define SIMULATOR_EULERINTEGRATOR_H
namespace Computer {
    class EulerIntegrator {
    public:
        static void update(Solver::Variable& variable, double time, double step_time);
    };
}
#endif //SIMULATOR_EULERINTEGRATOR_H
