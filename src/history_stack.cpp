#include "history_stack.h"

bool HistoryStack::push(const HistoryEntry& entry) {
    if (isFull()) {
        return false;
    }
    ++top_;
    data_[top_] = entry;
    return true;
}

bool HistoryStack::pop(HistoryEntry& out) {
    if (isEmpty()) {
        return false;
    }
    out = data_[top_];
    --top_;
    return true;
}

bool HistoryStack::peek(HistoryEntry& out) const {
    if (isEmpty()) {
        return false;
    }
    out = data_[top_];
    return true;
}

bool HistoryStack::isEmpty() const {
    return top_ < 0;
}

bool HistoryStack::isFull() const {
    return top_ + 1 >= kCapacity;
}

int HistoryStack::size() const {
    return top_ + 1;
}

int HistoryStack::capacity() const {
    return kCapacity;
}

void HistoryStack::clear() {
    top_ = -1;
}

const HistoryEntry& HistoryStack::at(int indexFromTop) const {
    return data_[top_ - indexFromTop];
}
