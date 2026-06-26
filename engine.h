#ifndef ENGINE_H
#define ENGINE_H

#include <QObject>
#include "timer.h"
#include "scene.h"
#include "ball.h"
#include "playerpaddle.h"

#define BALL_MIN_SPEED 2.0f
#define ENEMY_MIN_SPEED 3.0f
#define SPEED_INCREASE 0.01f
#define PADDLE_MIN_WIDTH 50
#define PADDLE_DECREASE 10

class Engine: public QObject
{
    Q_OBJECT
    Q_PROPERTY(Scene* scene READ scene CONSTANT)
    Q_PROPERTY(Ball* ball READ ball CONSTANT)
    Q_PROPERTY(PlayerPaddle* player READ player CONSTANT)
    Q_PROPERTY(PlayerPaddle* enemy READ enemy CONSTANT)
public:
    explicit Engine(QObject *parent = nullptr);
    virtual ~Engine() = default;
    Q_INVOKABLE void resetGame();
    Q_INVOKABLE void togglePause();
    bool isPaused() const;

protected:
    void gameTick();
    Scene* scene() const { return m_scene; }
    Ball* ball() const { return m_ball; }
    PlayerPaddle* player() const { return m_player; }
    PlayerPaddle* enemy() const { return m_enemy; }

private:
    Timer* m_timer = nullptr;
    Scene* m_scene = nullptr;
    Ball* m_ball = nullptr;
    PlayerPaddle* m_player = nullptr;
    PlayerPaddle* m_enemy = nullptr;

    float m_enemy_move_speed = ENEMY_MIN_SPEED;
    float m_ball_speed = BALL_MIN_SPEED;

    bool hasCollisionWithPlayer();
    bool hasCollisionWithEnemy();

    void moveBall();
    void predictEnemyMove(const float speed);
    void bounceBallFromPaddle(PlayerPaddle& paddle);
    void incrementScorePoint();
    void incrementBallAndEnemySpeed();
    void decrementPaddleSize();

    void onCollisionWithVerticalBorder();
    void onCollisionWithHorizontalBorder();
    void onCollisionWithPaddle(PlayerPaddle& paddle);
};

#endif // ENGINE_H
