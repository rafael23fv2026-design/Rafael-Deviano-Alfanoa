#include "candidate_list.h"

#include "data_rules.h"

#include <cmath>
#include <utility>

CandidateList::~CandidateList() {
    clear();
}

CandidateList::CandidateList(const CandidateList& other) {
    for (const Node* node = other.head_; node != nullptr; node = node->next) {
        appendUnchecked(node->data);
    }
}

CandidateList& CandidateList::operator=(const CandidateList& other) {
    if (this != &other) {
        CandidateList copy(other);
        swap(copy);
    }
    return *this;
}

CandidateList::CandidateList(CandidateList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

CandidateList& CandidateList::operator=(CandidateList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

bool CandidateList::empty() const {
    return head_ == nullptr;
}

std::size_t CandidateList::size() const {
    return size_;
}

Node* CandidateList::head() {
    return head_;
}

const Node* CandidateList::head() const {
    return head_;
}

bool CandidateList::insert(const Candidate& candidate, std::string& error) {
    error.clear();
    if (candidate.id.empty()) {
        error = "ID kosong";
        return false;
    }
    if (findById(candidate.id) != nullptr) {
        error = "ID duplikat: " + candidate.id;
        return false;
    }
    appendUnchecked(candidate);
    return true;
}

Node* CandidateList::findById(const std::string& id) {
    for (Node* node = head_; node != nullptr; node = node->next) {
        if (node->data.id == id) {
            return node;
        }
    }
    return nullptr;
}

const Node* CandidateList::findById(const std::string& id) const {
    for (const Node* node = head_; node != nullptr; node = node->next) {
        if (node->data.id == id) {
            return node;
        }
    }
    return nullptr;
}

bool CandidateList::updateById(const std::string& oldId,
                               const Candidate& updated, std::string& error) {
    error.clear();
    Node* node = findById(oldId);
    if (node == nullptr) {
        error = "ID tidak ditemukan: " + oldId;
        return false;
    }
    if (updated.id.empty()) {
        error = "ID kosong";
        return false;
    }
    if (updated.id != oldId && findById(updated.id) != nullptr) {
        error = "ID duplikat: " + updated.id;
        return false;
    }
    node->data = updated;
    return true;
}

bool CandidateList::removeById(const std::string& id, std::string& position,
                               std::string& error) {
    position.clear();
    error.clear();
    Node* previous = nullptr;
    Node* current = head_;
    while (current != nullptr && current->data.id != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        error = "ID tidak ditemukan: " + id;
        return false;
    }

    if (previous == nullptr && current == tail_) {
        position = "awal (sekaligus akhir)";
    } else if (previous == nullptr) {
        position = "awal";
    } else if (current == tail_) {
        position = "akhir";
    } else {
        position = "tengah";
    }

    if (previous == nullptr) {
        head_ = current->next;
    } else {
        previous->next = current->next;
    }
    if (current == tail_) {
        tail_ = previous;
    }
    delete current;
    --size_;
    return true;
}

void CandidateList::clear() {
    Node* node = head_;
    while (node != nullptr) {
        Node* next = node->next;
        delete node;
        node = next;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

void CandidateList::traverse(
    const std::function<void(const Candidate&)>& visit) const {
    for (const Node* node = head_; node != nullptr; node = node->next) {
        visit(node->data);
    }
}

void CandidateList::loadFromRecords(const std::vector<Record>& records) {
    clear();
    for (const Record& record : records) {
        appendUnchecked(candidateFromRecord(record));
    }
}

std::vector<Record> CandidateList::toRecords() const {
    std::vector<Record> records;
    records.reserve(size_);
    for (const Node* node = head_; node != nullptr; node = node->next) {
        records.push_back(recordFromCandidate(node->data));
    }
    return records;
}

std::size_t CandidateList::countValid() const {
    std::size_t valid = 0;
    for (const Node* node = head_; node != nullptr; node = node->next) {
        if (node->data.status == RecordStatus::Valid) {
            ++valid;
        }
    }
    return valid;
}

void CandidateList::appendUnchecked(const Candidate& candidate) {
    Node* node = new Node;
    node->data = candidate;
    node->next = nullptr;
    if (tail_ == nullptr) {
        head_ = node;
    } else {
        tail_->next = node;
    }
    tail_ = node;
    ++size_;
}

void CandidateList::swap(CandidateList& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
}

Candidate candidateFromRecord(const Record& record) {
    Candidate candidate;
    candidate.id = record.id;
    candidate.location = record.location;
    candidate.concentrationA = record.concentrationA;
    candidate.concentrationB = record.concentrationB;
    candidate.exposureDuration = record.exposureDuration;
    candidate.riskCategory = record.riskCategory;
    candidate.vulnerableCount = record.vulnerableCount;
    candidate.dataOrigin = record.dataOrigin;
    candidate.seed = record.seed;
    candidate.status = record.status;
    candidate.statusReason = record.statusReason;
    return candidate;
}

Record recordFromCandidate(const Candidate& candidate) {
    Record record;
    record.id = candidate.id;
    record.location = candidate.location;
    record.concentrationA = candidate.concentrationA;
    record.concentrationB = candidate.concentrationB;
    record.exposureDuration = candidate.exposureDuration;
    record.riskCategory = candidate.riskCategory;
    record.vulnerableCount = candidate.vulnerableCount;
    record.dataOrigin = candidate.dataOrigin;
    record.seed = candidate.seed;
    record.status = candidate.status;
    record.statusReason = candidate.statusReason;
    return record;
}

std::string validateCandidate(const Candidate& candidate) {
    std::string reasons;
    auto addReason = [&](const std::string& reason) {
        if (!reasons.empty()) {
            reasons += "; ";
        }
        reasons += reason;
    };

    if (candidate.id.empty()) {
        addReason("id kosong");
    }
    if (candidate.location.empty()) {
        addReason("lokasi kosong");
    } else if (!data_rules::isValidLocation(candidate.location)) {
        addReason("lokasi tidak dikenal");
    }

    auto checkDouble = [&](double value, const char* name, double minimum,
                           double maximum) {
        if (!std::isfinite(value) || value < minimum || value > maximum) {
            addReason(std::string(name) + " di luar rentang");
        }
    };
    checkDouble(candidate.concentrationA, "konsentrasi_A",
                data_rules::kMinConcentrationA,
                data_rules::kMaxConcentrationA);
    checkDouble(candidate.concentrationB, "konsentrasi_B",
                data_rules::kMinConcentrationB,
                data_rules::kMaxConcentrationB);
    checkDouble(candidate.exposureDuration, "durasi_paparan",
                data_rules::kMinExposureDuration,
                data_rules::kMaxExposureDuration);

    if (candidate.riskCategory.empty()) {
        addReason("kategori_risiko kosong");
    } else if (!data_rules::isValidRiskCategory(candidate.riskCategory)) {
        addReason("kategori_risiko tidak dikenal");
    }
    if (candidate.vulnerableCount < data_rules::kMinVulnerableCount ||
        candidate.vulnerableCount > data_rules::kMaxVulnerableCount) {
        addReason("kelompok_rentan di luar rentang");
    }
    if (candidate.dataOrigin.empty()) {
        addReason("data_origin kosong");
    } else if (!data_rules::isValidDataOrigin(candidate.dataOrigin)) {
        addReason("data_origin bukan SYNTHETIC");
    }
    if (candidate.seed < data_rules::kMinSeed ||
        candidate.seed > data_rules::kMaxSeed) {
        addReason("seed di luar rentang");
    }
    return reasons;
}
