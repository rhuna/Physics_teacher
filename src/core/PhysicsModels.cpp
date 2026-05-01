#include "PhysicsModels.h"

#include <QtMath>

ProjectileResult PhysicsModels::simulateProjectile(const ProjectileInput& input)
{
    ProjectileResult result;

    // Convert degrees to radians because the C++ trig functions expect radians.
    const double angleRadians = qDegreesToRadians(input.angleDegrees);

    // Split the launch velocity into horizontal and vertical components.
    const double vx = input.initialSpeed * qCos(angleRadians);
    const double vy = input.initialSpeed * qSin(angleRadians);

    // For a launch and landing at the same height, total flight time is 2vy/g.
    result.timeOfFlight = (2.0 * vy) / input.gravity;

    // Maximum height comes from v_y^2 = v_0y^2 - 2gΔy, solved for Δy.
    result.maxHeight = (vy * vy) / (2.0 * input.gravity);

    // Horizontal range equals horizontal speed multiplied by total time aloft.
    result.range = vx * result.timeOfFlight;

    // Sample enough points to draw a smooth curve in the custom visualizer.
    const int sampleCount = 80;
    result.path.reserve(sampleCount + 1);

    for (int i = 0; i <= sampleCount; ++i)
    {
        const double t = result.timeOfFlight * static_cast<double>(i) / sampleCount;
        const double x = vx * t;
        const double y = (vy * t) - (0.5 * input.gravity * t * t);
        result.path.push_back({x, qMax(0.0, y)});
    }

    return result;
}

SpringResult PhysicsModels::evaluateSpring(const SpringInput& input)
{
    SpringResult result;

    // Hooke's law: the restoring force grows linearly with displacement.
    // The negative sign means the spring pushes/pulls opposite the stretch.
    result.force = -input.springConstant * input.displacement;

    // Elastic potential energy is stored when the spring is compressed/stretched.
    result.potentialEnergy = 0.5 * input.springConstant * input.displacement * input.displacement;

    return result;
}

QVector<Point2D> PhysicsModels::sampleWave(const WaveInput& input, double timeSeconds)
{
    QVector<Point2D> points;
    points.reserve(160);

    // A traveling sine wave can be written as y = A sin(kx - ωt).
    // k is the wave number. ω is angular frequency.
    const double waveNumber = (2.0 * M_PI) / input.wavelength;
    const double angularFrequency = 2.0 * M_PI * input.frequency;

    for (int i = 0; i < 160; ++i)
    {
        const double x = static_cast<double>(i) / 10.0;
        const double y = input.amplitude * qSin((waveNumber * x) - (angularFrequency * timeSeconds));
        points.push_back({x, y});
    }

    return points;
}

OhmsLawResult PhysicsModels::evaluateOhmsLaw(const OhmsLawInput& input)
{
    OhmsLawResult result;

    // Protect against division by zero. A real circuit with zero resistance is a
    // short circuit, but this learning app clamps the value for safe display.
    const double safeResistance = qMax(0.001, input.resistance);

    // Ohm's law: current equals voltage divided by resistance.
    result.current = input.voltage / safeResistance;

    // Electrical power for a DC circuit is voltage times current.
    result.power = input.voltage * result.current;

    return result;
}

CircularMotionResult PhysicsModels::evaluateCircularMotion(const CircularMotionInput& input)
{
    CircularMotionResult result;

    const double safeRadius = qMax(0.001, input.radius);
    const double safeSpeed = qMax(0.001, input.speed);

    // Centripetal acceleration points toward the center of the circular path.
    result.centripetalAcceleration = (safeSpeed * safeSpeed) / safeRadius;

    // Period is circumference divided by speed.
    result.period = (2.0 * M_PI * safeRadius) / safeSpeed;

    return result;
}

QString PhysicsModels::formatNumber(double value, int decimals)
{
    return QString::number(value, 'f', decimals);
}
