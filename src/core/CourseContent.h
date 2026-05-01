#pragma once

#include <QString>
#include <QVector>

// Small data structs keep the course content easy to expand in future versions.
// Later versions can load these from JSON, SQLite, or editable lesson packs.

struct Lesson
{
    QString title;
    QString objective;
    QString checklist;
    QString explanation;
    QString connectedSimulation;
};

struct WorkedExample
{
    QString title;
    QString scenario;
    QString steps;
    QString answer;
};

struct QuizQuestion
{
    QString prompt;
    QStringList choices;
    int correctIndex = 0;
    QString explanation;
};

struct FormulaEntry
{
    QString topic;
    QString formula;
    QString meaning;
    QString commonMistake;
};

class CourseContent
{
public:
    static QVector<Lesson> lessons();
    static QVector<WorkedExample> examples();
    static QVector<QuizQuestion> quizQuestions();
    static QVector<FormulaEntry> formulas();
};
