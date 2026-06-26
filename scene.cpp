#include "scene.h"

Scene::Scene(QObject *parent)
    : QObject(parent)
{
}

void Scene::reset()
{
    m_score = 0;
    m_status = Status::Playing;

    emit scoreChanged();
    emit statusChanged();
}

QString Scene::status() const
{
    switch (m_status) {
        case Status::Playing:   return "Playing";
        case Status::Won:       return "Won";
        case Status::Lost:      return "Lost";
        case Status::Paused:    return "Paused";
        default:                return "unknown";
    }
}

void Scene::setSize(int size)
{
    if (m_size == size || size <= 0)
        return;

    m_size = size;
    emit sizeChanged();
}

void Scene::setStatus(Status status)
{
    if(m_status == status)
        return;

    m_status = status;
    emit statusChanged();
}


