/**
 * @file exceptions.h
 * @brief Пользовательские исключения для трекера привычек.
 * 
 * Содержит иерархию классов исключений, используемых в проекте.
 * Все исключения наследуются от std::runtime_error.
 */

#ifndef HABIT_TRACKER_EXCEPTIONS_H
#define HABIT_TRACKER_EXCEPTIONS_H

#include <stdexcept>
#include <string>

/**
 * @brief Ошибка работы с файлами.
 * 
 * Выбрасывается при невозможности открыть, создать или записать файл.
 */
class FileError : public std::runtime_error {
public:
    /**
     * @brief Конструктор.
     * @param msg Сообщение об ошибке.
     */
    explicit FileError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Ошибка парсинга данных.
 * 
 * Выбрасывается при неверном формате строки в файле.
 */
class ParseError : public std::runtime_error {
public:
    /**
     * @brief Конструктор.
     * @param msg Сообщение об ошибке.
     */
    explicit ParseError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Объект не найден.
 * 
 * Выбрасывается, если привычка с указанным ID или отметка за дату не найдены.
 */
class NotFoundError : public std::runtime_error {
public:
    /**
     * @brief Конструктор.
     * @param msg Сообщение об ошибке.
     */
    explicit NotFoundError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Ошибка валидации данных.
 * 
 * Выбрасывается при передаче некорректных данных:
 * - пустое название или единица измерения
 * - неположительное количество
 * - неверный формат даты
 */
class ValidationError : public std::runtime_error {
public:
    /**
     * @brief Конструктор.
     * @param msg Сообщение об ошибке.
     */
    explicit ValidationError(const std::string& msg) : std::runtime_error(msg) {}
};

#endif // HABIT_TRACKER_EXCEPTIONS_H