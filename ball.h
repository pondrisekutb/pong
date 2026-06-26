#ifndef BALL_H
#define BALL_H

#include <QObject>
#include <scene.h>

#define LEFT -1.0f
#define RIGHT 1.0f
#define CENTER 0.0f
#define STEP_MIN_SPEED 1.0f
#define DEFAULT_SPEED 2.0f

class Ball : public QObject
{
    Q_OBJECT
    Q_PROPERTY(float dx READ dx NOTIFY dxChanged)
    Q_PROPERTY(float dy READ dy NOTIFY dyChanged)
    Q_PROPERTY(float x READ x NOTIFY xChanged)
    Q_PROPERTY(float y READ y WRITE setY NOTIFY yChanged)
    Q_PROPERTY(int size READ size NOTIFY sizeChanged)

public:
    explicit Ball(Scene* scene, QObject *parent = nullptr);
    float dx() const { return m_dx; }
    float dy() const { return m_dy; }
    float x() const { return m_x; }
    float y() const { return m_y; }
    int size() const { return m_size; }

    void setY(float y) { m_y = y; emit yChanged(); }
    void bounceY() { m_dy *= -1.0f; emit dyChanged(); }
    void bounceX() { m_dx *= -1.0f; emit dxChanged(); }
    void bounceXLeft() { m_dx = LEFT; emit dxChanged(); }
    void bounceXCenter() { m_dx = CENTER; emit dxChanged(); }
    void bounceXRight() { m_dx = RIGHT; emit dxChanged(); }

    void step(float speed);
    void stop();
    void reset();

signals:
    void dxChanged();
    void dyChanged();
    void xChanged();
    void yChanged();
    void sizeChanged();

private:
    float m_dx = 1.0f;
    float m_dy = 1.0f;
    float m_x = 0.0f;
    float m_y = 0.0f;
    int m_size = 10;

    Scene *m_scene = nullptr;

    void centerBallInScene();
    void generateRandomCoord(float& coordinate);
};

#endif // BALL_H
