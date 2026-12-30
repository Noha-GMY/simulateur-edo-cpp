#ifndef SIMULATOR_PROBLEM_H
#define SIMULATOR_PROBLEM_H

#include "Equation.h"
#include "ITimeDiscretization.h"

namespace Solver {
    class Problem {
        ITimeDiscretization* m_time_discretization;
        Computer::Equation m_equation;

    public:
        explicit Problem(ITimeDiscretization* time_discretization);
        ~Problem();

        Problem(const Problem&) = delete;
        Problem& operator=(const Problem&) = delete;

        void solve(bool verbose = true) const;
        void solve_parallel(bool verbose = true) const;
    };
}

#endif // SIMULATOR_PROBLEM_H