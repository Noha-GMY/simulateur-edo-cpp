//
// Created by nohag on 26/11/2026.
//

#include "EulerIntegrator.h"
namespace Computer {
    void EulerIntegrator::update(Solver::Variable& variable, double time, double step_time) {
        variable(time +step_time)= variable(time)+step_time*time;
    }
}