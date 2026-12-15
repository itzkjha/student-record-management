#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#include "StudentRecord.h"
#include <cstddef>
#include <iosfwd>
#include <optional>
#include <string>

class StudentList {
public:
    enum class Result { Success, DuplicateId, NotFound, InvalidRecord };
    StudentList() = default;
    ~StudentList();
    StudentList(const StudentList&) = delete;
    StudentList& operator=(const StudentList&) = delete;
    StudentList(StudentList&&) = delete;
    StudentList& operator=(StudentList&&) = delete;

    Result add(const StudentRecord& record);
    std::optional<StudentRecord> find(int id) const;
    Result update(int id, const std::string& name, double gpa);
    bool remove(int id);
    void sortById();
    void display(std::ostream& out) const;
    void clear() noexcept;
    std::size_t size() const noexcept { return size_; }
    bool validateIntegrity() const noexcept;
private:
    // The container owns all nodes; pointers never escape its interface.
    struct Node {
        StudentRecord record;
        Node* next;
        Node* prev;
#ifdef CS305_TESTING
        inline static std::size_t liveCount = 0;
#endif
        Node(const StudentRecord& value, Node* nextNode, Node* previousNode)
            : record(value), next(nextNode), prev(previousNode) {
#ifdef CS305_TESTING
            ++liveCount;
#endif
        }
        ~Node() {
#ifdef CS305_TESTING
            --liveCount;
#endif
        }
    };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
    Node* findNode(int id) const noexcept;
    void check() const noexcept;
#ifdef CS305_TESTING
    friend struct StudentListTestAccess;
#endif
};

#endif
