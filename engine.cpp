#include "engine.h"
#include <iostream>


Engine::Engine(QObject *parent)
    : QObject(parent)
{
    m_scene = new Scene(parent);
    m_ball = new Ball(m_scene, parent);
    m_player = new PlayerPaddle(m_scene, parent);
    m_enemy = new PlayerPaddle(m_scene, parent);

    m_timer = new Timer([this]() {
        this->gameTick();
    }, this);
}

void Engine::togglePause()
{
    // Mezi hrami (výhra/prohra)
    if (m_scene->status() == "Won" || m_scene->status() == "Lost") {
        return;
    }

    if (m_timer->isActive()) {
        m_timer->stop();
        m_scene->setStatus(Scene::Status::Paused);
    } else {
        m_timer->start();
        m_scene->setStatus(Scene::Status::Playing);
    }
}

void Engine::resetGame()
{
    m_ball->reset();
    m_player->reset();
    m_enemy->reset();
    m_scene->reset();
}

void Engine::gameTick()
{
    moveBall();
    predictEnemyMove(m_enemy_move_speed);
    onCollisionWithHorizontalBorder();
    onCollisionWithVerticalBorder();

    if(hasCollisionWithPlayer()) {
        onCollisionWithPaddle(*m_player);
        decrementPaddleSize();
        incrementBallAndEnemySpeed();
        incrementScorePoint();
    }

    if(hasCollisionWithEnemy()) {
        onCollisionWithPaddle(*m_enemy);
    }
}

void Engine::moveBall()
{
    m_ball->step(m_ball_speed);
}

void Engine::bounceBallFromPaddle(PlayerPaddle& paddle)
{
    float x = m_ball->x();
    float paddleCenter = paddle.x() + paddle.width() / 2;

    if(x < paddleCenter) m_ball->bounceXLeft();
    else if(x > paddleCenter) m_ball->bounceXRight();
    else m_ball->bounceXCenter();
}

void Engine::predictEnemyMove(float speed = ENEMY_MIN_SPEED)
{
    if(m_ball->dy() > 0) return;

    float x = m_enemy->x();
    float paddleCenter = m_enemy->x() + (m_enemy->width() / 2);

    if(m_ball->x() < paddleCenter) {
        m_enemy->moveX(x - speed);
    } else if(m_ball->x() > paddleCenter) {
        m_enemy->moveX(x + speed);
    }
}

void Engine::incrementScorePoint()
{
    m_scene->incrementScore();
}

void Engine::incrementBallAndEnemySpeed()
{
    m_ball_speed += SPEED_INCREASE;
    m_enemy_move_speed += SPEED_INCREASE;
}

void Engine::decrementPaddleSize()
{
    int width = m_player->width();
    if(width < PADDLE_MIN_WIDTH) return;

    m_player->setWidth(width - PADDLE_DECREASE);
    m_enemy->setWidth(width - PADDLE_DECREASE);
}


bool Engine::hasCollisionWithEnemy()
{
    float paddleEndX = m_enemy->x() + m_enemy->width();

    float paddleEndY = m_scene->verticalPadding() + m_enemy->height();

    bool horizontal = m_ball->x() >= m_enemy->x() && m_ball->x() <= paddleEndX;
    bool vertical = (m_ball->dy() < 0) && (m_ball->y() <= paddleEndY);

    return horizontal && vertical;
}

bool Engine::hasCollisionWithPlayer()
{
    float paddleEndX = m_player->x() + m_player->width();

    float paddleStartY = m_scene->size() - (m_scene->verticalPadding() + m_player->height());

    float ballEndY = m_ball->y() + m_ball->size();

    bool horizontal = m_ball->x() >= m_player->x() && m_ball->x() <= paddleEndX;
    bool vertical = (m_ball->dy() > 0) && (ballEndY >= paddleStartY);

    return horizontal && vertical;
}

void Engine::onCollisionWithVerticalBorder()
{
    float ballY = m_ball->y() - m_scene->verticalPadding();
    float enemyWall = m_scene->size() - m_scene->verticalPadding();

    if(ballY <= 0){
        m_scene->setStatus(Scene::Status::Won);
        m_ball->stop();
    }

    if(m_ball->y() >= enemyWall){
        m_scene->setStatus(Scene::Status::Lost);
        m_ball->stop();
    }
}

void Engine::onCollisionWithHorizontalBorder()
{
    if(m_ball->x() <= 0 || m_ball->x() >= m_scene->size() - m_ball->size()){
        m_ball->bounceX();
    }
}

void Engine::onCollisionWithPaddle(PlayerPaddle &paddle)
{
    m_ball->bounceY();
    bounceBallFromPaddle(paddle);
}


