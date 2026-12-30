#ifndef SIMULATOR_UNIFORMTIMEDISCRETIZATION_H
#define SIMULATOR_UNIFORMTIMEDISCRETIZATION_H

#include "ITimeDiscretization.h"

namespace Solver {
    class UniformTimeDiscretization : public ITimeDiscretization {
        double m_init_time;
        double m_final_time;
        double m_step_time;

    public:
        UniformTimeDiscretization(double init_time, double final_time, double step_time);

        double init_time() const override;
        double final_time() const override;
        double step_time() const override;
        int nbPoints() const override;
        int nbIterations() const override;
        int iteration(double time) const override;
    };
}

#endif // SIMULATOR_UNIFORMTIMEDISCRETIZATION_H
