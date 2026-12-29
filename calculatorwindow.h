#pragma once
#include <QMainWindow>
#include <QLineEdit>
#include <QListWidget>
#include <QLabel>
#include <QGridLayout>
class CalculatorWindow : public QMainWindow {
 Q_OBJECT
public: explicit CalculatorWindow(QWidget *parent=nullptr);
protected: void keyPressEvent(QKeyEvent *event) override;
private:
 QLineEdit *display; QListWidget *history; QLabel *modeLabel; bool degreeMode=true; double memoryValue=0;
 void addButton(QGridLayout*,const QString&,int,int); void calculate(); void applyStyle();
};
