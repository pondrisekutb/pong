#include "ball.h"
#include <QRandomGenerator>

Ball::Ball(Scene* scene, QObject *parent)
    : QObject(parent), m_scene(scene)
{
    reset();
}

void Ball::step(float speed = STEP_MIN_SPEED)
{
    m_x += m_dx * speed;
    m_y += m_dy * speed;

    emit xChanged();
    emit yChanged();
}

void Ball::stop()
{
    m_dx = 0.0f;
    m_dy = 0.0f;

    emit dxChanged();
    emit dyChanged();
}

void Ball::reset()
{
    centerBallInScene();
    generateRandomCoord(m_dx);
    generateRandomCoord(m_dy);

    emit xChanged();
    emit yChanged();
    emit dyChanged();
    emit dxChanged();
}

void Ball::centerBallInScene()
{
    int halfSceneSize = m_scene->size() / 2;
    int halfBallSize = m_size / 2;

    m_x = m_y = halfSceneSize - halfBallSize;
}

void Ball::generateRandomCoord(float& coordinate)
{
    float sign = (QRandomGenerator::global()->bounded(0, 2) == 0) ? LEFT : RIGHT;
    coordinate = sign * DEFAULT_SPEED;
}
