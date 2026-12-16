#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <vector>
#include <iostream>

class Person {
private:
    std::string name;
    std::string surname;
    std::vector<int> homeworks;
    int exam;
    double finalAvg;
    double finalMed;

public:
    // Constructors and Destructor (Rule of Five)
    Person();
    Person(std::string n, std::string s, std::vector<int> hw, int ex);

    // Copy operations
    Person(const Person& other);
    Person& operator=(const Person& other);

    // Move operations
    Person(Person&& other) noexcept = default;
    Person& operator=(Person&& other) noexcept = default;

    // Destructor
    ~Person();

    // Calculation Method
    void calculateGrades();

    // Getters
    std::string getName() const;
    std::string getSurname() const;
    double getFinalAvg() const;
    double getFinalMed() const;

    // Friend stream operator for I/O
    friend std::ostream& operator<<(std::ostream& os, const Person& p);
};

#endif
