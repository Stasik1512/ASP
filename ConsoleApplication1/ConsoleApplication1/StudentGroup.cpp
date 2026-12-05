#include "StudentGroup.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
    constexpr int MIN_GRADE = 2;
    constexpr int MAX_GRADE = 5;

    bool approx_equal(double a, double b, double eps = 1e-6) {
        return std::fabs(a - b) < eps;
    }
} // namespace

Student::Student(const std::string& fullName) {
    if (fullName.empty()) {
        throw std::invalid_argument("ФИО студента не может быть пустым.");
    }
    fullName_ = fullName;
}

const std::string& Student::getFullName() const { return fullName_; }
const std::map<std::string, std::vector<int>>& Student::getGrades() const { return grades_; }

void Student::addGrade(const std::string& subject, int value) {
    if (subject.empty()) {
        throw std::invalid_argument("Название предмета не может быть пустым.");
    }
    if (value < MIN_GRADE || value > MAX_GRADE) {
        throw std::invalid_argument("Оценка должна быть целым числом от 2 до 5.");
    }
    grades_[subject].push_back(value);
    cacheValid_ = false; // Инвалидация кэша
}

double Student::getAverageGrade() const {
    if (cacheValid_) {
        return cachedAverage_;
    }
    long long sum = 0;
    std::size_t count = 0;
    for (const auto& pair : grades_) {
        for (int g : pair.second) {
            sum += g;
            ++count;
        }
    }
    cachedAverage_ = (count == 0) ? 0.0 : static_cast<double>(sum) / static_cast<double>(count);
    cacheValid_ = true;
    return cachedAverage_;
}

std::string Student::getBestSubject() const {
    if (grades_.empty()) {
        return "Нет оценок";
    }
    std::string bestSubj;
    double bestAvg = -1.0;

    for (const auto& pair : grades_) {
        if (pair.second.empty()) continue;
        long long sum = 0;
        for (int g : pair.second) sum += g;
        double avg = static_cast<double>(sum) / static_cast<double>(pair.second.size());
        if (avg > bestAvg) {
            bestAvg = avg;
            bestSubj = pair.first;
        }
    }
    return bestSubj;
}

StudentGroup::StudentGroup(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("Название группы не может быть пустым.");
    }
    name_ = name;
}

const std::string& StudentGroup::getName() const { return name_; }

bool StudentGroup::contains(const std::shared_ptr<Student>& student) const {
    return std::find(students_.begin(), students_.end(), student) != students_.end();
}

std::size_t StudentGroup::getStudentCount() const {
    return students_.size();
}

double StudentGroup::getAverageGrade() const {
    long long totalSum = 0;
    std::size_t totalCount = 0;

    for (const auto& st : students_) {
        for (const auto& pair : st->getGrades()) {
            for (int g : pair.second) {
                totalSum += g;
                ++totalCount;
            }
        }
    }
    return (totalCount == 0) ? 0.0 : static_cast<double>(totalSum) / static_cast<double>(totalCount);
}

void StudentGroup::addStudent(const std::shared_ptr<Student>& student) {
    if (!student) {
        throw std::invalid_argument("Нельзя добавить пустой указатель на студента.");
    }
    if (!contains(student)) {
        students_.push_back(student);
    }
}

void StudentGroup::removeStudent(const std::shared_ptr<Student>& student) {
    auto it = std::find(students_.begin(), students_.end(), student);
    if (it != students_.end()) {
        students_.erase(it);
    }
}

void StudentGroup::addGrade(const std::shared_ptr<Student>& student, const std::string& subject, int value) {
    if (!student || !contains(student)) {
        throw std::logic_error("Указанный студент не состоит в данной группе.");
    }
    student->addGrade(subject, value);
}

void run_task3_tests() {
    std::cout << "\n=== ЗАДАНИЕ 3: Тесты класса StudentGroup и Student ===\n";

    StudentGroup group("ИВТ-21");
    auto s1 = std::make_shared<Student>("Петров Пётр");
    auto s2 = std::make_shared<Student>("Сидорова Анна");
    auto outsider = std::make_shared<Student>("Чужой Студент");

    group.addStudent(s1);
    group.addStudent(s2);

    // Тест 1: Средний балл студента и лучший предмет
    group.addGrade(s1, "Математика", 4);
    group.addGrade(s1, "Математика", 5);
    group.addGrade(s1, "Физика", 3);
    assert(approx_equal(s1->getAverageGrade(), 4.0));
    assert(s1->getBestSubject() == "Математика");
    std::cout << "[OK] Тест 1: Средний балл " << s1->getFullName() << " = "
        << s1->getAverageGrade() << ", лучший предмет: " << s1->getBestSubject() << "\n";

    // Тест 2: Средний балл группы
    group.addGrade(s2, "Математика", 5);
    group.addGrade(s2, "Информатика", 5);
    assert(approx_equal(group.getAverageGrade(), 4.4));
    std::cout << "[OK] Тест 2: Средний балл группы " << group.getName() << " = " << group.getAverageGrade() << "\n";

    // Тест 3: Добавление оценки не тому студенту -> исключение
    bool caughtOutsider = false;
    try {
        group.addGrade(outsider, "Математика", 5);
    }
    catch (const std::logic_error& e) {
        caughtOutsider = true;
        std::cout << "[OK] Тест 3: Исключение при добавлении оценки не тому студенту -> " << e.what() << "\n";
    }
    assert(caughtOutsider);

    // Тест 4: Удаление студента меняет studentCount и averageGrade группы
    group.removeStudent(s1);
    assert(group.getStudentCount() == 1);
    assert(approx_equal(group.getAverageGrade(), 5.0));
    std::cout << "[OK] Тест 4: После удаления студента: studentCount = " << group.getStudentCount()
        << ", новый averageGrade группы = " << group.getAverageGrade() << "\n";
}
