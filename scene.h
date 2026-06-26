#ifndef SCENE_H
#define SCENE_H

#include <QObject>

class Scene: public QObject
{
    Q_OBJECT
    Q_PROPERTY(int size READ size WRITE setSize NOTIFY sizeChanged)
    Q_PROPERTY(int score READ score NOTIFY scoreChanged)
    Q_PROPERTY(int verticalPadding READ verticalPadding CONSTANT)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)

public:
    explicit Scene(QObject *parent = nullptr);
    int size() const { return m_size; }
    int verticalPadding() const { return m_verticalPadding; }
    int score() const { return m_score; }

    enum class Status { Playing, Won, Lost, Paused };
    QString status() const;

    void reset();
    void incrementScore() { m_score += 1; emit scoreChanged(); }

public slots:
    void setSize(int size);
    void setStatus(Status status);

signals:
    void sizeChanged();
    void scoreChanged();
    void statusChanged();

private:
    int m_size = 620;
    int m_score = 0;
    float m_verticalPadding = 12.0f;
    Status m_status = Status::Playing;
};

#endif // SCENE_H
