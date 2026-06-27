/*!
 * \file main.cpp
 * \brief Главный файл приложения.
 */
#include <QApplication>

#include "application/satellites_application.h"
#include "ui/main_window/main_window.h"

int main(int argc, char *argv[])
{
    SatellitesApplication app(argc, argv); //! Создание экземпляра SatellitesApplication
    MainWindow initial_window;    //! Создание главного окна приложения
    initial_window.show();        //! Отображение главного окна
    return app.exec();            //! Запуск главного цикла обработки событий приложения
}
