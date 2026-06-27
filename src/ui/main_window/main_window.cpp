/*!
 * \file mainwindow.cpp
 * \brief Исходный файл для главного окна приложения
 */
#include "main_window.h"
#include "./ui_main_window.h"

#include <utility>

#include <QInputDialog>
#include <QFileDialog>
#include <QEvent>
#include <QOperatingSystemVersion>
#include <QWidget>
#include <QPushButton>
#include <QGuiApplication>
#include <QLatin1String>
#include <QIcon>
#include <QDialog>
#include <QUrl>
#include <QMessageBox>
#include <QStyleHints>

#include "utils/tle_parser/tle_parser.h"

void MainWindow::changeEvent(QEvent *event)
{
    //! Обработка события смены темы
    if (event->type() == QEvent::ThemeChange) {
        //! Определяем текущую ОС и версию
        const auto os = QOperatingSystemVersion::current();
        //! На Windows 10 (или ниже) тема не меняется, пропускаем изменения иконок
        if (!(os.type() == QOperatingSystemVersionBase::OSType::Windows && os.majorVersion() == 10))
            updateStyles();
    }
    //! Вызов базовой реализации для обработки других событий
    QMainWindow::changeEvent(event);
}

void MainWindow::updateStyles()
{
    //! Получаем текущую цветовую схему
    const auto scheme = QGuiApplication::styleHints()->colorScheme();

    const bool dark = (QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark);

    //! Устанавливаем суффикс для иконок в зависимости от цветовой схемы
    const QString suffix = (scheme == Qt::ColorScheme::Dark ? QStringLiteral("_dark")
                                                            : QStringLiteral("_light"));

    QList<std::pair<QPushButton *, QString>> icons = {{this->ui_->filePushButton,
                                                   QLatin1String("upload")},
                                                  {this->ui_->urlPushButton,
                                                   QLatin1String("cloud_download")}};

    for (auto &p : icons)
        p.first->setIcon(QIcon(QLatin1String(":/icons/") + p.second + suffix + "-24.svg"));
}

void MainWindow::openLocalFile()
{
    //! Открытие диалогового окна для выбора файла
    const QString filePath = QFileDialog::getOpenFileName(this,
                                                          tr("Открыть TLE файл"),
                                                          "",
                                                          tr("TLE файлы (*.txt *.tle)"));
    this->tleParser_->loadFromFile(filePath); //! Если пользователь выбрал файл
}

void MainWindow::openUrl()
{
    QInputDialog dlg(this);                      //! Создание диалогового окна для ввода URL
    dlg.setWindowTitle(tr("Введите ссылку"));    //! Установка заголовка окна
    dlg.setLabelText(tr("Ссылка на TLE‑файл:")); //! Установка текста метки
    dlg.setMinimumWidth(500);                    //! Установка минимальной ширины окна
    dlg.resize(600, dlg.height());               //! Установка размера окна
    //! Если пользователь нажал "ОК" в диалоговом окне
    if (dlg.exec() == QDialog::Accepted) {
        QString urlPath = dlg.textValue(); //! Получение введённого URL
        //! Проверка на пустое поле URL
        if (urlPath.isEmpty()) {
            this->showError(tr("Пустое поле URL")); //! Если поле пустое, показываем ошибку
            return;
        }
        QUrl url(urlPath); //! Создание объекта QUrl из введённой строки
        //! Проверка валидности URL
        if (!url.isValid()) {
            this->showError(tr("Неверный URL")); //! Если URL невалиден, показываем ошибку
            return;
        }
        this->tleParser_->loadFromUrl(url); //! Загрузка данных TLE из указанного URL
    }
}

void MainWindow::showError(const QString &message)
{
    //! Показываем сообщение об ошибке при загрузке данных
    QMessageBox::critical(this, tr("Ошибка"), message);
}

void MainWindow::showInfoWindow(const QList<TleRecord> &records)
{
    //! Создание нового окна с информацией о спутниках
    InfoWindow *infoWindow_ = new InfoWindow(records);

    //! Подключаем сигнал для обработки открытия локального файла в окне InfoWindow
    this->connect(infoWindow_, &InfoWindow::requestOpenLocalFile, this, &MainWindow::openLocalFile);
    //! Подключаем сигнал для обработки открытия URL в окне InfoWindow
    this->connect(infoWindow_, &InfoWindow::requestOpenUrl, this, &MainWindow::openUrl);

    //! Устанавливаем атрибут для автоматического удаления окна при закрытии
    infoWindow_->setAttribute(Qt::WA_DeleteOnClose);
    this->hide();        //! Скрываем главное окно при открытии окна с информацией
    infoWindow_->show(); //! Показываем окно с информацией о спутниках
}

void MainWindow::bindActions()
{
    //! Подключаем сигнал ошибки к слоту showError
    this->connect(this->tleParser_, &TleParser::errorOccurred, this, &MainWindow::showError);
    //! Подключаем сигнал завершения парсинга к слоту showInfoWindow
    this->connect(this->tleParser_, &TleParser::parsingFinished, this, [this]() {
        this->showInfoWindow(this->tleParser_->records());
    });

    //! Подключаем сигнал к кнопке "filePushButton"
    this->connect(this->ui_->filePushButton,
                  &QPushButton::clicked,
                  this,
                  &MainWindow::openLocalFile);

    //! Подключаем сигнал к кнопке "UrlPushButton"
    this->connect(this->ui_->urlPushButton, &QPushButton::clicked, this, &MainWindow::openUrl);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui_(new Ui::MainWindow)
    , tleParser_(new TleParser(this))
{
    this->ui_->setupUi(this); //! Инициализация пользовательского интерфейса

    this->updateStyles(); //! Обновление стилей приложения при смене темы

    this->bindActions(); //! Связываем действия с соответствующими слотами
}

MainWindow::~MainWindow() = default;
