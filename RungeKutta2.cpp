//
// Created by nohag on 26/11/2026.
//

#include "RungeKutta2.h"
#include "Variable.h"
namespace Computer {
    void RK2Integrator::update(Solver::Variable& variable, double time, double step_time) {
        variable(time + step_time) = variable(time) + step_time * (time + step_time / 2.0);
    }
}
