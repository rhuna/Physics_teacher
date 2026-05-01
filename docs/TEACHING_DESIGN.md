# Teaching Design Notes

This project is intentionally designed like an interactive bootcamp instead of a pile of calculators.

Each physics topic connects these pieces:

1. **Objective** - what the learner should understand.
2. **Checklist** - what the learner should practice.
3. **Visualization** - what the learner can change and observe.
4. **Worked example** - how to solve a real problem step by step.
5. **Quiz question** - how to check whether the idea stuck.
6. **Progress marker** - how the learner knows they completed the unit.

## How to add a new lesson

1. Add a `Lesson` entry in `CourseContent.cpp`.
2. Add formulas if the topic uses new equations.
3. Add at least one worked example.
4. Add at least two quiz questions.
5. Add a new visualizer mode only if the topic benefits from drawing or simulation.

## How to add a new simulator

1. Add input/result structs in `PhysicsModels.h`.
2. Implement the formula in `PhysicsModels.cpp`.
3. Add a new `VisualizerWidget::Mode` value.
4. Add a draw function to `VisualizerWidget.cpp`.
5. Add slider labels and value mapping in `MainWindow::onVisualizerModeChanged`.
6. Add summary text in `MainWindow::updateVisualizerFromControls`.
