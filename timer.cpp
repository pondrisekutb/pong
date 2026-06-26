#include "timer.h"
#include <iostream>

Timer::Timer(const std::function<void ()> process, QObject *parent)
    : QObject(parent)
{
    m_callback = process;
    m_timer = startTimer(16, Qt::PreciseTimer); // 1000ms / 60fps = 16
}

void Timer::timerEvent(QTimerEvent *event)
{
    if(m_callback){
        m_callback();
    } else {
        std::cerr << "Callback method was not defined, nothing to process" << std::endl;
        killTimer(m_timer);
    }
}
