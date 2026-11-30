#ifndef CALCULATORWINDOW_H
#define CALCULATORWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QComboBox>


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
    void UnaryButtonClicked();
    void ChangeTheme(const QString &theme);
    void FunMenu();

public:
    CalculatorWindow(QWidget *parent = nullptr);
};

#endif