#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QListWidget>
#include <QComboBox>
#include <QSlider>
#include <QTextEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QSettings>

#include "VisualizerWidget.h"
#include "../core/CourseContent.h"

// MainWindow
// ----------
// MainWindow owns the main tabs and connects the course content to the
// simulations. The design goal is that a student can read, change sliders,
// answer quizzes, and track progress without feeling like they are jumping
// between unrelated tools.

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onLessonSelected(int row);
    void onVisualizerModeChanged(int index);
    void updateVisualizerFromControls();
    void checkQuizAnswer();
    void loadQuizQuestion(int index);
    void markCurrentLessonComplete();

private:
    QWidget* buildLearningPathTab();
    QWidget* buildVisualizerTab();
    QWidget* buildExamplesTab();
    QWidget* buildQuizTab();
    QWidget* buildFormulaTab();
    QWidget* buildProgressTab();

    QLabel* createSectionTitle(const QString& text);
    QSlider* createSlider(int min, int max, int value, const QString& tooltip);
    void rebuildProgressList();

private:
    QVector<Lesson> m_lessons;
    QVector<WorkedExample> m_examples;
    QVector<QuizQuestion> m_questions;
    QVector<FormulaEntry> m_formulas;

    QListWidget* m_lessonList = nullptr;
    QTextEdit* m_lessonDetails = nullptr;
    QLabel* m_connectedSimulationLabel = nullptr;

    VisualizerWidget* m_visualizer = nullptr;
    QComboBox* m_modeCombo = nullptr;
    QLabel* m_sliderSummary = nullptr;
    QSlider* m_sliderA = nullptr;
    QSlider* m_sliderB = nullptr;
    QSlider* m_sliderC = nullptr;
    QLabel* m_sliderALabel = nullptr;
    QLabel* m_sliderBLabel = nullptr;
    QLabel* m_sliderCLabel = nullptr;

    QComboBox* m_quizCombo = nullptr;
    QLabel* m_quizPrompt = nullptr;
    QVector<QPushButton*> m_choiceButtons;
    QLabel* m_quizFeedback = nullptr;

    QListWidget* m_progressList = nullptr;
    QSettings m_settings;
    int m_currentLesson = 0;
};
