#include "playerpaddle.h"

PlayerPaddle::PlayerPaddle(Scene* scene, QObject* parent)
    : QObject{parent}, m_scene(scene)
{
    reset();
}

void PlayerPaddle::reset()
{
    m_x = 0.0f;
    m_width = DEFAULT_WIDTH;
    m_height = DEFAULT_HEIGHT;

    emit xChanged();
    emit widthChanged();
}

void PlayerPaddle::moveX(const float x)
{
    if (m_x == x) return;

    bool isNegativeX = x < 0;
    int xBoundary = calculateXBoundary();

    if(isNegativeX){
        m_x = 0;
    } else if(x > xBoundary){
        m_x = xBoundary;
    } else {
        m_x = x;
    }

    emit xChanged();
}

int PlayerPaddle::calculateXBoundary()
{
    return m_scene->size() - m_width;
}

void PlayerPaddle::setWidth(const int width)
{
    m_width = width;
    emit widthChanged();

    moveX(m_x);
}
