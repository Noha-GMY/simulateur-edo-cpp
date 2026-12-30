//
// Created by nohag on 12/11/2026.
//

#include "Equation.h"
#include <iostream>
#include "Variable.h"
#include <cmath>
#include <functional>

namespace Computer {
    void Equation::compute(double time, double step_time, Solver::Variable& variable) const {
        std::cout << "--- compute equation at time : " << time << " ---" << std::endl;
        Euler_explicit(time, step_time, variable);
    }

    void Equation::compute_initial_condition(Solver::Variable& variable, double init_time) const {
        variable(init_time) = init_time;
    }

    void Equation::Euler_explicit(double time , double step_time, Solver::Variable& variable) const{
       variable(time+step_time)=variable(time)+step_time*time;

    }
}
