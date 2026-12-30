#include "Timer.h"
#include <iostream>

namespace Solver {
    void Timer::start() {
        m_start = std::chrono::steady_clock::now();
    }

    void Timer::stop() {
        m_stop = std::chrono::steady_clock::now();
    }

    void Timer::print(const std::string& label) const {
        std::cout << label << " : "
                  << std::chrono::duration<double, std::milli>(m_stop - m_start).count()
                  << " ms" << std::endl;
    }
}
