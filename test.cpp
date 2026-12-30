#include <gtest/gtest.h>
#include <stdexcept>
#include "Problem.h"
#include "Equation.h"
#include "UniformTimeDiscretization.h"
#include "Variable.h"
#include "EulerIntegrator.h"
#include "RungeKutta2.h"
#include "Timer.h"

TEST(UnitaryTest, EquationTest) {
    Solver::UniformTimeDiscretization time_disc{0, 4, 1};
    Solver::Variable y{&time_disc};
    Computer::Equation eq;
    EXPECT_NO_THROW(eq.compute_initial_condition(y, 0.0));
    EXPECT_DOUBLE_EQ(y(0.0), 0.0);
    EXPECT_NO_THROW(eq.compute(0.0,1.0,y));
}

TEST(UnitaryTest, UniformTimeDiscretizationTest) {
    Solver::UniformTimeDiscretization time_disc{0, 4, 1};
    EXPECT_DOUBLE_EQ(time_disc.init_time(), 0);
    EXPECT_DOUBLE_EQ(time_disc.final_time(), 4);
    EXPECT_DOUBLE_EQ(time_disc.step_time(), 1);
}

TEST(UnitaryTest, ProblemTest) {
    // Vérifie que le constructeur rejette bien un pointeur nul
    EXPECT_THROW(Solver::Problem{nullptr}, std::invalid_argument);

    // Vérifie l'exécution nominale avec la discrétisation uniforme
    Solver::Problem prob{new Solver::UniformTimeDiscretization{0, 4, 1}};
    EXPECT_NO_THROW(prob.solve());
}

TEST(UnitaryTest, VariableTest) {
    Solver::UniformTimeDiscretization time_disc{0, 4, 1};
    Solver::Variable y{&time_disc};
    EXPECT_DOUBLE_EQ(y(0.0), 0.0);
    EXPECT_DOUBLE_EQ(y(4.0), 0.0);
    y(2.0) = 5.0;
    EXPECT_DOUBLE_EQ(y(2.0), 5.0);
    EXPECT_NO_THROW(y.print("variable_test"));
}

TEST(UnitaryTest, EulerIntegratorTest) {
    Solver::UniformTimeDiscretization time_disc{0, 4, 1};
    Solver::Variable y{&time_disc};
    Computer::Equation eq;
    eq.compute_initial_condition(y, 0.0);
    for (int i = 0; i < time_disc.nbIterations(); ++i) {
        eq.compute_by_integrator<Computer::EulerIntegrator>(i * 1.0, 1.0, y);
    }
    EXPECT_DOUBLE_EQ(y(4.0), 6.0);
}

TEST(UnitaryTest, RungeKutta2Test) {
    Solver::UniformTimeDiscretization time_disc{0, 4, 1};
    Solver::Variable y{&time_disc};
    Computer::Equation eq;
    eq.compute_initial_condition(y, 0.0);
    for (int i = 0; i < time_disc.nbIterations(); ++i) {
        eq.compute_by_integrator<Computer::RK2Integrator>(i * 1.0, 1.0, y);
    }
    EXPECT_DOUBLE_EQ(y(4.0), 8.0);
}

TEST(UnitaryTest, TimerTest) {
    Solver::Timer timer;
    EXPECT_NO_THROW(timer.start());
    EXPECT_NO_THROW(timer.stop());
    EXPECT_NO_THROW(timer.print("timer_test"));
}

TEST(UnitaryTest, ProblemParallelTest) {
    Solver::Problem prob{new Solver::UniformTimeDiscretization{0, 4, 1}};
    EXPECT_NO_THROW(prob.solve_parallel());
}