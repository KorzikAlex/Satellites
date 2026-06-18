#pragma once

#include "ui_main_window.h"

#include <QMainWindow>
#include <QList>

class QWidget;
class QString;
class QEvent;

class TleParser;
class TleRecord;

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow
    : public QMainWindow
{
    Q_OBJECT

public:
    /*!
     * \brief MainWindow — Конструктор класса MainWindow
     * \details
     * Инициализирует пользовательский интерфейс и подключает сигналы к слотам.
     * \param parent Родительский виджет (обычно nullptr)
     */
    explicit MainWindow(QWidget *parent = nullptr);

    /*!
     * \brief ~MainWindow — Деструктор класса MainWindow
     * \details
     * Освобождает ресурсы, связанные с пользовательским интерфейсом.
     */
    ~MainWindow() override = default;

public slots:
    /*!
     * \brief openLocalFile — слот для открытия локального файла
     * \details
     * Слот, который вызывается при выборе локального файла для открытия.
     */
    void openLocalFile();

    /*!
     * \brief openUrl — слот для ввода URL
     * \details
     * Слот, который вызывается при выборе URL для открытия.
     */
    void openUrl();

    /*!
     * \brief showError — слот для отображения сообщения об ошибке
     * \param message Сообщение, которое будет отображено в окне информации
     * \details
     * Слот, который отображает информацию о программе.
     */
    void showError(const QString &message);

private:
    /*!
     * \brief showInfoWindow - показывает окно с информацией о спутниках
     * \param records Список записей TLE, которые будут отображаться в окне
     * \details
     * Этот метод создает новое окно с информацией о спутниках,
     * используя данные из списка records.
     */
    void showInfoWindow(const QList<TleRecord> &records);

    /*!
     * \brief bindActions - связывает действия с соответствующими слотами
     * \details
     * Этот метод подключает сигналы от элементов управления к слотам,
     * чтобы обеспечить функциональность приложения.
     */
    void bindActions();

    /*!
     * \brief ui_ — Указатель на объект пользовательского интерфейса
     * Содержит все элементы управления, созданные в Qt Designer.
     */
    std::unique_ptr<Ui::MainWindow> ui_;

    /*!
     * \brief tleParser_ — Указатель на объект TleParser
     * \details
     * Этот объект используется для загрузки и обработки TLE-файлов.
     */
    TleParser *tleParser_ = nullptr;
};
