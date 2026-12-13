#pragma once

#include "record.h"

#include <string>
#include <vector>

struct HistoryEntry {
    std::string label;
    bool hasSnapshot = false;
    std::vector<Record> snapshot;
};

class HistoryStack {
public:
    static constexpr int kCapacity = 100;

    bool push(const HistoryEntry& entry);
    bool pop(HistoryEntry& out);
    bool peek(HistoryEntry& out) const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    int capacity() const;
    void clear();
    const HistoryEntry& at(int indexFromTop) const;

private:
    HistoryEntry data_[kCapacity];
    int top_ = -1;
};
