#ifndef HABIT_TRACKER_FILE_IO_H
#define HABIT_TRACKER_FILE_IO_H

#include <map>
#include <string>
#include <vector>

#include "habit.h"

/**
 * @brief Читает список привычек из файла.
 *
 * Формат: каждая строка содержит id;название;единица_измерения.
 * @param path Путь к файлу.
 * @return std::vector<Habit> Вектор привычек.
 * @throw FileError если файл не удалось открыть.
 * @throw ParseError если строка имеет неверный формат.
 */
std::vector<Habit> readHabits(const std::string &path);

/**
 * @brief Читает отметки выполнения из файла.
 *
 * Формат: каждая строка содержит id_привычки;дата;количество.
 * @param path Путь к файлу.
 * @return std::map<int, std::map<std::string, int>> Словарь отметок.
 * @throw FileError если файл не удалось открыть.
 * @throw ParseError если строка имеет неверный формат.
 */
std::map<int, std::map<std::string, int>> readMarks(const std::string &path);

/**
 * @brief Записывает список привычек в файл.
 * @param path Путь к файлу.
 * @param habits Вектор привычек для записи.
 * @throw FileError если файл не удалось создать или записать.
 */
void writeHabits(const std::string &path, const std::vector<Habit> &habits);

/**
 * @brief Записывает отметки выполнения в файл.
 * @param path Путь к файлу.
 * @param marks Словарь отметок для записи.
 * @throw FileError если файл не удалось создать или записать.
 */
void writeMarks(const std::string &path,
                const std::map<int, std::map<std::string, int>> &marks);

#endif