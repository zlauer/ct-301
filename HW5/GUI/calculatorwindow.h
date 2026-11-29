#ifndef CALCULATORWINDOW_H
#define CALCULATORWINDOW_H

#include <QWidget>
#include <QLineEdit>


class CalculatorWindow : public QWidget
{

private:
    QLineEdit *display;
    QString equation = "";

    void NumberButtonClicked(const QString &number);
    void OperatorButtonClicked(const QString &op);
    void ClearButtonClicked();

public:
    CalculatorWindow(QWidget *parent = nullptr);
};

#endif