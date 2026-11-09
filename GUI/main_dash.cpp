#include <QApplication>
#include <QScreen>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // The layout is designed for about 1300 x 900; shrink it on smaller screens.
    QRect avail = QGuiApplication::primaryScreen()->availableGeometry();
    double k = qMin(1.0, qMin(avail.width() * 0.97 / 1300.0, avail.height() * 0.93 / 900.0));
    MainWindow::setScale(k);

    MainWindow w;
    w.resize(qRound(1300 * k), qRound(900 * k));
    w.show();
    return app.exec();
}
