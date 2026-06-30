#ifndef MINILIB_TIMER_H
#define MINILIB_TIMER_H
#include <functional>
#include <GLFW/glfw3.h>

class Timer {
    float duration_ms = 0.0f;
    double startTime_ms = 0.0f;

public:
    Timer(float duration_ms) : duration_ms(duration_ms) {};
    ~Timer() = default;
    void startTimer();
    void onTimerTimeout(const std::function<void ()> &func);

};



#endif //MINILIB_TIMER_H