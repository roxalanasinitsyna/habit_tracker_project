#ifndef HABIT_TRACKER_TRACKER_H
#define HABIT_TRACKER_TRACKER_H

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "habit.h"

/**
 * @brief Структура для хранения статистики по привычке.
 */
struct HabitStats {
    int total_units;      ///< Общее количество единиц
    double avg_per_day;   ///< Среднее количество в день
    int total_days;       ///< Количество дней с отметками
};

/**
 * @brief Ядро логики трекера привычек.
 *
 * Управляет списком привычек и ежедневными отметками.
 * Не зависит от ввода-вывода — данные передаются и забираются через методы.
 */
class Tracker {
public:
    /**
     * @brief Добавляет новую привычку.
     * @param name Название привычки.
     * @param unit Единица измерения.
     * @return int Идентификатор созданной привычки.
     * @throw ValidationError если название пустое.
     */
    int addHabit(const std::string& name, const std::string& unit);

    /**
     * @brief Отмечает выполнение привычки в указанную дату.
     * @param habit_id Идентификатор привычки.
     * @param date Дата в формате YYYY-MM-DD.
     * @param amount Выполненное количество единиц.
     * @throw NotFoundError если привычка с habit_id не найдена.
     * @throw ValidationError если amount <= 0 или дата некорректна.
     */
    void markHabit(int habit_id, const std::string& date, int amount);

    /**
     * @brief Редактирует количество выполнений для указанной даты.
     * @param habit_id Идентификатор привычки.
     * @param date Дата в формате YYYY-MM-DD.
     * @param new_amount Новое количество.
     * @throw NotFoundError если привычка или отметка не найдены.
     * @throw ValidationError если new_amount <= 0 или дата некорректна.
     */
    void editMark(int habit_id, const std::string& date, int new_amount);

    /**
     * @brief Редактирует название привычки.
     * @param habit_id Идентификатор привычки.
     * @param new_name Новое название.
     * @throw NotFoundError если привычка не найдена.
     * @throw ValidationError если название пустое.
     */
    void editHabitName(int habit_id, const std::string& new_name);

    /**
     * @brief Редактирует единицу измерения привычки.
     * @param habit_id Идентификатор привычки.
     * @param new_unit Новая единица измерения.
     * @throw NotFoundError если привычка не найдена.
     * @throw ValidationError если единица измерения пустая.
     */
    void editHabitUnit(int habit_id, const std::string& new_unit);

    /**
     * @brief Возвращает топ-n привычек по суммарному количеству выполнений.
     * @param n Количество привычек в топе.
     * @return std::vector<std::pair<Habit, int>> Вектор пар (привычка, сумма).
     */
    std::vector<std::pair<Habit, int>> getTopHabits(int n) const;

    /**
     * @brief Вычисляет страйк (количество дней подряд) для привычки.
     *
     * Страйк считается от самой поздней даты отметки назад.
     * @param habit_id Идентификатор привычки.
     * @return int Количество дней подряд, начиная с последней отметки.
     * @throw NotFoundError если привычка не найдена.
     */
    int getStreak(int habit_id) const;

    /**
     * @brief Возвращает статистику по привычке.
     * @param habit_id Идентификатор привычки.
     * @return HabitStats Структура с общей статистикой.
     * @throw NotFoundError если привычка не найдена.
     */
    HabitStats getHabitStats(int habit_id) const;

    /**
     * @brief Возвращает константную ссылку на список привычек.
     * @return const std::vector<Habit>& Список привычек.
     */
    const std::vector<Habit>& getHabits() const;

    /**
     * @brief Возвращает константную ссылку на данные отметок.
     * @return const std::map<int, std::map<std::string, int>>& Отметки.
     */
    const std::map<int, std::map<std::string, int>>& getMarks() const;

    /**
     * @brief Загружает данные в трекер из готовых структур.
     * @param habits Список привычек.
     * @param marks Карта отметок.
     */
    void loadData(std::vector<Habit> habits,
                  std::map<int, std::map<std::string, int>> marks);

    /**
     * @brief Находит привычку по идентификатору.
     * @param habit_id Идентификатор привычки.
     * @return const Habit& Ссылка на найденную привычку.
     * @throw NotFoundError если привычка не найдена.
     */
    const Habit& findHabit(int habit_id) const;

private:
    std::vector<Habit> habits_;
    std::map<int, std::map<std::string, int>> marks_;
    int next_id_ {1};

    /**
     * @brief Проверяет корректность даты.
     * @param date Дата в формате YYYY-MM-DD.
     * @return true если дата корректна.
     */
    bool isValidDate(const std::string& date) const;
};

#endif