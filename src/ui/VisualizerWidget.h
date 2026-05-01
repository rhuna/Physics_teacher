#pragma once

#include <QWidget>
#include <QVector>
#include "../core/PhysicsModels.h"

// VisualizerWidget
// ----------------
// A custom QWidget that draws one physics visualization at a time. This is the
// most important visual part of the app. The rest of the interface collects user
// settings, then this widget turns those settings into a clear picture.

class VisualizerWidget : public QWidget
{
    Q_OBJECT

public:
    enum class Mode
    {
        Projectile,
        Spring,
        Wave,
        OhmsLaw,
        CircularMotion
    };

    explicit VisualizerWidget(QWidget* parent = nullptr);

    void setMode(Mode mode);
    void setProjectileInput(const ProjectileInput& input);
    void setSpringInput(const SpringInput& input);
    void setWaveInput(const WaveInput& input);
    void setOhmsLawInput(const OhmsLawInput& input);
    void setCircularMotionInput(const CircularMotionInput& input);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void drawBackground(QPainter& painter);
    void drawProjectile(QPainter& painter);
    void drawSpring(QPainter& painter);
    void drawWave(QPainter& painter);
    void drawOhmsLaw(QPainter& painter);
    void drawCircularMotion(QPainter& painter);
    QRect drawingRect() const;

private:
    Mode m_mode = Mode::Projectile;
    ProjectileInput m_projectile;
    SpringInput m_spring;
    WaveInput m_wave;
    OhmsLawInput m_ohms;
    CircularMotionInput m_circular;
    double m_time = 0.0;
};
