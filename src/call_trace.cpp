#include "call_trace.h"

#include <ostream>
#include <utility>

void CallTrace::clear() {
    entries_.clear();
    depth_ = 0;
}

void CallTrace::record(const std::string& function, int depth, bool entering) {
    entries_.push_back(TraceEntry{depth, function, entering});
}

const std::vector<TraceEntry>& CallTrace::entries() const {
    return entries_;
}

int CallTrace::depth() const {
    return depth_;
}

void CallTrace::print(std::ostream& out) const {
    for (const TraceEntry& entry : entries_) {
        out << (entry.entering ? "[enter] " : "[exit ] ")
            << entry.function << " (depth " << entry.depth << ")\n";
    }
}

TraceScope::TraceScope(CallTrace& trace, std::string function)
    : trace_(trace), function_(std::move(function)), depth_(trace_.depth_) {
    trace_.record(function_, depth_, true);
    ++trace_.depth_;
}

TraceScope::~TraceScope() {
    --trace_.depth_;
    trace_.record(function_, depth_, false);
}
