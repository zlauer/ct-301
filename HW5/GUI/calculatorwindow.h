#ifndef CALCULATORWINDOW_H
#define CALCULATORWINDOW_H

#include <QWidget>
#include <QLineEdit>


class CalculatorWindow : public QWidget
{

private:
    QLineEdit *display;
    QString equation = "";
    bool resultDisplayed = false;

    void NumberButtonClicked(const QString &number);
    void OperatorButtonClicked(const QString &op);
    void ClearButtonClicked();
    void EqualButtonClicked();

public:
    CalculatorWindow(QWidget *parent = nullptr);
};

#endif