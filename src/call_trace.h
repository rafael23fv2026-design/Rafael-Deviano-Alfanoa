#pragma once

#include <iosfwd>
#include <string>
#include <vector>

struct TraceEntry {
    int depth = 0;
    std::string function;
    bool entering = true;
};

class CallTrace {
public:
    void clear();
    void record(const std::string& function, int depth, bool entering);
    const std::vector<TraceEntry>& entries() const;
    int depth() const;
    void print(std::ostream& out) const;

private:
    friend class TraceScope;

    std::vector<TraceEntry> entries_;
    int depth_ = 0;
};

class TraceScope {
public:
    TraceScope(CallTrace& trace, std::string function);
    ~TraceScope();

    TraceScope(const TraceScope&) = delete;
    TraceScope& operator=(const TraceScope&) = delete;

private:
    CallTrace& trace_;
    std::string function_;
    int depth_ = 0;
};
