#ifndef CAR_HPP
#define CAR_HPP

#include <cstddef>
#include <string>
#include <vector>

class Engine {
private:
    int power_;
    std::string type_;

public:
    Engine(int power, const std::string& type);
    int getPower() const;
    const std::string& getType() const;
};

class Wheel {
private:
    double diameter_;

public:
    explicit Wheel(double diameter);
    double getDiameter() const;
};

class Driver {
private:
    std::string name_;
    int experienceYears_;

public:
    Driver(const std::string& name, int experienceYears);
    const std::string& getName() const;
    int getExperience() const;
};

class Car {
private:
    // КОМПОЗИЦИЯ: engine_ и wheels_ создаются внутри Car и уничтожаются вместе с ним.
    Engine engine_;
    std::vector<Wheel> wheels_;

    // АГРЕГАЦИЯ: driver_ — внешний объект, время жизни которого не зависит от Car.
    Driver* driver_;

public:
    static constexpr std::size_t WHEEL_COUNT = 4;

    Car(int enginePower, const std::string& engineType, double wheelDiameter);

    void setDriver(Driver* driver);
    void removeDriver();
    void describe() const;
};

/*
 * КОНТРОЛЬНЫЙ ВОПРОС:
 * Что произойдёт с Engine при удалении Car? А с Driver?
 * ОТВЕТ:
 * 1) При удалении Car объект Engine (и все 4 объекта Wheel) уничтожаются автоматически,
 *    так как они связаны с Car отношением КОМПОЗИЦИИ (хранятся по значению внутри Car).
 * 2) Внешний объект Driver при удалении Car НЕ удаляется и продолжает существовать,
 *    так как связан с Car отношением АГРЕГАЦИИ (Car хранит лишь невладеющий указатель Driver*).
 */
void run_task2_demo();

#endif // CAR_HPP
