#include <QApplication>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QGridLayout>

#include "calculatorwindow.h"

CalculatorWindow::CalculatorWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("My Calculator");
    resize(400, 500);

    // Create the display
    display = new QLineEdit(this);

    display->setPlaceholderText("Enter an expression...");
    display->setReadOnly(true);

    // Create the main vertical layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->addWidget(display);

    // Calculator button creation
    QPushButton *button_0 = new QPushButton("0");
    QPushButton *button_1 = new QPushButton("1");
    QPushButton *button_2 = new QPushButton("2");
    QPushButton *button_3 = new QPushButton("3");
    QPushButton *button_4 = new QPushButton("4");
    QPushButton *button_5 = new QPushButton("5");
    QPushButton *button_6 = new QPushButton("6");
    QPushButton *button_7 = new QPushButton("7");
    QPushButton *button_8 = new QPushButton("8");
    QPushButton *button_9 = new QPushButton("9");

    QPushButton *button_add = new QPushButton("+");
    QPushButton *button_sub = new QPushButton("-");
    QPushButton *button_mul = new QPushButton("*");
    QPushButton *button_div = new QPushButton("/");
    QPushButton *button_mod = new QPushButton("%");
   
    QPushButton *button_eq = new QPushButton("=");
    QPushButton *button_clear = new QPushButton("C");
    QPushButton *button_unary = new QPushButton("+/-");
    QPushButton *button_dec = new QPushButton(".");


    // Create the button grid
    QGridLayout *buttonLayout = new QGridLayout();

    buttonLayout->addWidget(button_9, 0, 0);
    buttonLayout->addWidget(button_8, 0, 1);
    buttonLayout->addWidget(button_7, 0, 2);
    buttonLayout->addWidget(button_6, 1, 0);
    buttonLayout->addWidget(button_5, 1, 1);
    buttonLayout->addWidget(button_4, 1, 2);
    buttonLayout->addWidget(button_3, 2, 0);
    buttonLayout->addWidget(button_2, 2, 1);
    buttonLayout->addWidget(button_1, 2, 2);
    buttonLayout->addWidget(button_0, 3, 1);

    buttonLayout->addWidget(button_add, 0, 3);
    buttonLayout->addWidget(button_sub, 0, 4);
    buttonLayout->addWidget(button_mul, 1, 3);
    buttonLayout->addWidget(button_div, 1, 4);
    buttonLayout->addWidget(button_mod, 2, 3);
    
    buttonLayout->addWidget(button_eq, 2, 4);
    buttonLayout->addWidget(button_unary, 3, 0);
    buttonLayout->addWidget(button_dec, 3, 2);
    buttonLayout->addWidget(button_clear, 3, 3);


    // Add the button grid to the main layout
    mainLayout->addLayout(buttonLayout);


/*          EVENT: NUMBER BUTTON CLICKED            */
    connect(button_0, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("0");
        });

    connect(button_1, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("1");
        });

    connect(button_2, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("2");
        });

    connect(button_3, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("3");
        });

    connect(button_4, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("4");
        });

    connect(button_5, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("5");
        });

    connect(button_6, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("6");
        });

    connect(button_7, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("7");
        });

    connect(button_8, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("8");
        });

    connect(button_9, &QPushButton::clicked,
        this, [this]() {
            NumberButtonClicked("9");
        });
    
    connect(button_dec, &QPushButton::clicked,
        this, [this](){
            NumberButtonClicked(".");
        });

/*          EVENT:  OPERATOR BUTTON CLICKED     */

    connect(button_add, &QPushButton::clicked,
        this, [this]() {
            OperatorButtonClicked("+");
        });

    connect(button_sub, &QPushButton::clicked,
        this, [this]() {
            OperatorButtonClicked("-");
        });
    
    connect(button_mul, &QPushButton::clicked,
        this, [this]() {
            OperatorButtonClicked("*");
        });
    
    connect(button_div, &QPushButton::clicked,
        this, [this]() {
            OperatorButtonClicked("/");
        });

    connect(button_mod, &QPushButton::clicked,
        this, [this]() {
            OperatorButtonClicked("%");
        });

/*      EVENT:  CLEAR BUTTON CLICKED        */

        connect(button_clear, &QPushButton::clicked,
        this, [this]() {
            ClearButtonClicked();
        });

/*      EVENT:  EQUAL BUTTON CLICKED        */
        connect(button_eq, &QPushButton::clicked,
        this, [this]() {
            EqualButtonClicked();
        });
}

void CalculatorWindow::NumberButtonClicked(const QString &number)
{
    display->setText(display->text() + number);
    equation.append(number);
    display->setText(equation);
}

void CalculatorWindow::OperatorButtonClicked(const QString &op)
{
    display->setText(display->text() + " " + op + " ");
    equation.append(" " + op + " ");
    display->setText(equation);
}

void CalculatorWindow::ClearButtonClicked(){
    display->setText("");
    equation = "";
}

void CalculatorWindow::EqualButtonClicked(){
    std::string solution = equation.toStdString();

    Parser parsed(solution);

    QString output = QString::fromStdString(solution);
    display->setText(output.Value());
}