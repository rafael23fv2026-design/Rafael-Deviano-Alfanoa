const fs = require("fs");
const path = require("path");
const k14 = require("../web/app.js");

const datasetPath = process.argv[2] || path.join(__dirname, "..", "web", "dataset_synthetic.csv");
const csv = fs.readFileSync(datasetPath, "utf8");
const parsed = k14.parseDataset(csv);
if (!parsed.ok) {
  console.error("dataset_ok=0");
  for (const error of parsed.errors) {
    console.error(`error=${error}`);
  }
  process.exit(1);
}

const valid = parsed.records.filter((record) => record.status === "VALID").length;
const found = k14.linearSearchById(parsed.records, "K14-011");
const missing = k14.linearSearchById(parsed.records, "K14-999");
const industri = k14.linearSearchByLocation(parsed.records, "industri");
const taman = k14.linearSearchByLocation(parsed.records, "TAMAN");
const ranking = k14.selectionSortRanking(parsed.records).entries;

function indexOf(id) {
  for (let i = 0; i < ranking.length; i += 1) {
    if (ranking[i].id === id) {
      return i;
    }
  }
  return ranking.length;
}

function priority(id) {
  for (const record of ranking) {
    if (record.id === id) {
      return k14.priorityScore(record);
    }
  }
  return -1;
}

console.log(`dataset_records=${parsed.records.length}`);
console.log(`dataset_valid=${valid}`);
console.log(`search_K14-011_found=${found.found ? 1 : 0} comparisons=${found.comparisons}`);
console.log(`search_K14-999_found=${missing.found ? 1 : 0} comparisons=${missing.comparisons}`);
console.log(`location_industri=${industri.matches.length} comparisons=${industri.comparisons}`);
console.log(`location_TAMAN=${taman.matches.length} comparisons=${taman.comparisons}`);
console.log(`priority_K14-004=${k14.formatScore(priority("K14-004"))}`);
console.log(`priority_K14-011=${k14.formatScore(priority("K14-011"))}`);
console.log(`ranking_count=${ranking.length}`);
console.log(`ranking_first=${ranking.length ? ranking[0].id : "(empty)"}`);
console.log(`ranking_last=${ranking.length ? ranking[ranking.length - 1].id : "(empty)"}`);
console.log(`tie_K14-001_before_K14-005=${indexOf("K14-001") < indexOf("K14-005") ? 1 : 0}`);

const missingDuration = k14.classifyRaw({
  id: "K14-901", location: "Jalan", a: "100.00", b: "50.00",
  duration: "", risk: "Sedang", vulnerable: "100",
}, new Set());
const outOfRange = k14.classifyRaw({
  id: "K14-902", location: "Jalan", a: "600.00", b: "50.00",
  duration: "10.00", risk: "Sedang", vulnerable: "100",
}, new Set());
const duplicateCsv = [
  k14.HEADER,
  "K14-903,Jalan,100.00,50.00,10.00,Sedang,100,SYNTHETIC,42",
  "K14-903,Taman,100.00,50.00,10.00,Rendah,100,SYNTHETIC,42",
].join("\n");
const duplicate = k14.parseDataset(duplicateCsv);
let duplicateInvalid = 0;
for (const record of duplicate.records) {
  if (record.id === "K14-903" && record.status === "INVALID") {
    duplicateInvalid += 1;
  }
}

console.log(`status_missing_duration=${missingDuration.status}`);
console.log(`status_out_of_range=${outOfRange.status}`);
console.log(`duplicate_invalid_count=${duplicateInvalid}`);
