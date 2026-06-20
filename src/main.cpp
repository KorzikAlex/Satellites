/*!
 * \file main.cpp
 * \brief Главный файл приложения.
 */
#include <QApplication>

#include "UI/MainWindow.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv); //! Создание экземпляра QApplication
    MainWindow initial_window;    //! Создание главного окна приложения
    initial_window.show();        //! Отображение главного окна
    return app.exec();            //! Запуск главного цикла обработки событий приложения
}
