#include "CourseContent.h"

QVector<Lesson> CourseContent::lessons()
{
    return {
        {
            "1. Motion Foundations",
            "Understand position, velocity, acceleration, units, and graphs.",
            "Practice reading x-vs-t and v-vs-t graphs. Identify slope, area, and units. Explain the difference between speed and velocity.",
            "Motion is the language physics uses to describe change. Position tells where something is. Velocity tells how fast position changes. Acceleration tells how fast velocity changes. A common mistake is treating speed, velocity, and acceleration as the same thing. They are connected, but each answers a different question.",
            "Projectile Motion"
        },
        {
            "2. Projectile Motion",
            "Break angled motion into horizontal and vertical components.",
            "Change launch speed and angle in the visualizer. Record how range, height, and flight time respond. Explain why horizontal velocity stays constant when air resistance is ignored.",
            "Projectile motion looks complicated because the object moves horizontally and vertically at the same time. The trick is to split the velocity into components. Gravity only changes the vertical component, so the horizontal component stays steady in the ideal model.",
            "Projectile Motion"
        },
        {
            "3. Forces and Newton's Laws",
            "Connect force, mass, acceleration, friction, and free-body diagrams.",
            "Draw a free-body diagram before calculating. List every force. Decide the direction of positive motion. Use F = ma only after organizing the forces.",
            "Newton's laws are not just formulas. They are a method for thinking. If acceleration is present, net force is not zero. If net force is zero, motion can still continue, but velocity stays constant.",
            "Spring / Hooke's Law"
        },
        {
            "4. Energy and Work",
            "Use work, kinetic energy, potential energy, and conservation of energy.",
            "Practice converting between stored energy and motion energy. Identify when energy is conserved and when energy is dissipated as heat or sound.",
            "Energy is useful because it can solve many problems without tracking every force over every instant. Work transfers energy into or out of a system. Conservation of energy is powerful when non-conservative losses are small.",
            "Spring / Hooke's Law"
        },
        {
            "5. Waves and Sound",
            "Understand amplitude, wavelength, frequency, period, and wave speed.",
            "Move amplitude, wavelength, and frequency sliders. Explain what changes visually and what changes mathematically.",
            "A wave transfers energy without permanently moving the medium forward. Amplitude controls height, wavelength controls spacing, and frequency controls cycles per second. Wave speed connects frequency and wavelength.",
            "Wave Simulator"
        },
        {
            "6. Electricity and Circuits",
            "Use voltage, current, resistance, and power in simple circuits.",
            "Adjust voltage and resistance. Predict current before reading the output. Explain why current decreases when resistance increases.",
            "Voltage is like electrical push, current is the flow of charge, and resistance opposes that flow. Ohm's law connects them in many simple circuit problems.",
            "Ohm's Law Circuit"
        },
        {
            "7. Circular Motion",
            "Understand acceleration toward the center of circular motion.",
            "Change radius and speed. Notice that doubling speed has a stronger effect than doubling radius because speed is squared.",
            "Circular motion can have constant speed while still accelerating because velocity direction changes. The acceleration points inward, toward the center of the circle.",
            "Circular Motion"
        }
    };
}

QVector<WorkedExample> CourseContent::examples()
{
    return {
        {
            "Projectile range example",
            "A ball is launched at 25 m/s at a 45 degree angle. Ignore air resistance.",
            "1. Split velocity into x and y components.\n2. Use vertical motion to find time of flight.\n3. Multiply horizontal velocity by time to find range.\n4. Use vy^2 / 2g to find maximum height.",
            "The ideal model gives about 63.7 m of range and about 15.9 m of maximum height."
        },
        {
            "Hooke's law spring example",
            "A spring has k = 25 N/m and is stretched 0.20 m.",
            "1. Use F = -kx for restoring force.\n2. Use U = 1/2 kx^2 for stored elastic energy.\n3. Keep the sign of force separate from the positive stored energy.",
            "The restoring force is -5.0 N and the stored energy is 0.50 J."
        },
        {
            "Ohm's law circuit example",
            "A 9 V battery is connected across a 3 ohm resistor.",
            "1. Use I = V/R.\n2. Use P = VI.\n3. Label current in amps and power in watts.",
            "The current is 3 A and the power is 27 W."
        },
        {
            "Circular motion example",
            "An object moves at 6 m/s in a circle of radius 3 m.",
            "1. Use a = v^2/r.\n2. Use T = 2πr/v.\n3. Remember the acceleration direction is inward, not forward.",
            "The centripetal acceleration is 12 m/s² and the period is about 3.14 seconds."
        }
    };
}

QVector<QuizQuestion> CourseContent::quizQuestions()
{
    return {
        {"What does the slope of a position-time graph represent?", {"Acceleration", "Velocity", "Force", "Energy"}, 1, "Slope is rise over run. On a position-time graph, rise is position and run is time, so slope is velocity."},
        {"In ideal projectile motion, which component of velocity stays constant?", {"Vertical", "Horizontal", "Both", "Neither"}, 1, "Gravity changes the vertical component, but there is no horizontal acceleration in the simplified model."},
        {"What happens to spring force when displacement doubles?", {"It halves", "It stays the same", "It doubles", "It quadruples"}, 2, "Hooke's law is linear: F = -kx, so doubling x doubles the force magnitude."},
        {"Which equation connects wave speed, frequency, and wavelength?", {"v = fλ", "F = ma", "V = IR", "K = 1/2mv²"}, 0, "Wave speed equals frequency multiplied by wavelength."},
        {"If resistance increases while voltage stays constant, current does what?", {"Increases", "Decreases", "Stays the same", "Becomes voltage"}, 1, "I = V/R, so a larger denominator makes current smaller."},
        {"Why is circular motion accelerating even at constant speed?", {"Mass changes", "Direction of velocity changes", "Energy disappears", "Gravity stops"}, 1, "Acceleration is any change in velocity, and velocity includes direction."}
    };
}

QVector<FormulaEntry> CourseContent::formulas()
{
    return {
        {"Kinematics", "v = Δx / Δt", "Average velocity is displacement divided by time.", "Do not confuse distance with displacement."},
        {"Kinematics", "a = Δv / Δt", "Acceleration is how quickly velocity changes.", "Acceleration can exist even when speed is decreasing."},
        {"Projectile Motion", "x = v_x t", "Horizontal position in ideal projectile motion.", "Do not apply gravity to horizontal velocity unless air resistance is included."},
        {"Projectile Motion", "y = v_y t - 1/2gt²", "Vertical position under constant gravity.", "Use seconds and meters consistently."},
        {"Forces", "F_net = ma", "Net force causes acceleration.", "Do not use one force if multiple forces act; use net force."},
        {"Energy", "K = 1/2mv²", "Kinetic energy depends on speed squared.", "Doubling speed quadruples kinetic energy."},
        {"Springs", "F = -kx", "Spring force points opposite displacement.", "The negative sign is directional, not a negative amount of energy."},
        {"Waves", "v = fλ", "Wave speed equals frequency times wavelength.", "Frequency and period are not the same; T = 1/f."},
        {"Electricity", "V = IR", "Voltage equals current times resistance.", "Keep amps, volts, and ohms straight."},
        {"Circular Motion", "a_c = v²/r", "Centripetal acceleration points inward.", "Constant speed does not mean zero acceleration."}
    };
}
