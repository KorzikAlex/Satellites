/*!
 * \file mainwindow.cpp
 * \brief Исходный файл для главного окна приложения
 * \details
 * Этот файл содержит реализацию класса MainWindow,
 * который представляет главное окно приложения.
 * \author KorzikAlex
 * \copyright This project is released under the MIT License.
 * \date 2025
 */
#include "InitialDialog.hpp"
#include "./ui_InitialDialog.h"

#include <QInputDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QStyleHints>
#include <QPointer>

#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
#include <QOperatingSystemVersion>
#endif
#include "InfoWindow.hpp"
#include "Utils/TleParser.hpp"
#include "Utils/TleRecord.hpp"


void InitialDialog::changeEvent(QEvent* event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    //! Обработка события смены темы
    if (event->type() == QEvent::Type::ThemeChange)
    {
        //! Определяем текущую ОС и версию
        const QOperatingSystemVersion os = QOperatingSystemVersion::current();
        //! На Windows 10 (или ниже) тема не меняется, пропускаем изменения иконок
        if (!(os.type() == QOperatingSystemVersionBase::OSType::Windows && os.majorVersion() == 10))
        {
            this->updateStyles();
        }
    }
#endif
    //! Вызов базовой реализации для обработки других событий
    QDialog::changeEvent(event);
}

#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
void InitialDialog::updateStyles()
{
    //! Получаем текущую цветовую схему
    const Qt::ColorScheme scheme = QGuiApplication::styleHints()->colorScheme();

    const bool dark = (QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark);

    //! Устанавливаем суффикс для иконок в зависимости от цветовой схемы
    const QString suffix = (scheme == Qt::ColorScheme::Dark ? QLatin1String{ "_dark" }
    : QLatin1String{ "_light" });

    QList<std::pair<QPushButton*, QString>> icons = { {this->ui_->filePushButton,
                                                   QLatin1String{"upload"}},
                                                  {this->ui_->urlPushButton,
                                                   QLatin1String{"cloud_download"}} };

    for (std::pair<QPushButton*, QString>& p : icons)
    {
        p.first->setIcon(QIcon{ QLatin1String{":/icons/"} + p.second + suffix + "-32.svg" });
    }
}
#endif


void InitialDialog::openLocalFile()
{
    //! Открытие диалогового окна для выбора файла
    const QString filePath = QFileDialog::getOpenFileName(this,
        tr("Открыть TLE файл"),
        "",
        tr("TLE файлы (*.txt *.tle)"));

    //! Проверяем, что путь к файлу не пустой
    if (filePath.isEmpty())
    {
        return;
    }

    this->tleParser_->loadFromFile(filePath); //! Если пользователь выбрал файл
}

void InitialDialog::openUrl()
{
    bool ok = false;

    const QString urlPath = QInputDialog::getText(this, tr("Введите ссылку"), tr("Ссылка на TLE‑файл:"), QLineEdit::EchoMode::Normal, {}, &ok);

    if (!ok)
    {
        return;
    }

    const QString trimmedUrl{ urlPath.trimmed() };

    if (trimmedUrl.isEmpty())
    {
        this->showError(tr("Пустое поле URL"));
        return;
    }

    const QUrl url{ trimmedUrl };

    if (!url.isValid() || url.host().isEmpty())
    {
        this->showError(tr("Неверный URL"));
        return;
    }

    this->tleParser_->loadFromUrl(url); //! Загрузка данных TLE из указанного URL
}

void InitialDialog::showError(const QString& message)
{
    //! Показываем сообщение об ошибке при загрузке данных
    QMessageBox::critical(this, tr("Ошибка"), message);
}

void InitialDialog::showInfoWindow(const QList<TleRecord>& records)
{
    //! Создание нового окна с информацией о спутниках
    InfoWindow* infoWindow_ = new InfoWindow{ records };

    //! Подключаем сигнал для обработки открытия локального файла в окне InfoWindow
    this->QObject::connect(infoWindow_, &InfoWindow::requestOpenLocalFile, this, &InitialDialog::openLocalFile);
    //! Подключаем сигнал для обработки открытия URL в окне InfoWindow
    this->QObject::connect(infoWindow_, &InfoWindow::requestOpenUrl, this, &InitialDialog::openUrl);

    //! Устанавливаем атрибут для автоматического удаления окна при закрытии
    infoWindow_->setAttribute(Qt::WidgetAttribute::WA_DeleteOnClose);
    this->hide();        //! Скрываем главное окно при открытии окна с информацией
    infoWindow_->show(); //! Показываем окно с информацией о спутниках
}

void InitialDialog::bindActions()
{
    //! Подключаем сигнал ошибки к слоту showError
    this->QObject::connect(this->tleParser_, &TleParser::errorOccurred, this, &InitialDialog::showError);
    //! Подключаем сигнал завершения парсинга к слоту showInfoWindow
    this->QObject::connect(this->tleParser_, &TleParser::parsingFinished, this, [this]() {
        this->showInfoWindow(this->tleParser_->records());
        });

    //! Подключаем сигнал к кнопке "filePushButton"
    this->QObject::connect(this->ui_->filePushButton,
        &QPushButton::clicked,
        this,
        &InitialDialog::openLocalFile);

    //! Подключаем сигнал к кнопке "UrlPushButton"
    this->QObject::connect(this->ui_->urlPushButton, &QPushButton::clicked, this, &InitialDialog::openUrl);
}

InitialDialog::InitialDialog(QWidget* parent)
    : QDialog{ parent }
    , ui_{ new Ui::InitialDialog }
    , tleParser_{ new TleParser{this} }
{
    this->ui_->setupUi(this); //! Инициализация пользовательского интерфейса

#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    this->updateStyles(); //! Обновление стилей приложения при смене темы
#endif

    this->bindActions(); //! Связываем действия с соответствующими слотами
}

InitialDialog::~InitialDialog() = default;
