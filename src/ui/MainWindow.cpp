#include "MainWindow.h"

#include <QApplication>
#include <QBoxLayout>
#include <QButtonGroup>
#include <QHeaderView>
#include <QScrollArea>
#include <QSplitter>
#include <QTabWidget>
#include <QTimer>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      m_lessons(CourseContent::lessons()),
      m_examples(CourseContent::examples()),
      m_questions(CourseContent::quizQuestions()),
      m_formulas(CourseContent::formulas()),
      m_settings("PhysicsTeacherCpp", "PhysicsTeacherCpp")
{
    setWindowTitle("Physics Teacher C++ - Interactive Physics Course");
    resize(1280, 820);

    auto* tabs = new QTabWidget(this);
    tabs->addTab(buildLearningPathTab(), "Learning Path");
    tabs->addTab(buildVisualizerTab(), "Interactive Visualizer");
    tabs->addTab(buildExamplesTab(), "Worked Examples");
    tabs->addTab(buildQuizTab(), "Quiz Trainer");
    tabs->addTab(buildFormulaTab(), "Formula Sheet");
    tabs->addTab(buildProgressTab(), "Progress");
    setCentralWidget(tabs);

    onLessonSelected(0);
    loadQuizQuestion(0);
    updateVisualizerFromControls();
}

QLabel* MainWindow::createSectionTitle(const QString& text)
{
    auto* label = new QLabel(text);
    label->setStyleSheet("font-size: 20px; font-weight: 700; color: #172033; margin: 8px 0;");
    return label;
}

QSlider* MainWindow::createSlider(int min, int max, int value, const QString& tooltip)
{
    auto* slider = new QSlider(Qt::Horizontal);
    slider->setRange(min, max);
    slider->setValue(value);
    slider->setToolTip(tooltip);
    slider->setMinimumWidth(280);
    connect(slider, &QSlider::valueChanged, this, &MainWindow::updateVisualizerFromControls);
    return slider;
}

QWidget* MainWindow::buildLearningPathTab()
{
    auto* page = new QWidget;
    auto* layout = new QHBoxLayout(page);

    m_lessonList = new QListWidget;
    m_lessonList->setMinimumWidth(320);
    for (const Lesson& lesson : m_lessons)
    {
        m_lessonList->addItem(lesson.title);
    }
    connect(m_lessonList, &QListWidget::currentRowChanged, this, &MainWindow::onLessonSelected);

    auto* right = new QWidget;
    auto* rightLayout = new QVBoxLayout(right);
    rightLayout->addWidget(createSectionTitle("Course Lesson"));

    m_connectedSimulationLabel = new QLabel;
    m_connectedSimulationLabel->setStyleSheet("padding: 8px; background: #eaf2ff; border-radius: 8px; color: #18345f;");
    rightLayout->addWidget(m_connectedSimulationLabel);

    m_lessonDetails = new QTextEdit;
    m_lessonDetails->setReadOnly(true);
    m_lessonDetails->setStyleSheet("font-size: 15px; line-height: 1.4; background: white; border: 1px solid #d9e0ea; border-radius: 10px; padding: 10px;");
    rightLayout->addWidget(m_lessonDetails, 1);

    auto* completeButton = new QPushButton("Mark This Lesson Complete");
    completeButton->setMinimumHeight(40);
    connect(completeButton, &QPushButton::clicked, this, &MainWindow::markCurrentLessonComplete);
    rightLayout->addWidget(completeButton);

    layout->addWidget(m_lessonList);
    layout->addWidget(right, 1);

    m_lessonList->setCurrentRow(0);
    return page;
}

QWidget* MainWindow::buildVisualizerTab()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);

    auto* topRow = new QHBoxLayout;
    topRow->addWidget(createSectionTitle("Interactive Physics Visualizer"));
    topRow->addStretch();

    m_modeCombo = new QComboBox;
    m_modeCombo->addItems({"Projectile Motion", "Spring / Hooke's Law", "Wave Simulator", "Ohm's Law Circuit", "Circular Motion"});
    connect(m_modeCombo, &QComboBox::currentIndexChanged, this, &MainWindow::onVisualizerModeChanged);
    topRow->addWidget(m_modeCombo);
    layout->addLayout(topRow);

    m_visualizer = new VisualizerWidget;
    layout->addWidget(m_visualizer, 1);

    auto* controls = new QWidget;
    controls->setStyleSheet("background: #ffffff; border: 1px solid #d9e0ea; border-radius: 12px;");
    auto* grid = new QGridLayout(controls);
    grid->setContentsMargins(16, 16, 16, 16);
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(10);

    m_sliderALabel = new QLabel;
    m_sliderBLabel = new QLabel;
    m_sliderCLabel = new QLabel;
    m_sliderA = createSlider(1, 100, 25, "Main simulation value A");
    m_sliderB = createSlider(1, 90, 45, "Main simulation value B");
    m_sliderC = createSlider(1, 100, 10, "Main simulation value C");

    grid->addWidget(m_sliderALabel, 0, 0);
    grid->addWidget(m_sliderA, 0, 1);
    grid->addWidget(m_sliderBLabel, 1, 0);
    grid->addWidget(m_sliderB, 1, 1);
    grid->addWidget(m_sliderCLabel, 2, 0);
    grid->addWidget(m_sliderC, 2, 1);

    m_sliderSummary = new QLabel;
    m_sliderSummary->setWordWrap(true);
    m_sliderSummary->setStyleSheet("padding: 8px; color: #233047;");
    grid->addWidget(m_sliderSummary, 0, 2, 3, 1);

    layout->addWidget(controls);
    onVisualizerModeChanged(0);
    return page;
}

QWidget* MainWindow::buildExamplesTab()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->addWidget(createSectionTitle("Worked Examples"));

    auto* table = new QTableWidget(m_examples.size(), 4);
    table->setHorizontalHeaderLabels({"Example", "Scenario", "Steps", "Answer"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setWordWrap(true);

    for (int row = 0; row < m_examples.size(); ++row)
    {
        const WorkedExample& ex = m_examples[row];
        table->setItem(row, 0, new QTableWidgetItem(ex.title));
        table->setItem(row, 1, new QTableWidgetItem(ex.scenario));
        table->setItem(row, 2, new QTableWidgetItem(ex.steps));
        table->setItem(row, 3, new QTableWidgetItem(ex.answer));
        table->setRowHeight(row, 120);
    }

    layout->addWidget(table, 1);
    return page;
}

QWidget* MainWindow::buildQuizTab()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->addWidget(createSectionTitle("Quiz Trainer"));

    m_quizCombo = new QComboBox;
    for (int i = 0; i < m_questions.size(); ++i)
    {
        m_quizCombo->addItem(QString("Question %1").arg(i + 1));
    }
    connect(m_quizCombo, &QComboBox::currentIndexChanged, this, &MainWindow::loadQuizQuestion);
    layout->addWidget(m_quizCombo);

    m_quizPrompt = new QLabel;
    m_quizPrompt->setWordWrap(true);
    m_quizPrompt->setStyleSheet("font-size: 18px; font-weight: 600; padding: 12px; background: #f4f7fb; border-radius: 10px;");
    layout->addWidget(m_quizPrompt);

    for (int i = 0; i < 4; ++i)
    {
        auto* button = new QPushButton;
        button->setMinimumHeight(42);
        button->setCheckable(true);
        button->setStyleSheet("text-align: left; padding-left: 14px;");
        connect(button, &QPushButton::clicked, this, [this, i]() {
            for (int j = 0; j < m_choiceButtons.size(); ++j)
            {
                m_choiceButtons[j]->setChecked(j == i);
            }
        });
        m_choiceButtons.push_back(button);
        layout->addWidget(button);
    }

    auto* check = new QPushButton("Check Answer");
    check->setMinimumHeight(42);
    connect(check, &QPushButton::clicked, this, &MainWindow::checkQuizAnswer);
    layout->addWidget(check);

    m_quizFeedback = new QLabel;
    m_quizFeedback->setWordWrap(true);
    m_quizFeedback->setStyleSheet("font-size: 15px; padding: 12px; background: #fff8e7; border-radius: 10px;");
    layout->addWidget(m_quizFeedback);
    layout->addStretch();
    return page;
}

QWidget* MainWindow::buildFormulaTab()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->addWidget(createSectionTitle("Formula Sheet"));

    auto* table = new QTableWidget(m_formulas.size(), 4);
    table->setHorizontalHeaderLabels({"Topic", "Formula", "Meaning", "Common Mistake"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setWordWrap(true);

    for (int row = 0; row < m_formulas.size(); ++row)
    {
        const FormulaEntry& f = m_formulas[row];
        table->setItem(row, 0, new QTableWidgetItem(f.topic));
        table->setItem(row, 1, new QTableWidgetItem(f.formula));
        table->setItem(row, 2, new QTableWidgetItem(f.meaning));
        table->setItem(row, 3, new QTableWidgetItem(f.commonMistake));
        table->setRowHeight(row, 72);
    }

    layout->addWidget(table, 1);
    return page;
}

QWidget* MainWindow::buildProgressTab()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->addWidget(createSectionTitle("Progress Tracker"));

    auto* help = new QLabel("Progress is stored locally with Qt settings. Use this tab to see which physics lessons you have completed.");
    help->setWordWrap(true);
    help->setStyleSheet("padding: 10px; background: #f4f7fb; border-radius: 10px;");
    layout->addWidget(help);

    m_progressList = new QListWidget;
    layout->addWidget(m_progressList, 1);
    rebuildProgressList();
    return page;
}

void MainWindow::onLessonSelected(int row)
{
    if (row < 0 || row >= m_lessons.size())
    {
        return;
    }

    m_currentLesson = row;
    const Lesson& lesson = m_lessons[row];

    m_connectedSimulationLabel->setText("Connected simulation: " + lesson.connectedSimulation);
    m_lessonDetails->setText(
        "OBJECTIVE\n" + lesson.objective +
        "\n\nPRACTICE CHECKLIST\n" + lesson.checklist +
        "\n\nDETAILED EXPLANATION\n" + lesson.explanation +
        "\n\nHOW TO USE THIS IN THE APP\nOpen the Interactive Visualizer tab, choose the connected simulation, move the sliders, then come back and explain the result in your own words."
    );
}

void MainWindow::onVisualizerModeChanged(int index)
{
    m_visualizer->setMode(static_cast<VisualizerWidget::Mode>(index));

    if (index == 0)
    {
        m_sliderALabel->setText("Initial speed m/s");
        m_sliderBLabel->setText("Launch angle degrees");
        m_sliderCLabel->setText("Gravity x 10");
        m_sliderA->setRange(5, 80); m_sliderA->setValue(25);
        m_sliderB->setRange(5, 85); m_sliderB->setValue(45);
        m_sliderC->setRange(10, 200); m_sliderC->setValue(98);
    }
    else if (index == 1)
    {
        m_sliderALabel->setText("Spring constant N/m");
        m_sliderBLabel->setText("Displacement cm");
        m_sliderCLabel->setText("Visual scale");
        m_sliderA->setRange(1, 100); m_sliderA->setValue(25);
        m_sliderB->setRange(-80, 80); m_sliderB->setValue(20);
        m_sliderC->setRange(1, 100); m_sliderC->setValue(50);
    }
    else if (index == 2)
    {
        m_sliderALabel->setText("Amplitude x 10");
        m_sliderBLabel->setText("Wavelength x 10");
        m_sliderCLabel->setText("Frequency x 10");
        m_sliderA->setRange(1, 30); m_sliderA->setValue(10);
        m_sliderB->setRange(10, 100); m_sliderB->setValue(40);
        m_sliderC->setRange(1, 40); m_sliderC->setValue(10);
    }
    else if (index == 3)
    {
        m_sliderALabel->setText("Voltage V");
        m_sliderBLabel->setText("Resistance Ω");
        m_sliderCLabel->setText("Power scale");
        m_sliderA->setRange(1, 48); m_sliderA->setValue(9);
        m_sliderB->setRange(1, 50); m_sliderB->setValue(3);
        m_sliderC->setRange(1, 100); m_sliderC->setValue(50);
    }
    else
    {
        m_sliderALabel->setText("Radius m");
        m_sliderBLabel->setText("Speed m/s");
        m_sliderCLabel->setText("Visual scale");
        m_sliderA->setRange(1, 20); m_sliderA->setValue(3);
        m_sliderB->setRange(1, 30); m_sliderB->setValue(6);
        m_sliderC->setRange(1, 100); m_sliderC->setValue(50);
    }

    updateVisualizerFromControls();
}

void MainWindow::updateVisualizerFromControls()
{
    if (!m_visualizer || !m_modeCombo)
    {
        return;
    }

    const int mode = m_modeCombo->currentIndex();

    if (mode == 0)
    {
        ProjectileInput input;
        input.initialSpeed = m_sliderA->value();
        input.angleDegrees = m_sliderB->value();
        input.gravity = m_sliderC->value() / 10.0;
        m_visualizer->setProjectileInput(input);
        m_sliderSummary->setText("Changing speed increases range and height. Changing angle trades horizontal distance against vertical hang time. Changing gravity pulls the object down faster or slower.");
    }
    else if (mode == 1)
    {
        SpringInput input;
        input.springConstant = m_sliderA->value();
        input.displacement = m_sliderB->value() / 100.0;
        m_visualizer->setSpringInput(input);
        m_sliderSummary->setText("A stiffer spring or larger displacement creates a larger restoring force. Stored elastic energy grows with displacement squared.");
    }
    else if (mode == 2)
    {
        WaveInput input;
        input.amplitude = m_sliderA->value() / 10.0;
        input.wavelength = m_sliderB->value() / 10.0;
        input.frequency = m_sliderC->value() / 10.0;
        m_visualizer->setWaveInput(input);
        m_sliderSummary->setText("Amplitude changes wave height. Wavelength changes spacing. Frequency changes cycles per second and affects wave speed through v = fλ.");
    }
    else if (mode == 3)
    {
        OhmsLawInput input;
        input.voltage = m_sliderA->value();
        input.resistance = m_sliderB->value();
        m_visualizer->setOhmsLawInput(input);
        m_sliderSummary->setText("Current rises when voltage rises and falls when resistance rises. Power shows how quickly electrical energy is transferred.");
    }
    else
    {
        CircularMotionInput input;
        input.radius = m_sliderA->value();
        input.speed = m_sliderB->value();
        m_visualizer->setCircularMotionInput(input);
        m_sliderSummary->setText("Centripetal acceleration grows with speed squared and shrinks as radius grows. The acceleration points toward the center.");
    }
}

void MainWindow::loadQuizQuestion(int index)
{
    if (index < 0 || index >= m_questions.size())
    {
        return;
    }

    const QuizQuestion& q = m_questions[index];
    m_quizPrompt->setText(q.prompt);

    for (int i = 0; i < m_choiceButtons.size(); ++i)
    {
        m_choiceButtons[i]->setText(q.choices.value(i));
        m_choiceButtons[i]->setChecked(false);
    }

    m_quizFeedback->setText("Choose an answer, then click Check Answer.");
}

void MainWindow::checkQuizAnswer()
{
    const int questionIndex = m_quizCombo->currentIndex();
    if (questionIndex < 0 || questionIndex >= m_questions.size())
    {
        return;
    }

    int chosen = -1;
    for (int i = 0; i < m_choiceButtons.size(); ++i)
    {
        if (m_choiceButtons[i]->isChecked())
        {
            chosen = i;
            break;
        }
    }

    if (chosen < 0)
    {
        m_quizFeedback->setText("Pick one answer first. A big part of physics learning is committing to a prediction before checking.");
        return;
    }

    const QuizQuestion& q = m_questions[questionIndex];
    const bool correct = (chosen == q.correctIndex);
    m_quizFeedback->setText(QString(correct ? "Correct. " : "Not quite. ") + q.explanation);
}

void MainWindow::markCurrentLessonComplete()
{
    m_settings.setValue(QString("lesson_%1_complete").arg(m_currentLesson), true);
    rebuildProgressList();
}

void MainWindow::rebuildProgressList()
{
    if (!m_progressList)
    {
        return;
    }

    m_progressList->clear();
    for (int i = 0; i < m_lessons.size(); ++i)
    {
        const bool complete = m_settings.value(QString("lesson_%1_complete").arg(i), false).toBool();
        m_progressList->addItem(QString("%1  %2").arg(complete ? "✅" : "⬜", m_lessons[i].title));
    }
}
