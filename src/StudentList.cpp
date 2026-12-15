#include "StudentList.h"
#include "Input.h"

#include <cassert>
#include <iomanip>
#include <ostream>

// Pointer operations adapted from Lab 2; ID comparisons follow Lab 6 linear search.
StudentList::~StudentList() { clear(); }

StudentList::Node* StudentList::findNode(int id) const noexcept {
    for (Node* node = head_; node; node = node->next)
        if (node->record.id == id) return node;
    return nullptr;
}
std::optional<StudentRecord> StudentList::find(int id) const {
    const Node* node = findNode(id);
    if (!node) return std::nullopt;
    return node->record;
}

StudentList::Result StudentList::add(const StudentRecord& record) {
    if (record.id <= 0 || !Input::validName(record.name) || !Input::validGpa(record.gpa))
        return Result::InvalidRecord;
    if (findNode(record.id)) return Result::DuplicateId;
    // Construction can throw; do not change the list until it succeeds.
    Node* node = new Node(record, nullptr, tail_);
    if (tail_) tail_->next = node;
    else head_ = node;
    tail_ = node;
    ++size_;
    check();
    return Result::Success;
}

StudentList::Result StudentList::update(int id, const std::string& name, double gpa) {
    Node* node = findNode(id);
    if (!node) return Result::NotFound;
    if (!Input::validName(name) || !Input::validGpa(gpa)) return Result::InvalidRecord;
    // Prepare a copy before the no-throw commit so an allocation failure is atomic.
    std::string replacement(name);
    node->record.name.swap(replacement);
    node->record.gpa = gpa;
    check();
    return Result::Success;
}

bool StudentList::remove(int id) {
    Node* node = findNode(id);
    if (!node) return false;
    if (node->prev) node->prev->next = node->next;
    else head_ = node->next;
    if (node->next) node->next->prev = node->prev;
    else tail_ = node->prev;
    delete node;
    --size_;
    check();
    return true;
}
void StudentList::sortById() {
    // Lab 7 insertion sort adapted to relink whole nodes instead of shifting values.
    Node* current = head_ ? head_->next : nullptr;
    while (current) {
        Node* nextUnsorted = current->next;
        Node* position = current->prev;
        while (position && position->record.id > current->record.id)
            position = position->prev;
        if (position != current->prev) {
            // current is not the head, so its old predecessor always exists.
            current->prev->next = current->next;
            if (current->next) current->next->prev = current->prev;
            else tail_ = current->prev;
            if (!position) {
                current->prev = nullptr;
                current->next = head_;
                head_->prev = current;
                head_ = current;
            } else {
                current->prev = position;
                current->next = position->next;
                if (position->next) position->next->prev = current;
                else tail_ = current;
                position->next = current;
            }
        }
        current = nextUnsorted;
    }
    check();
}

void StudentList::display(std::ostream& out) const {
    if (!head_) { out << "No student records.\n"; return; }
    const auto oldFlags = out.flags();
    const auto oldPrecision = out.precision();
    out << "ID | Name | GPA\n" << std::fixed << std::setprecision(2);
    for (const Node* node = head_; node; node = node->next)
        out << node->record.id << " | " << node->record.name << " | " << node->record.gpa << '\n';
    out << "Total records: " << size_ << '\n';
    out.flags(oldFlags);
    out.precision(oldPrecision);
}

void StudentList::clear() noexcept {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
    check();
}
bool StudentList::validateIntegrity() const noexcept {
    if (!head_ || !tail_) return !head_ && !tail_ && size_ == 0;
    if (size_ == 0 || head_->prev || tail_->next) return false;
    std::size_t count = 0;
    const Node* previous = nullptr;
    for (const Node* node = head_; node; node = node->next) {
        if (++count > size_ || node->prev != previous) return false;
        previous = node;
    }
    if (count != size_ || previous != tail_) return false;
    count = 0;
    const Node* next = nullptr;
    for (const Node* node = tail_; node; node = node->prev) {
        if (++count > size_ || node->next != next) return false;
        next = node;
    }
    return count == size_ && next == head_;
}

void StudentList::check() const noexcept {
    assert(validateIntegrity());
}
