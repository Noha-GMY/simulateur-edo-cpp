//
// Created by nohag on 19/11/2026.
//

#ifndef SIMULATOR_VARIABLE_H
#define SIMULATOR_VARIABLE_H

#include "ITimeDiscretization.h"
#include <string>
#include <vector>

namespace Solver {
    class Variable {
        ITimeDiscretization const* m_time_discretization;
        std::vector<double> m_value;

    public:
        explicit Variable(ITimeDiscretization const* time_discretization);

        double& operator()(double time);
        double const& operator()(double time) const;
        void print(const std::string& name) const;
    };
}

#endif // SIMULATOR_VARIABLE_H
