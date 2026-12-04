#include "Station_meteo.h"
#include <QtWidgets/QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    Station_meteo window;
    window.show();
    return app.exec();
}
