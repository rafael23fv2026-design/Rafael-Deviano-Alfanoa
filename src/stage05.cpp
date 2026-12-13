#include "stage05.h"

#include <iomanip>
#include <sstream>
#include <string>

namespace {

double riskCategoryScore(const std::string& category) {
    if (category == "Sangat Rendah") {
        return 0.0;
    }
    if (category == "Rendah") {
        return 25.0;
    }
    if (category == "Sedang") {
        return 50.0;
    }
    if (category == "Tinggi") {
        return 75.0;
    }
    if (category == "Sangat Tinggi") {
        return 100.0;
    }
    return 0.0;
}

} // namespace

double calculateStage05Priority(const Record& record, CallTrace& trace) {
    TraceScope scope(trace, "calculateStage05Priority");
    return riskCategoryScore(record.riskCategory);
}

void calculateScores(std::vector<RankingEntry>& entries, CallTrace& trace) {
    TraceScope scope(trace, "calculateScores");
    for (RankingEntry& entry : entries) {
        entry.priorityScore = calculateStage05Priority(entry.record, trace);
    }
}

std::vector<RankingEntry> buildRanking(const std::vector<Record>& records,
                                       CallTrace& trace) {
    TraceScope scope(trace, "buildRanking");
    std::vector<RankingEntry> entries;
    for (const Record& record : records) {
        if (record.status == RecordStatus::Valid) {
            RankingEntry entry;
            entry.record = record;
            entries.push_back(entry);
        }
    }

    calculateScores(entries, trace);
    selectionSortRanking(entries);
    return entries;
}

void showRanking(const std::vector<Record>& records, std::ostream& out,
                 CallTrace& trace, bool showTable) {
    TraceScope scope(trace, "showRanking");
    const std::vector<RankingEntry> ranking = buildRanking(records, trace);

    if (!showTable) {
        return;
    }

    out << "\n=== Ranking Tahap 05 (prioritas sementara) ===\n";
    out << "Urutan: skor prioritas menurun, lalu ID menaik.\n";
    out << "Skor prioritas memakai rubrik kategori risiko; M1/M2/S final "
           "belum dihitung.\n\n";

    if (ranking.empty()) {
        out << "Tidak ada record VALID yang dapat diranking.\n";
    } else {
        out << std::left << std::setw(4) << "No" << std::setw(9) << "ID"
            << std::setw(13) << "Lokasi" << std::setw(15) << "Risiko"
            << std::setw(14) << "Prioritas" << '\n';
        out << std::string(55, '-') << '\n';

        for (std::size_t i = 0; i < ranking.size(); ++i) {
            const RankingEntry& entry = ranking[i];
            out << std::left << std::setw(4) << (i + 1) << std::setw(9)
                << entry.record.id << std::setw(13) << entry.record.location
                << std::setw(15) << entry.record.riskCategory;
            out << std::fixed << std::setprecision(2) << std::setw(14)
                << entry.priorityScore << '\n';
        }
    }

    bool hasExcluded = false;
    for (const Record& record : records) {
        if (record.status == RecordStatus::Valid) {
            continue;
        }
        if (!hasExcluded) {
            out << "\nRecord tidak masuk ranking:\n";
            hasExcluded = true;
        }
        out << "- " << (record.id.empty() ? "(id kosong)" : record.id) << " | "
            << statusText(record.status) << " | " << record.statusReason
            << '\n';
    }

    out << "\nRanking hanya berlaku untuk dataset/skenario ini dan bukan "
           "perbandingan lintas kelompok.\n";
}

void showAllRecords(const std::vector<Record>& records, std::ostream& out) {
    if (records.empty()) {
        out << "Dataset kosong.\n";
        return;
    }

    out << "\n=== Semua Record ===\n";
    out << std::left << std::setw(9) << "ID" << std::setw(13) << "Lokasi"
        << std::setw(9) << "A" << std::setw(9) << "B" << std::setw(10)
        << "Durasi" << std::setw(15) << "Risiko" << std::setw(10) << "Rentan"
        << std::setw(18) << "Status" << '\n';
    out << std::string(93, '-') << '\n';

    for (const Record& record : records) {
        out << std::left << std::setw(9) << record.id << std::setw(13)
            << record.location;
        out << std::fixed << std::setprecision(2) << std::setw(9)
            << record.concentrationA << std::setw(9)
            << record.concentrationB << std::setw(10)
            << record.exposureDuration;
        out << std::left << std::setw(15) << record.riskCategory
            << std::setw(10) << record.vulnerableCount << std::setw(18)
            << statusText(record.status) << '\n';
        if (!record.statusReason.empty()) {
            out << "  alasan: " << record.statusReason << '\n';
        }
    }
    out << "Total record: " << records.size() << '\n';
}

void runCallStackDemo(const std::vector<Record>& records, std::ostream& out) {
    const Record* sample = nullptr;
    for (const Record& record : records) {
        if (record.status == RecordStatus::Valid) {
            sample = &record;
            break;
        }
    }

    out << "\n=== Demonstrasi Call Stack ===\n";
    if (sample == nullptr) {
        out << "Tidak ada record VALID untuk demonstrasi.\n";
        return;
    }

    out << "Record contoh: " << sample->id << '\n';
    CallTrace trace;
    std::vector<Record> single;
    single.push_back(*sample);
    std::ostringstream sink;
    showRanking(single, sink, trace, false);
    trace.print(out);
    out << "Kedalaman 0 adalah showRanking; setiap fungsi turunan menambah "
           "kedalaman.\n";
    out << "Jejak berasal dari pemanggilan fungsi C++ nyata, bukan std::stack "
           "atau struktur CallStack buatan.\n";
}
