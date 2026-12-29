#include "calculatorwindow.h"
#include <QApplication>
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("NEXUS");
    QApplication::setStyle("Fusion");
    CalculatorWindow window;
    window.show();
    return app.exec();
}
