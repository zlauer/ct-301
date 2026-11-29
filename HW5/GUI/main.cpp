#include <QApplication>
#include "calculatorwindow.h"

int main(int argc, char *argv[])
{
    // Initialize the Qt application
    QApplication app(argc, argv);

    // Create our calculator window
    CalculatorWindow window;

    // Display the window
    window.show();

    // Start the application's event loop
    return app.exec();
}