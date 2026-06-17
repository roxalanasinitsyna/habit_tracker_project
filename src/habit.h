#ifndef HABIT_TRACKER_HABIT_H
#define HABIT_TRACKER_HABIT_H

#include <string>

/**
 * @brief Класс, представляющий одну привычку.
 *
 * Содержит уникальный идентификатор, название и единицу измерения.
 */
class Habit {
public:
  /**
   * @brief Конструктор привычки.
   * @param id Уникальный идентификатор привычки.
   * @param name Название привычки.
   * @param unit Единица измерения (например, "страниц", "стаканов").
   */
  Habit(int id, std::string name, std::string unit);

  /**
   * @brief Возвращает идентификатор привычки.
   * @return int Идентификатор.
   */
  int getId() const;

  /**
   * @brief Возвращает название привычки.
   * @return const std::string& Название.
   */
  const std::string &getName() const;

  /**
   * @brief Возвращает единицу измерения привычки.
   * @return const std::string& Единица измерения.
   */
  const std::string &getUnit() const;

  /**
   * @brief Устанавливает новое название привычки.
   * @param name Новое название.
   */
  void setName(const std::string &name);

  /**
   * @brief Устанавливает новую единицу измерения.
   * @param unit Новая единица измерения.
   */
  void setUnit(const std::string &unit);

private:
  int id_;          ///< Уникальный идентификатор привычки
  std::string name_; ///< Название привычки
  std::string unit_; ///< Единица измерения привычки
};

#endif