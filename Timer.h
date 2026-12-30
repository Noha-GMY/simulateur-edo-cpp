#ifndef SIMULATOR_TIMER_H
#define SIMULATOR_TIMER_H

#include <chrono>
#include <string>

namespace Solver {
    class Timer {
        std::chrono::steady_clock::time_point m_start;
        std::chrono::steady_clock::time_point m_stop;

    public:
        void start();
        void stop();
        void print(const std::string& label) const;
    };
}

#endif // SIMULATOR_TIMER_H
