#pragma once

#include "record.h"

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

struct Candidate {
    std::string id;
    std::string location;
    double concentrationA = 0.0;
    double concentrationB = 0.0;
    double exposureDuration = 0.0;
    std::string riskCategory;
    int vulnerableCount = 0;
    std::string dataOrigin;
    int seed = 0;
    RecordStatus status = RecordStatus::DataIncomplete;
    std::string statusReason;
};

struct Node {
    Candidate data;
    Node* next = nullptr;
};

class CandidateList {
public:
    CandidateList() = default;
    ~CandidateList();
    CandidateList(const CandidateList& other);
    CandidateList& operator=(const CandidateList& other);
    CandidateList(CandidateList&& other) noexcept;
    CandidateList& operator=(CandidateList&& other) noexcept;

    bool empty() const;
    std::size_t size() const;
    Node* head();
    const Node* head() const;

    bool insert(const Candidate& candidate, std::string& error);
    Node* findById(const std::string& id);
    const Node* findById(const std::string& id) const;
    bool updateById(const std::string& oldId, const Candidate& updated,
                    std::string& error);
    bool removeById(const std::string& id, std::string& position,
                    std::string& error);
    void clear();

    void traverse(const std::function<void(const Candidate&)>& visit) const;
    void loadFromRecords(const std::vector<Record>& records);
    std::vector<Record> toRecords() const;
    std::size_t countValid() const;

private:
    void appendUnchecked(const Candidate& candidate);
    void swap(CandidateList& other) noexcept;

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};

Candidate candidateFromRecord(const Record& record);
Record recordFromCandidate(const Candidate& candidate);
std::string validateCandidate(const Candidate& candidate);
