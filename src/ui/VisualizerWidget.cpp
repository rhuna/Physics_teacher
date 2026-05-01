#include "VisualizerWidget.h"

#include <QPainter>
#include <QPaintEvent>
#include <QtMath>

VisualizerWidget::VisualizerWidget(QWidget* parent)
    : QWidget(parent)
{
    // A larger minimum size makes the simulations readable on first launch.
    setMinimumSize(720, 420);
}

void VisualizerWidget::setMode(Mode mode)
{
    m_mode = mode;
    update();
}

void VisualizerWidget::setProjectileInput(const ProjectileInput& input)
{
    m_projectile = input;
    update();
}

void VisualizerWidget::setSpringInput(const SpringInput& input)
{
    m_spring = input;
    update();
}

void VisualizerWidget::setWaveInput(const WaveInput& input)
{
    m_wave = input;
    m_time += 0.04; // A tiny time advance gives the wave a living feel when sliders move.
    update();
}

void VisualizerWidget::setOhmsLawInput(const OhmsLawInput& input)
{
    m_ohms = input;
    update();
}

void VisualizerWidget::setCircularMotionInput(const CircularMotionInput& input)
{
    m_circular = input;
    m_time += 0.04;
    update();
}

void VisualizerWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    drawBackground(painter);

    switch (m_mode)
    {
    case Mode::Projectile: drawProjectile(painter); break;
    case Mode::Spring: drawSpring(painter); break;
    case Mode::Wave: drawWave(painter); break;
    case Mode::OhmsLaw: drawOhmsLaw(painter); break;
    case Mode::CircularMotion: drawCircularMotion(painter); break;
    }
}

QRect VisualizerWidget::drawingRect() const
{
    // Keep a margin around the canvas so text and axes do not touch the edges.
    return rect().adjusted(28, 28, -28, -28);
}

void VisualizerWidget::drawBackground(QPainter& painter)
{
    painter.fillRect(rect(), QColor(248, 250, 252));

    const QRect r = drawingRect();
    painter.setPen(QPen(QColor(220, 226, 235), 1));

    // Draw a simple grid to help users see scale and movement.
    for (int x = r.left(); x <= r.right(); x += 40)
    {
        painter.drawLine(x, r.top(), x, r.bottom());
    }
    for (int y = r.top(); y <= r.bottom(); y += 40)
    {
        painter.drawLine(r.left(), y, r.right(), y);
    }

    painter.setPen(QPen(QColor(120, 130, 145), 2));
    painter.drawRect(r);
}

void VisualizerWidget::drawProjectile(QPainter& painter)
{
    const QRect r = drawingRect();
    const ProjectileResult result = PhysicsModels::simulateProjectile(m_projectile);

    const double safeRange = qMax(1.0, result.range);
    const double safeHeight = qMax(1.0, result.maxHeight);

    QPainterPath path;
    bool first = true;

    for (const Point2D& p : result.path)
    {
        const double px = r.left() + (p.x / safeRange) * r.width();
        const double py = r.bottom() - (p.y / (safeHeight * 1.25)) * r.height();

        if (first)
        {
            path.moveTo(px, py);
            first = false;
        }
        else
        {
            path.lineTo(px, py);
        }
    }

    painter.setPen(QPen(QColor(30, 90, 180), 4));
    painter.drawPath(path);

    painter.setBrush(QColor(30, 90, 180));
    painter.drawEllipse(QPointF(r.left(), r.bottom()), 6, 6);
    painter.drawEllipse(QPointF(r.right(), r.bottom()), 6, 6);

    painter.setPen(QColor(20, 35, 55));
    painter.drawText(r.adjusted(12, 12, -12, -12), Qt::AlignTop | Qt::AlignLeft,
                     "Projectile Motion\nRange: " + PhysicsModels::formatNumber(result.range) + " m\nMax height: " + PhysicsModels::formatNumber(result.maxHeight) + " m\nTime: " + PhysicsModels::formatNumber(result.timeOfFlight) + " s");
}

void VisualizerWidget::drawSpring(QPainter& painter)
{
    const QRect r = drawingRect();
    const SpringResult result = PhysicsModels::evaluateSpring(m_spring);

    const int centerY = r.center().y();
    const int wallX = r.left() + 40;
    const int blockX = r.center().x() + static_cast<int>(m_spring.displacement * 240.0);

    painter.setPen(QPen(QColor(60, 70, 85), 5));
    painter.drawLine(wallX, centerY - 80, wallX, centerY + 80);

    QPainterPath springPath;
    springPath.moveTo(wallX, centerY);

    const int coils = 12;
    const double total = blockX - wallX - 70;
    for (int i = 1; i <= coils; ++i)
    {
        const double x = wallX + (total * i / coils);
        const double y = centerY + ((i % 2 == 0) ? -28 : 28);
        springPath.lineTo(x, y);
    }
    springPath.lineTo(blockX - 50, centerY);

    painter.setPen(QPen(QColor(45, 110, 95), 3));
    painter.drawPath(springPath);

    painter.setBrush(QColor(110, 170, 145));
    painter.setPen(QPen(QColor(45, 90, 80), 2));
    painter.drawRoundedRect(QRect(blockX - 50, centerY - 42, 100, 84), 10, 10);

    painter.setPen(QColor(20, 35, 55));
    painter.drawText(r.adjusted(12, 12, -12, -12), Qt::AlignTop | Qt::AlignLeft,
                     "Hooke's Law\nForce: " + PhysicsModels::formatNumber(result.force) + " N\nStored energy: " + PhysicsModels::formatNumber(result.potentialEnergy) + " J");
}

void VisualizerWidget::drawWave(QPainter& painter)
{
    const QRect r = drawingRect();
    const QVector<Point2D> points = PhysicsModels::sampleWave(m_wave, m_time);

    QPainterPath path;
    bool first = true;

    for (const Point2D& p : points)
    {
        const double px = r.left() + (p.x / 16.0) * r.width();
        const double py = r.center().y() - (p.y / qMax(0.1, m_wave.amplitude * 1.4)) * (r.height() / 2.0);

        if (first)
        {
            path.moveTo(px, py);
            first = false;
        }
        else
        {
            path.lineTo(px, py);
        }
    }

    painter.setPen(QPen(QColor(140, 70, 170), 4));
    painter.drawPath(path);

    painter.setPen(QPen(QColor(80, 90, 110), 2, Qt::DashLine));
    painter.drawLine(r.left(), r.center().y(), r.right(), r.center().y());

    painter.setPen(QColor(20, 35, 55));
    painter.drawText(r.adjusted(12, 12, -12, -12), Qt::AlignTop | Qt::AlignLeft,
                     "Wave Simulator\nWave speed: " + PhysicsModels::formatNumber(m_wave.frequency * m_wave.wavelength) + " m/s\nPeriod: " + PhysicsModels::formatNumber(1.0 / qMax(0.001, m_wave.frequency)) + " s");
}

void VisualizerWidget::drawOhmsLaw(QPainter& painter)
{
    const QRect r = drawingRect();
    const OhmsLawResult result = PhysicsModels::evaluateOhmsLaw(m_ohms);

    const QRect circuit = r.adjusted(120, 100, -120, -100);
    painter.setPen(QPen(QColor(65, 75, 95), 5));
    painter.drawRoundedRect(circuit, 18, 18);

    painter.setBrush(QColor(245, 200, 90));
    painter.setPen(QPen(QColor(120, 85, 35), 3));
    painter.drawRect(circuit.left() - 26, circuit.center().y() - 55, 52, 110);
    painter.drawText(QRect(circuit.left() - 45, circuit.center().y() - 15, 90, 30), Qt::AlignCenter, "Battery");

    painter.setBrush(QColor(180, 210, 245));
    painter.setPen(QPen(QColor(60, 90, 130), 3));
    painter.drawRoundedRect(QRect(circuit.right() - 45, circuit.center().y() - 50, 90, 100), 12, 12);
    painter.drawText(QRect(circuit.right() - 55, circuit.center().y() - 15, 110, 30), Qt::AlignCenter, "Resistor");

    painter.setPen(QColor(20, 35, 55));
    painter.drawText(r.adjusted(12, 12, -12, -12), Qt::AlignTop | Qt::AlignLeft,
                     "Ohm's Law Circuit\nCurrent: " + PhysicsModels::formatNumber(result.current) + " A\nPower: " + PhysicsModels::formatNumber(result.power) + " W");
}

void VisualizerWidget::drawCircularMotion(QPainter& painter)
{
    const QRect r = drawingRect();
    const CircularMotionResult result = PhysicsModels::evaluateCircularMotion(m_circular);

    const QPointF center = r.center();
    const double visualRadius = qMin(r.width(), r.height()) * 0.30;
    const double angle = m_time * m_circular.speed;
    const QPointF object(center.x() + visualRadius * qCos(angle), center.y() + visualRadius * qSin(angle));

    painter.setPen(QPen(QColor(70, 100, 150), 4));
    painter.drawEllipse(center, visualRadius, visualRadius);

    painter.setPen(QPen(QColor(230, 95, 70), 3));
    painter.drawLine(object, center);

    painter.setBrush(QColor(230, 95, 70));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(object, 12, 12);

    painter.setPen(QColor(20, 35, 55));
    painter.drawText(r.adjusted(12, 12, -12, -12), Qt::AlignTop | Qt::AlignLeft,
                     "Circular Motion\nCentripetal acceleration: " + PhysicsModels::formatNumber(result.centripetalAcceleration) + " m/s²\nPeriod: " + PhysicsModels::formatNumber(result.period) + " s");
}
