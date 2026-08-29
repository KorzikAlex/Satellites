/*!
 * \file TleStatisctics.hpp
 * \brief Заголовочный файл для структуры TleStatistics
 * \details
 * Этот файл содержит определение структуры TleStatistics,
 * которая используется для хранения статистики по спутникам в формате TLE.
 * \author KorzikAlex
 * \copyright This project is released under the MIT License.
 * \date 2025
 */
#pragma once
#include "TleRecord.hpp"

#include <QDateTime>
#include <QTimeZone>

/*!
 * \brief TleStatistics - структура для хранения статистики по спутникам TLE
 * \details
 * Эта структура содержит методы для вычисления статистики по спутникам,
 * таким как количество запусков по годам, наклонение и дата самой старой эпохи.
 */
struct TleStatistics
{
    const QList<TleRecord> records;                           //! Список записей TLE
    QDateTime oldestEpoch = QDateTime::currentDateTime(); //! Самая старая дата из записей TLE
    std::map<int, int> launchesPerYear;                       //! Количество запусков спутников по годам
    std::map<int, int> inclinationBins; //! Количество спутников в каждом диапазоне наклонения

    explicit TleStatistics(const QList<TleRecord> &recs)
        : records{ recs }
    {
        this->compute(); //! Вычисляем статистику за один проход по записям TLE
    }

private:
    /*!
     * \brief compute - вычисляет всю статистику за один проход по записям TLE
     * \details
     * Этот метод проходит по списку записей TLE один раз и вызывает для каждой
     * записи методы обновления статистики.
     */
    void compute()
    {
        //! Находим самую старую дату
        bool first = true; //! Флаг для первого элемента
        for (const TleRecord &record : this->records)
        {
            this->computeOldest(record, first);  //! Обновляем самую старую дату
            this->computeLaunchesPerYear(record); //! Обновляем счетчик запусков
            this->computeInclinationBins(record); //! Обновляем счетчик наклонений
        }
    }

    /*!
     * \brief computeOldest - обновляет самую старую дату на основе одной записи TLE
     * \details
     * Этот метод строит QDateTime из значений epochTime и epochYearSuffix записи
     * и обновляет oldestEpoch, если полученная дата раньше текущей.
     */
    void computeOldest(const TleRecord &record, bool &first)
    {
        const int day = record.epochTime; //! Целая часть epochTime представляет собой день года
        //! Дробная часть epochTime представляет собой время в одном дне
        const double frac = record.epochTime - day;
        //! Определяем год из epochYearSuffix
        const int year = record.epochYearSuffix < 57 ? 2000 + record.epochYearSuffix
                                                     : 1900 + record.epochYearSuffix;

        const QDate date = QDate{ year, 1, 1 }.addDays(day - 1); //! Создание даты из года и дня года
        //! Создание времени из дробной части эпохи
        const QTime time = QTime{ 0, 0 }.addSecs(frac * 86400);
        //! Создание QDateTime из даты и времени
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        const QDateTime dt{ date, time, Qt::UTC };
#else
        const QDateTime dt{ date, time, QTimeZone::utc() };
#endif
        if (first || dt < this->oldestEpoch)
        {
            //! Если это первый элемент или дата меньше текущей самой старой даты
            this->oldestEpoch = dt;
            first = false;
        }
    }

    /*!
     * \brief computeLaunchesPerYear - обновляет счетчик запусков для одной записи TLE
     * \details
     * Этот метод определяет год запуска записи на основе yearLaunch
     * и увеличивает соответствующий счетчик.
     */
    void computeLaunchesPerYear(const TleRecord &rec)
    {
        //! Определяем год запуска
        const int year = rec.yearLaunch < 57 ? 2000 + rec.yearLaunch : 1900 + rec.yearLaunch;
        this->launchesPerYear[year]++; //! Увеличиваем счетчик запусков для этого года
    }

    /*!
     * \brief computeInclinationBins - обновляет счетчик наклонения для одной записи TLE
     * \details
     * Этот метод округляет наклонение записи до ближайшего целого числа
     * и увеличивает соответствующий счетчик.
     */
    void computeInclinationBins(const TleRecord &rec)
    {
        const int deg = std::round(rec.inclination); //! Округляем наклонение до ближайшего целого числа
        this->inclinationBins[deg]++; //! Увеличиваем счетчик спутников для этого наклонения
    }
};
