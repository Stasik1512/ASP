#ifndef STUDENT_GROUP_HPP
#define STUDENT_GROUP_HPP

#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

class Student {
private:
    std::string fullName_;
    std::map<std::string, std::vector<int>> grades_;

    // Кэш с инвалидацией при изменении оценок
    mutable bool cacheValid_ = false;
    mutable double cachedAverage_ = 0.0;

public:
    explicit Student(const std::string& fullName);

    const std::string& getFullName() const;
    const std::map<std::string, std::vector<int>>& getGrades() const;

    void addGrade(const std::string& subject, int value);

    // Вычисляемые свойства (только чтение)
    double getAverageGrade() const;
    std::string getBestSubject() const;
};

class StudentGroup {
private:
    std::string name_;
    std::vector<std::shared_ptr<Student>> students_;

    bool contains(const std::shared_ptr<Student>& student) const;

public:
    explicit StudentGroup(const std::string& name);

    const std::string& getName() const;

    // Вычисляемые свойства (только чтение)
    std::size_t getStudentCount() const;
    double getAverageGrade() const;

    void addStudent(const std::shared_ptr<Student>& student);
    void removeStudent(const std::shared_ptr<Student>& student);
    void addGrade(const std::shared_ptr<Student>& student, const std::string& subject, int value);
};

// Запуск 4 обязательных тестов для Задания 3
void run_task3_tests();

#endif // STUDENT_GROUP_HPP
