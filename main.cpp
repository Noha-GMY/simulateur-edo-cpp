#include "Problem.h"
#include "UniformTimeDiscretization.h"

int main() {
    Solver::Problem problem{new Solver::UniformTimeDiscretization{0, 4, 1}};
    problem.solve();

    Solver::Problem big_problem{new Solver::UniformTimeDiscretization{0, 4, 4e-6}};
    big_problem.solve(false);
    big_problem.solve_parallel(false);
    return 0;
}
