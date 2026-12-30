//
// Created by nohag on 12/11/2026.
//

#ifndef SIMULATOR_EQUATION_H
#define SIMULATOR_EQUATION_H

#include "Variable.h"

namespace Computer {
    class Equation {
    public:
        void compute(double time, double step_time , Solver::Variable& variable) const;
        void compute_initial_condition(Solver::Variable& variable, double init_time) const;
        void Euler_explicit(double time , double step_time, Solver::Variable& variable)const;
        template <typename Integrator>
        void compute_by_integrator(double time, double step_time , Solver::Variable& variables)const {
            Integrator::update(variables,time,step_time);
        }
    };
}

#endif //SIMULATOR_EQUATION_H
