#include "habit.h"

Habit::Habit(int id, std::string name, std::string unit)
    : id_(id), name_(std::move(name)), unit_(std::move(unit)) {}

int Habit::getId() const { return id_; }

const std::string& Habit::getName() const { return name_; }

const std::string& Habit::getUnit() const { return unit_; }

void Habit::setName(const std::string& name) { name_ = name; }

void Habit::setUnit(const std::string& unit) { unit_ = unit; }