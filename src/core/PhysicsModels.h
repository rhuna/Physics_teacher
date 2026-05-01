#pragma once

#include <QString>
#include <QVector>

// PhysicsModels.h
// ---------------
// This file holds the small, pure-C++ physics calculations used by the GUI.
// Keeping formulas away from widgets makes the app easier to test, reuse, and
// upgrade. The widgets ask this layer for points, values, and explanations.

struct Point2D
{
    double x = 0.0; // Horizontal coordinate in simulation units.
    double y = 0.0; // Vertical coordinate in simulation units.
};

struct ProjectileInput
{
    double initialSpeed = 25.0; // meters per second
    double angleDegrees = 45.0; // launch angle above horizontal
    double gravity = 9.81;      // meters per second squared
};

struct ProjectileResult
{
    QVector<Point2D> path;      // Sampled flight points.
    double timeOfFlight = 0.0;  // seconds
    double maxHeight = 0.0;     // meters
    double range = 0.0;         // meters
};

struct SpringInput
{
    double springConstant = 25.0; // newtons per meter
    double displacement = 0.2;    // meters
};

struct SpringResult
{
    double force = 0.0;           // newtons
    double potentialEnergy = 0.0; // joules
};

struct WaveInput
{
    double amplitude = 1.0;       // arbitrary display units
    double wavelength = 4.0;      // meters
    double frequency = 1.0;       // hertz
};

struct OhmsLawInput
{
    double voltage = 9.0;         // volts
    double resistance = 3.0;      // ohms
};

struct OhmsLawResult
{
    double current = 0.0;         // amps
    double power = 0.0;           // watts
};

struct CircularMotionInput
{
    double radius = 3.0;          // meters
    double speed = 6.0;           // meters per second
};

struct CircularMotionResult
{
    double centripetalAcceleration = 0.0; // meters per second squared
    double period = 0.0;                  // seconds per revolution
};

class PhysicsModels
{
public:
    static ProjectileResult simulateProjectile(const ProjectileInput& input);
    static SpringResult evaluateSpring(const SpringInput& input);
    static QVector<Point2D> sampleWave(const WaveInput& input, double timeSeconds);
    static OhmsLawResult evaluateOhmsLaw(const OhmsLawInput& input);
    static CircularMotionResult evaluateCircularMotion(const CircularMotionInput& input);
    static QString formatNumber(double value, int decimals = 2);
};
