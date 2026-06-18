/*****************************************************************//**
 * \file main.cpp
 * \brief Главный файл приложения.
 * 
 * \author Lumic
 * \date   June 2026
 *********************************************************************/
#include "ui/main_window.h"

#include "application/satellites_application.h"

int main(int argc, char *argv[])
{
    SatellitesApplication app(argc, argv);

    MainWindow main_window;
    main_window.show();

    return app.exec();            //! Запуск главного цикла обработки событий приложения
}
