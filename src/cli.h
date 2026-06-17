#ifndef HABIT_TRACKER_CLI_H
#define HABIT_TRACKER_CLI_H

#include <string>

/**
 * @brief Выводит главное меню приложения.
 */
void printMenu();

/**
 * @brief Возвращает текущую дату в формате YYYY-MM-DD.
 * @return std::string Дата.
 */
std::string getTodayDate();

/**
 * @brief Запускает интерактивный цикл командной строки.
 *
 * Принимает ссылки на пути к файлам, так как они могут быть заданы
 * пользователем при запуске. Обрабатывает ввод команд,
 * вызывает соответствующие методы трекера и сохраняет данные при выходе.
 * @param habits_path Путь к файлу привычек.
 * @param marks_path Путь к файлу отметок.
 */
void runCLI(const std::string &habits_path, const std::string &marks_path);

#endif