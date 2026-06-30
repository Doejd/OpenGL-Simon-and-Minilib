#include "../Headers/Timer.h"

void Timer::startTimer() {startTime_ms = glfwGetTime();}

void Timer::onTimerTimeout(const std::function<void ()> &func) {
    if (glfwGetTime() - startTime_ms >= duration_ms) return func();
}
