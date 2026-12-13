#pragma once

#include "call_trace.h"
#include "ranking.h"
#include "record.h"

#include <iosfwd>
#include <vector>

double calculateStage05Priority(const Record& record, CallTrace& trace);
void calculateScores(std::vector<RankingEntry>& entries, CallTrace& trace);
std::vector<RankingEntry> buildRanking(const std::vector<Record>& records,
                                       CallTrace& trace);
void showRanking(const std::vector<Record>& records, std::ostream& out,
                 CallTrace& trace, bool showTable = true);
void showAllRecords(const std::vector<Record>& records, std::ostream& out);
void runCallStackDemo(const std::vector<Record>& records, std::ostream& out);
