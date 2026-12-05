#include "Car.hpp"
#include <iostream>
#include <stdexcept>

Engine::Engine(int power, const std::string& type) {
    if (power <= 0) {
        throw std::invalid_argument("Мощность двигателя должна быть > 0 л.с.");
    }
    if (type != "petrol" && type != "diesel" && type != "electric") {
        throw std::invalid_argument("Тип двигателя должен быть petrol, diesel или electric.");
    }
    power_ = power;
    type_ = type;
}

int Engine::getPower() const { return power_; }
const std::string& Engine::getType() const { return type_; }

Wheel::Wheel(double diameter) {
    if (diameter <= 0.0) {
        throw std::invalid_argument("Диаметр колеса должен быть > 0 см.");
    }
    diameter_ = diameter;
}

double Wheel::getDiameter() const { return diameter_; }

Driver::Driver(const std::string& name, int experienceYears) {
    if (name.empty()) {
        throw std::invalid_argument("Имя водителя не может быть пустым.");
    }
    if (experienceYears < 0) {
        throw std::invalid_argument("Стаж водителя не может быть отрицательным.");
    }
    name_ = name;
    experienceYears_ = experienceYears;
}

const std::string& Driver::getName() const { return name_; }
int Driver::getExperience() const { return experienceYears_; }

Car::Car(int enginePower, const std::string& engineType, double wheelDiameter)
    : engine_(enginePower, engineType), driver_(nullptr) {
    wheels_.reserve(WHEEL_COUNT);
    for (std::size_t i = 0; i < WHEEL_COUNT; ++i) {
        wheels_.emplace_back(wheelDiameter);
    }
}

void Car::setDriver(Driver* driver) { driver_ = driver; }
void Car::removeDriver() { driver_ = nullptr; }

void Car::describe() const {
    std::cout << "Автомобиль: двигатель " << engine_.getPower() << " л.с. (" << engine_.getType() << "), "
        << wheels_.size() << " колеса диаметром " << wheels_[0].getDiameter() << " см, "
        << "водитель: "
        << (driver_ ? driver_->getName() + " (стаж " + std::to_string(driver_->getExperience()) + " лет)"
            : "нет водителя")
        << "\n";
}

void run_task2_demo() {
    std::cout << "\n=== ЗАДАНИЕ 2: Композиция и агрегация ===\n";

    Driver driver("Алексей Смирнов", 8);

    {
        Car car(150, "petrol", 65.0);
        car.describe();

        car.setDriver(&driver);
        car.describe();
    } // Здесь car уничтожается вместе с Engine и 4 Wheel

    std::cout << "Объект Car удалён, но Driver '" << driver.getName()
        << "' (стаж " << driver.getExperience() << " лет) продолжает существовать отдельно!\n";
}
