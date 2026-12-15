#include "Input.h"
#include "StudentList.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <new>

namespace {
bool operate(int choice, StudentList& students) {
    if (choice == 2) { students.display(std::cout); return true; }
    if (choice == 6) {
        students.sortById();
        std::cout << "Records sorted by ID.\n";
        students.display(std::cout);
        return true;
    }
    const auto id = Input::readInteger(std::cin, std::cout, "Student ID: ",
                                      1, std::numeric_limits<int>::max());
    if (!id) return false;
    if (choice == 1) {
        if (students.find(*id)) { std::cout << "Duplicate ID. Record not added.\n"; return true; }
        const auto name = Input::readName(std::cin, std::cout);
        if (!name) return false;
        const auto gpa = Input::readGpa(std::cin, std::cout);
        if (!gpa) return false;
        const auto result = students.add({*id, *name, *gpa});
        if (result == StudentList::Result::Success) std::cout << "Student added.\n";
        else std::cout << "Record rejected; nothing changed.\n";
    } else if (choice == 3) {
        const auto record = students.find(*id);
        if (record) std::cout << record->id << " | " << record->name << " | "
                              << std::fixed << std::setprecision(2) << record->gpa << '\n';
        else std::cout << "Student not found.\n";
    } else if (choice == 4) {
        if (!students.find(*id)) { std::cout << "Student not found.\n"; return true; }
        const auto name = Input::readName(std::cin, std::cout);
        if (!name) return false;
        const auto gpa = Input::readGpa(std::cin, std::cout);
        if (!gpa) return false;
        const auto result = students.update(*id, *name, *gpa);
        std::cout << (result == StudentList::Result::Success
            ? "Student updated; ID unchanged.\n" : "Record rejected; nothing changed.\n");
    } else if (choice == 5) {
        std::cout << (students.remove(*id) ? "Student deleted.\n" : "Student not found.\n");
    }
    return true;
}
}

int main() {
    StudentList students;
    std::cout << "Student Record Management System - Doubly Linked List\n"
                 "Records are kept for this session only.\n";
    while (true) {
        try {
            std::cout << "\n1 Add student       2 Display students\n"
                         "3 Search by ID      4 Update name and GPA\n"
                         "5 Delete by ID      6 Sort by ID and display\n"
                         "0 Exit\n";
            const auto choice = Input::readInteger(std::cin, std::cout, "Choice: ", 0, 6);
            if (!choice) {
                std::cout << "\nEnd of input. Pending operation cancelled.\n";
                break;
            }
            if (*choice == 0) break;
            if (!operate(*choice, students)) {
                std::cout << "\nEnd of input. Pending operation cancelled.\n";
                break;
            }
        } catch (const std::bad_alloc&) {
            std::cerr << "Not enough memory. Operation cancelled; records unchanged.\n";
        }
    }
    std::cout << "Goodbye. Session records are not saved.\n";
    return 0; // Automatic StudentList destruction releases all nodes.
}
