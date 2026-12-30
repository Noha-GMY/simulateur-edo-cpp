#include "Problem.h"
#include "Variable.h"
#include <iostream>
#include <stdexcept>
#include <thread>
#include "EulerIntegrator.h"
#include "RungeKutta2.h"
#include "Timer.h"

namespace Solver {
    Problem::Problem(ITimeDiscretization* time_discretization)
        : m_time_discretization{time_discretization} {
        if (m_time_discretization == nullptr) {
            throw std::invalid_argument("Time discretization pointer cannot be null");
        }
    }

    Problem::~Problem() {
        delete m_time_discretization;
    }

    void Problem::solve(bool verbose) const {
        Timer total_timer;
        total_timer.start();

        const double t_ini = m_time_discretization->init_time();
        const double t_final = m_time_discretization->final_time();
        const double dt = m_time_discretization->step_time();

        if (verbose) {
            std::cout << "--- Solve problem between t_ini = " << t_ini
                      << " and t_final = " << t_final
                      << " with timestep = " << dt << "---" << std::endl;
        }

        Variable y{m_time_discretization};
        m_equation.compute_initial_condition(y, t_ini);
        Variable y_rk2{m_time_discretization};
        m_equation.compute_initial_condition(y_rk2, t_ini);
        Variable y_exact{m_time_discretization};

        auto sol_exact = [t_ini](Variable& v, double time) {
            v(time) = t_ini + (time * time - t_ini * t_ini) / 2.0;
        };
        sol_exact(y_exact, t_ini);

        const int nb_iterations = m_time_discretization->nbIterations();

        Timer loop_timer;
        loop_timer.start();
        for (int i = 0; i < nb_iterations; ++i) {
            const double t = t_ini + i * dt;
            m_equation.compute_by_integrator<Computer::EulerIntegrator>(t, dt, y);
            m_equation.compute_by_integrator<Computer::RK2Integrator>(t, dt, y_rk2);
            sol_exact(y_exact, t + dt);
        }
        loop_timer.stop();

        if (verbose) {
            y.print("euler");
            y_rk2.print("rk2");
            y_exact.print("exact");
        }

        total_timer.stop();
        loop_timer.print("solve : boucle en temps");
        total_timer.print("solve : temps total");
    }

    void Problem::solve_parallel(bool verbose) const {
        Timer total_timer;
        total_timer.start();

        const double t_ini = m_time_discretization->init_time();
        const double t_final = m_time_discretization->final_time();
        const double dt = m_time_discretization->step_time();

        if (verbose) {
            std::cout << "--- Solve problem between t_ini = " << t_ini
                      << " and t_final = " << t_final
                      << " with timestep = " << dt << "---" << std::endl;
        }

        Variable y{m_time_discretization};
        m_equation.compute_initial_condition(y, t_ini);
        Variable y_rk2{m_time_discretization};
        m_equation.compute_initial_condition(y_rk2, t_ini);
        Variable y_exact{m_time_discretization};

        auto sol_exact = [t_ini](Variable& v, double time) {
            v(time) = t_ini + (time * time - t_ini * t_ini) / 2.0;
        };
        sol_exact(y_exact, t_ini);

        const int nb_iterations = m_time_discretization->nbIterations();

        Timer loop_timer;
        loop_timer.start();
        std::thread euler_thread([&]() {
            for (int i = 0; i < nb_iterations; ++i) {
                const double t = t_ini + i * dt;
                m_equation.compute_by_integrator<Computer::EulerIntegrator>(t, dt, y);
            }
        });
        std::thread rk2_thread([&]() {
            for (int i = 0; i < nb_iterations; ++i) {
                const double t = t_ini + i * dt;
                m_equation.compute_by_integrator<Computer::RK2Integrator>(t, dt, y_rk2);
            }
        });
        std::thread exact_thread([&]() {
            for (int i = 0; i < nb_iterations; ++i) {
                const double t = t_ini + i * dt;
                sol_exact(y_exact, t + dt);
            }
        });
        euler_thread.join();
        rk2_thread.join();
        exact_thread.join();
        loop_timer.stop();

        if (verbose) {
            y.print("euler");
            y_rk2.print("rk2");
            y_exact.print("exact");
        }

        total_timer.stop();
        loop_timer.print("solve_parallel : boucle en temps");
        total_timer.print("solve_parallel : temps total");
    }
}
