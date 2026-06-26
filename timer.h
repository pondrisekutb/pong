#ifndef TIMER_H
#define TIMER_H

#include <QObject>

class Timer: public QObject
{
public:
    explicit Timer(const std::function<void()> process, QObject *parent = nullptr);
    virtual ~Timer() = default;

    void stop();
    void start();
    bool isActive() const { return m_isActive; }

protected:
    void timerEvent(QTimerEvent *event) override;

private:
    int m_timer = -1;
    bool m_isActive = false;
    std::function<void()> m_callback = nullptr;
};

#endif // TIMER_H
