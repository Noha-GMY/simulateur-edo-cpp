//
// Created by nohag on 26/11/2026.
//
#include"Variable.h"
#ifndef SIMULATOR_RUNGE_KUTTA_2_H
#define SIMULATOR_RUNGE_KUTTA_2_H
namespace Computer {
    class RK2Integrator {
    public:
        static void update(Solver::Variable& variable, double time, double step_time);
    };
}
#endif //SIMULATOR_RUNGE_KUTTA_2_H
