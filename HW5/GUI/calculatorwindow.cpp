#include <QApplication>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QComboBox>
#include <QToolBar>
#include <QAction>
#include <QMenu>
#include <QFile>
#include <QDebug>
#include <QDesktopServices>
#include <QUrl>
#include <QMessageBox>

#include "calculatorwindow.h"
#include "../parser.h"
#include "../element.h"
#include "../operation.h"

CalculatorWindow::CalculatorWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("calculator");
    resize(400, 500);

    // Create the display
    display = new QLineEdit(this);

    display->setPlaceholderText("Enter an expression...");
    display->setReadOnly(true);

    
    // Create the main vertical layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QToolBar *toolBar = new QToolBar(this);
    QMenu *appearanceMenu = new QMenu("Appearance", this);
    QMenu *funMenu = new QMenu("Function", this);


    mainLayout->addWidget(toolBar);

    toolBar->addAction(appearanceMenu->menuAction());
    toolBar->addAction(funMenu->menuAction());

    /* adding actions for toolbar? */
    QAction *lightAction = appearanceMenu->addAction("Light");
    QAction *pinkAction = appearanceMenu->addAction("Pink");
    QAction *midnightAction = appearanceMenu->addAction("Midnight");
    QAction *obnoxiousAction = appearanceMenu->addAction("Eye Sore");

    /*fun bar*/
    QAction *youtubeAction = funMenu->addAction("Watch a Video");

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
    QPushButton *button_open = new QPushButton("(");
    QPushButton *button_close = new QPushButton(")");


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
    buttonLayout->addWidget(button_sub, 1, 3);
    buttonLayout->addWidget(button_mul, 2, 3);
    buttonLayout->addWidget(button_div, 3, 3);
    buttonLayout->addWidget(button_mod, 4, 3);
    
    buttonLayout->addWidget(button_eq, 4, 1);
    buttonLayout->addWidget(button_unary, 5, 3);
    buttonLayout->addWidget(button_dec, 4, 0);
    buttonLayout->addWidget(button_clear, 4, 2);
    buttonLayout->addWidget(button_open, 3, 0);
    buttonLayout->addWidget(button_close, 3, 2);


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

    connect(button_open, &QPushButton::clicked, this,
    [this]() { NumberButtonClicked("("); });

connect(button_close, &QPushButton::clicked, this,
    [this]() { NumberButtonClicked(")"); });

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

/*      EVENT:  UNARY BUTTON CLICKED        */
        connect(button_unary, &QPushButton::clicked,
        this, [this]() {
            UnaryButtonClicked();
        });

/*      EVENT:  EQUAL BUTTON CLICKED        */
        connect(button_eq, &QPushButton::clicked,
        this, [this]() {
            EqualButtonClicked();
        });

/*      EVENT:  FUN STUFF!      */
connect(youtubeAction, &QAction::triggered, this,
    [this]() {
        QString videoURL = "https://www.youtube.com/watch?v=VIDEO_ID";

        QMessageBox::information(
            this,
            "Calculator Tutorial",
            "Open this link in your local browser:\n\n" + videoURL
        );
    });

/*      EVENT:  THEME PICKED        */
connect(midnightAction, &QAction::triggered, this,
    [this]() { ChangeTheme("midnight"); });

connect(lightAction, &QAction::triggered, this,
    [this]() { ChangeTheme("light"); });

connect(pinkAction, &QAction::triggered, this,
    [this]() { ChangeTheme("pink"); });

connect(obnoxiousAction, &QAction::triggered, this,
    [this]() { ChangeTheme("obnoxious"); });


    ChangeTheme("light");
}

void CalculatorWindow::NumberButtonClicked(const QString &number)
{
    equation.append(number);
    display->setText(equation);
}

void CalculatorWindow::OperatorButtonClicked(const QString &op)
{
    equation.append(" " + op + " ");
    display->setText(equation);
}

void CalculatorWindow::ClearButtonClicked(){
    display->setText("");
    equation = "";
}

void CalculatorWindow::UnaryButtonClicked()
{
    // Don't do anything if the expression is empty.
    if (equation.isEmpty())
        return;

    // Start at the end of the expression and work backward.
    for (int i = equation.length() - 1; i >= 0; i--)
    {
        // Find the space separating the last number from the operator.
        if (equation.at(i) == ' ')
        {
            // Determine whether the last number is already negative.
            if (equation.at(i + 1) == '-')
            {
                // Remove the existing negative sign.
                equation.remove(i + 1, 1);
            }
            else
            {
                // Insert a negative sign before the last number.
                equation.insert(i + 1, '-');
            }

            // We've modified the last number, so stop searching.
            break;
        }

        // Handle an expression where the entire expression is one number.
        if (i == 0)
        {
            if (equation.at(0) == '-')
            {
                equation.remove(0, 1);
            }
            else
            {
                equation.insert(0, '-');
            }
        }
    }

    // Update the calculator display.
    display->setText(equation);
}

void CalculatorWindow::EqualButtonClicked()
{
    // Convert the equation into a standard C++ string
    std::string solution = equation.toStdString();

    // Create the parser
    Parser parsed;

    // Evaluate the expression and manage the returned pointer
    std::unique_ptr<Element> result(parsed.Parse(solution));

    // Convert the result into a QString
    QString output;

    if (result->IsDouble())
    {
        output = QString::number(result->DoubleValue(), 'g', 15);
    }
    else
    {
        output = QString::number(result->IntValue());
    }

    // Display the result
    display->setText(output);

    // Store the result for subsequent calculations
    equation = output;
    resultDisplayed = true;
}

void CalculatorWindow::ChangeTheme(const QString &theme)
{
    QFile styleFile("GUI/styles/" + theme + ".qss");

    if (styleFile.open(QFile::ReadOnly | QFile::Text))
    {
        setStyleSheet(styleFile.readAll());
        styleFile.close();
    }
    else
    {
        qWarning() << "Unable to load theme:" << theme;
    }
}

void CalculatorWindow::FunMenu(){

}