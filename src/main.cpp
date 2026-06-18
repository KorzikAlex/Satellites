/*****************************************************************//**
 * \file main.cpp
 * \brief Главный файл приложения.
 *********************************************************************/
#include "application/satellites_application.h"
#include "cmd_parser/cmd_parser.h"
#include "ui/main_window.h"

int main(int argc, char *argv[])
{
    SatellitesApplication app(argc, argv);
    SatellitesCmdParser cmdParser(app);

    MainWindow main_window;
    main_window.show();

    return app.exec();
}
