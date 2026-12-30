#ifndef SIMULATOR_ITIMEDISCRETIZATION_H
#define SIMULATOR_ITIMEDISCRETIZATION_H

namespace Solver {
    class ITimeDiscretization {
    public:
        virtual ~ITimeDiscretization() = default;

        virtual double init_time() const = 0;
        virtual double final_time() const = 0;
        virtual double step_time() const = 0;
        virtual int nbPoints() const = 0;
        virtual int nbIterations() const = 0;
        virtual int iteration(double time) const = 0;
    };
}

#endif // SIMULATOR_ITIMEDISCRETIZATION_H
