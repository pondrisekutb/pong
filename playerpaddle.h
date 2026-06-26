#ifndef PLAYERPADDLE_H
#define PLAYERPADDLE_H

#include <QObject>
#include "scene.h"

#define DEFAULT_WIDTH 240
#define DEFAULT_HEIGHT 12

class PlayerPaddle : public QObject
{
    Q_OBJECT
    Q_PROPERTY(float x READ x WRITE moveX NOTIFY xChanged)
    Q_PROPERTY(int width READ width WRITE setWidth NOTIFY widthChanged)
    Q_PROPERTY(int height READ height CONSTANT)
public:
    explicit PlayerPaddle(Scene* scene, QObject *parent = nullptr);
    float x() const { return m_x; }
    int width() const { return m_width; }
    int height() const { return m_height; }
    void reset();

public slots:
    Q_INVOKABLE void moveX(const float x);
    Q_INVOKABLE void setWidth(const int width);

signals:
    void xChanged();
    void widthChanged();

private:
    Scene* m_scene = nullptr;
    float m_x;
    int m_width;
    int m_height;

    int calculateXBoundary();
};

#endif //PLAYERPADDLE_H
