//
// Created by nohag on 19/11/2026.
//

#include "Variable.h"
#include <fstream>
#include <iostream>

namespace Solver {
    Variable::Variable(ITimeDiscretization const* time_discretization)
        : m_time_discretization{time_discretization} {
        m_value.resize(m_time_discretization->nbPoints(), 0.0);
    }

    double& Variable::operator()(double time) {
        return m_value[m_time_discretization->iteration(time)];
    }

    double const& Variable::operator()(double time) const {
        return m_value[m_time_discretization->iteration(time)];
    }

    void Variable::print(const std::string& name) const {
        const double t_ini = m_time_discretization->init_time();
        const double dt = m_time_discretization->step_time();

        std::ofstream file{name + ".dat"};
        std::cout << "--- " << name << " ---" << std::endl;
        for (std::size_t i = 0; i < m_value.size(); ++i) {
            const double t = t_ini + static_cast<double>(i) * dt;
            std::cout << "t = " << t << " : " << m_value[i] << std::endl;
            file << t << " " << m_value[i] << "\n";
        }
    }
}
