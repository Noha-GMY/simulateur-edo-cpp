#include "UniformTimeDiscretization.h"
#include <cmath>

namespace Solver {
    UniformTimeDiscretization::UniformTimeDiscretization(double init_time, double final_time, double step_time)
        : m_init_time{init_time}, m_final_time{final_time}, m_step_time{step_time} {}

    double UniformTimeDiscretization::init_time() const { return m_init_time; }
    double UniformTimeDiscretization::final_time() const { return m_final_time; }
    double UniformTimeDiscretization::step_time() const { return m_step_time; }

    int UniformTimeDiscretization::nbIterations() const {
        return static_cast<int>(std::floor((m_final_time - m_init_time) / m_step_time + 1e-9));
    }

    int UniformTimeDiscretization::nbPoints() const {
        return nbIterations() + 1;
    }

    int UniformTimeDiscretization::iteration(double time) const {
        return static_cast<int>(std::round((time - m_init_time) / m_step_time));
    }
}
