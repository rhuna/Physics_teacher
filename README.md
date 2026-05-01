# PhysicsTeacherCpp v1

A C++/Qt6 desktop physics teacher app with course-style lessons, visualizations, example labs, quizzes, formulas, and progress tracking.

## What this version includes

- **Learning Path tab** — a structured physics bootcamp from motion to energy, waves, electricity, and circuits.
- **Interactive Visualizer tab** — sliders drive live simulations for projectile motion, Hooke's law, waves, Ohm's law, and circular motion.
- **Worked Examples tab** — step-by-step solved problems with formulas and reasoning.
- **Quiz Trainer tab** — concept checks with immediate explanations.
- **Formula Sheet tab** — formulas grouped by topic with unit notes and common mistakes.
- **Progress tab** — simple checklist-style progress tracking stored with Qt settings.

## Build requirements

- Windows 10/11
- CMake 3.21+
- Qt 6 Widgets kit
- MinGW or MSVC compiler compatible with your Qt kit

## Build with MinGW Qt

Edit `build_release_run.bat` if your Qt path is different.

```bat
build_release_run.bat
```

Manual build example:

```bat
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=C:/Qt/6.11.0/mingw_64 -DCMAKE_BUILD_TYPE=Release
cmake --build build
build\PhysicsTeacherCpp.exe
```

## Build with Visual Studio Qt

```bat
cmake -S . -B build-vs -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH=C:/Qt/6.8.0/msvc2022_64
cmake --build build-vs --config Release
```

## App philosophy

This is built like an interactive course, not just a calculator. Each simulation is connected to:

1. the lesson objective,
2. the equation,
3. a worked example,
4. a quiz question,
5. a plain-English explanation of what changes when the user moves a slider.

Future versions can add persistence, graph export, student profiles, lesson authoring, unit tests, and a richer renderer.
