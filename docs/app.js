const HEADER = "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,kategori_risiko,kelompok_rentan,data_origin,seed";
const LOCATIONS = ["Jalan", "Industri", "Permukiman", "Taman"];
const RISK_SCORES = new Map([
  ["Sangat Rendah", 0],
  ["Rendah", 25],
  ["Sedang", 50],
  ["Tinggi", 75],
  ["Sangat Tinggi", 100],
]);
const RANGES = {
  a: [0, 500],
  b: [0, 300],
  duration: [0, 24],
  vulnerable: [0, 1000],
};

function trim(value) {
  return String(value == null ? "" : value).trim();
}

function parseCsvLine(line) {
  const fields = [];
  let current = "";
  let quoted = false;
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (quoted) {
      if (ch === '"') {
        if (line[i + 1] === '"') {
          current += '"';
          i += 1;
        } else {
          quoted = false;
        }
      } else {
        current += ch;
      }
    } else if (ch === '"') {
      quoted = true;
    } else if (ch === ",") {
      fields.push(current);
      current = "";
    } else {
      current += ch;
    }
  }
  fields.push(current);
  return fields;
}

function parseNumber(raw) {
  const text = trim(raw);
  if (text === "") {
    return { state: "missing" };
  }
  const value = Number(text);
  if (!Number.isFinite(value)) {
    return { state: "invalid" };
  }
  return { state: "ok", value };
}

function parseInteger(raw) {
  const text = trim(raw);
  if (text === "") {
    return { state: "missing" };
  }
  if (!/^-?\d+$/.test(text)) {
    return { state: "invalid" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return { state: "invalid" };
  }
  return { state: "ok", value };
}

function inRange(value, key) {
  const [minimum, maximum] = RANGES[key];
  return value >= minimum && value <= maximum;
}

function classifyRaw(raw, duplicateIds) {
  const reasons = [];
  let incomplete = false;
  let invalid = false;

  const id = trim(raw.id);
  if (id === "") {
    incomplete = true;
    reasons.push("ID kosong");
  } else if (duplicateIds && duplicateIds.has(id)) {
    invalid = true;
    reasons.push("ID duplikat");
  }

  const location = trim(raw.location);
  if (location === "") {
    incomplete = true;
    reasons.push("lokasi kosong");
  } else if (!LOCATIONS.includes(location)) {
    invalid = true;
    reasons.push("lokasi tidak dikenal");
  }

  const a = parseNumber(raw.a);
  if (a.state === "missing") {
    incomplete = true;
    reasons.push("konsentrasi A kosong");
  } else if (a.state === "invalid" || !inRange(a.value, "a")) {
    invalid = true;
    reasons.push("konsentrasi A tidak valid/di luar rentang");
  }

  const b = parseNumber(raw.b);
  if (b.state === "missing") {
    incomplete = true;
    reasons.push("konsentrasi B kosong");
  } else if (b.state === "invalid" || !inRange(b.value, "b")) {
    invalid = true;
    reasons.push("konsentrasi B tidak valid/di luar rentang");
  }

  const duration = parseNumber(raw.duration);
  if (duration.state === "missing") {
    incomplete = true;
    reasons.push("durasi kosong");
  } else if (duration.state === "invalid" || !inRange(duration.value, "duration")) {
    invalid = true;
    reasons.push("durasi tidak valid/di luar rentang");
  }

  const risk = trim(raw.risk);
  if (risk === "") {
    incomplete = true;
    reasons.push("kategori risiko kosong");
  } else if (!RISK_SCORES.has(risk)) {
    invalid = true;
    reasons.push("kategori risiko tidak dikenal");
  }

  const vulnerable = parseInteger(raw.vulnerable);
  if (vulnerable.state === "missing") {
    incomplete = true;
    reasons.push("kelompok rentan kosong");
  } else if (vulnerable.state === "invalid" ||
             !inRange(vulnerable.value, "vulnerable")) {
    invalid = true;
    reasons.push("kelompok rentan tidak valid/di luar rentang");
  }

  const status = invalid ? "INVALID" : incomplete ? "DATA_INCOMPLETE" : "VALID";
  return {
    status,
    reason: reasons.length > 0 ? reasons.join("; ") : "",
    values: {
      id,
      location,
      a: a.state === "ok" ? a.value : null,
      b: b.state === "ok" ? b.value : null,
      duration: duration.state === "ok" ? duration.value : null,
      risk,
      vulnerable: vulnerable.state === "ok" ? vulnerable.value : null,
    },
  };
}

function parseDataset(csvText) {
  const lines = String(csvText).split(/\r?\n/);
  if (lines.length === 0 || trim(lines[0]) === "") {
    return { ok: false, records: [], errors: ["File kosong"] };
  }
  if (trim(lines[0]) !== HEADER) {
    return { ok: false, records: [], errors: ["Header tidak sesuai"] };
  }

  const rawRecords = [];
  const errors = [];
  for (let i = 1; i < lines.length; i += 1) {
    if (trim(lines[i]) === "") {
      continue;
    }
    const fields = parseCsvLine(lines[i]).map(trim);
    if (fields.length !== 9) {
      errors.push(`Baris ${i + 1}: jumlah field ${fields.length}, seharusnya 9`);
      continue;
    }
    rawRecords.push({
      id: fields[0],
      location: fields[1],
      a: fields[2],
      b: fields[3],
      duration: fields[4],
      risk: fields[5],
      vulnerable: fields[6],
      dataOrigin: fields[7],
      seed: fields[8],
    });
  }

  const counts = new Map();
  for (const raw of rawRecords) {
    const id = trim(raw.id);
    counts.set(id, (counts.get(id) || 0) + 1);
  }
  const duplicateIds = new Set();
  for (const [id, count] of counts) {
    if (id !== "" && count > 1) {
      duplicateIds.add(id);
    }
  }

  const records = rawRecords.map((raw, index) => {
    const result = classifyRaw(raw, duplicateIds);
    if (trim(raw.dataOrigin) !== "SYNTHETIC") {
      result.status = "INVALID";
      result.reason = result.reason ? `${result.reason}; metadata bukan SYNTHETIC` : "metadata bukan SYNTHETIC";
    }
    if (trim(raw.seed) !== "42") {
      result.status = "INVALID";
      result.reason = result.reason ? `${result.reason}; seed bukan 42` : "seed bukan 42";
    }
    return {
      ...result.values,
      dataOrigin: trim(raw.dataOrigin),
      seed: trim(raw.seed),
      status: result.status,
      reason: result.reason,
      sourceIndex: index + 2,
    };
  });

  return { ok: errors.length === 0, records, errors };
}

function priorityScore(record) {
  if (record.status !== "VALID") {
    return null;
  }
  return RISK_SCORES.get(record.risk);
}

function isHigherPriority(left, right) {
  const leftScore = priorityScore(left);
  const rightScore = priorityScore(right);
  if (leftScore !== rightScore) {
    return leftScore > rightScore;
  }
  return left.id < right.id;
}

function selectionSortRanking(records) {
  const entries = records
    .filter((record) => record.status === "VALID")
    .map((record) => ({ ...record }));
  let comparisons = 0;
  let swaps = 0;
  for (let i = 0; i + 1 < entries.length; i += 1) {
    let best = i;
    for (let j = i + 1; j < entries.length; j += 1) {
      comparisons += 1;
      if (isHigherPriority(entries[j], entries[best])) {
        best = j;
      }
    }
    if (best !== i) {
      const temporary = entries[i];
      entries[i] = entries[best];
      entries[best] = temporary;
      swaps += 1;
    }
  }
  return { entries, comparisons, swaps };
}

function linearSearchById(records, id) {
  const target = trim(id);
  let comparisons = 0;
  for (const record of records) {
    comparisons += 1;
    if (trim(record.id) === target) {
      return { found: true, record, comparisons };
    }
  }
  return { found: false, record: null, comparisons };
}

function linearSearchByLocation(records, location) {
  const target = trim(location).toLowerCase();
  const matches = [];
  let comparisons = 0;
  for (const record of records) {
    comparisons += 1;
    if (trim(record.location).toLowerCase() === target) {
      matches.push(record);
    }
  }
  return { matches, comparisons };
}

function formatScore(value) {
  return Number(value).toFixed(2);
}

function statusClass(status) {
  if (status === "VALID") {
    return "status-valid";
  }
  if (status === "DATA_INCOMPLETE") {
    return "status-incomplete";
  }
  return "status-invalid";
}

function cell(text) {
  const td = document.createElement("td");
  td.textContent = text;
  return td;
}

function initBrowser() {
  const datasetBody = document.getElementById("dataset-body");
  const datasetSummary = document.getElementById("dataset-summary");
  const rankingBody = document.getElementById("ranking-body");
  const rankingStatus = document.getElementById("ranking-status");
  const searchIdForm = document.getElementById("search-id-form");
  const searchLocationForm = document.getElementById("search-location-form");
  const validationForm = document.getElementById("validation-form");
  const sortButton = document.getElementById("sort-button");

  let state = { records: [], errors: [] };

  function renderDataset() {
    datasetBody.replaceChildren();
    for (const record of state.records) {
      const row = document.createElement("tr");
      row.append(
        cell(record.id),
        cell(record.location || "-"),
        cell(record.a == null ? "-" : formatScore(record.a)),
        cell(record.b == null ? "-" : formatScore(record.b)),
        cell(record.duration == null ? "-" : formatScore(record.duration)),
        cell(record.risk || "-"),
        cell(record.vulnerable == null ? "-" : String(record.vulnerable)),
      );
      const statusCell = cell(record.status);
      statusCell.className = statusClass(record.status);
      if (record.reason) {
        statusCell.title = record.reason;
      }
      const score = priorityScore(record);
      row.append(statusCell, cell(score == null ? "-" : formatScore(score)));
      datasetBody.append(row);
    }
    const valid = state.records.filter((record) => record.status === "VALID").length;
    datasetSummary.textContent = `${state.records.length} record dimuat; ${valid} VALID.`;
    if (state.errors.length > 0) {
      datasetSummary.textContent += ` ${state.errors.length} error struktur.`;
    }
  }

  function renderRanking() {
    const result = selectionSortRanking(state.records);
    rankingBody.replaceChildren();
    result.entries.forEach((record, index) => {
      const row = document.createElement("tr");
      row.append(
        cell(String(index + 1)),
        cell(record.id),
        cell(record.location),
        cell(record.risk),
        cell(formatScore(priorityScore(record))),
      );
      rankingBody.append(row);
    });
    if (rankingStatus) {
      rankingStatus.textContent = `Selection Sort manual: ${result.comparisons} perbandingan, ${result.swaps} pertukaran, ${result.entries.length} record VALID.`;
    }
  }

  function showResult(element, text, kind) {
    element.textContent = text;
    element.className = `result ${kind || ""}`.trim();
  }

  searchIdForm.addEventListener("submit", (event) => {
    event.preventDefault();
    const target = document.getElementById("search-id").value;
    const result = linearSearchById(state.records, target);
    const output = document.getElementById("search-id-result");
    if (result.found) {
      showResult(output, `Ditemukan ${result.record.id} (${result.record.location}, ${result.record.risk}); ${result.comparisons} perbandingan.`, "ok");
    } else {
      showResult(output, `Tidak ditemukan; ${result.comparisons} perbandingan.`, "bad");
    }
  });

  searchLocationForm.addEventListener("submit", (event) => {
    event.preventDefault();
    const target = document.getElementById("search-location").value;
    const result = linearSearchByLocation(state.records, target);
    const output = document.getElementById("search-location-result");
    if (result.matches.length === 0) {
      showResult(output, `Tidak ada kecocokan; ${result.comparisons} perbandingan.`, "bad");
      return;
    }
    const ids = result.matches.map((record) => record.id).join(", ");
    showResult(output, `${result.matches.length} kecocokan: ${ids}; ${result.comparisons} perbandingan.`, "ok");
  });

  validationForm.addEventListener("submit", (event) => {
    event.preventDefault();
    const existingIds = new Set(state.records.map((record) => record.id));
    const candidateId = trim(document.getElementById("v-id").value);
    const duplicateIds = new Set();
    if (candidateId !== "" && existingIds.has(candidateId)) {
      duplicateIds.add(candidateId);
    }
    const result = classifyRaw({
      id: candidateId,
      location: document.getElementById("v-location").value,
      a: document.getElementById("v-a").value,
      b: document.getElementById("v-b").value,
      duration: document.getElementById("v-duration").value,
      risk: document.getElementById("v-risk").value,
      vulnerable: document.getElementById("v-vulnerable").value,
    }, duplicateIds);
    const output = document.getElementById("validation-result");
    const kind = result.status === "VALID" ? "ok" : result.status === "DATA_INCOMPLETE" ? "warn" : "bad";
    const reason = result.reason ? ` Alasan: ${result.reason}.` : "";
    const score = result.status === "VALID" ? priorityScore({ ...result.values, status: result.status }) : null;
    const scoreText = score == null ? "" : ` Prioritas sementara: ${formatScore(score)} (bukan M1/M2/S).`;
    showResult(output, `Status: ${result.status}.${reason}${scoreText}`, kind);
  });

  sortButton.addEventListener("click", renderRanking);

  fetch("dataset_synthetic.csv")
    .then((response) => {
      if (!response.ok) {
        throw new Error(`HTTP ${response.status}`);
      }
      return response.text();
    })
    .then((text) => {
      state = parseDataset(text);
      renderDataset();
      renderRanking();
      if (!state.ok) {
        datasetSummary.textContent += " Header/struktur bermasalah.";
      }
    })
    .catch((error) => {
      datasetSummary.textContent = `Gagal memuat dataset_synthetic.csv: ${error.message}. Jalankan demo melalui server HTTP lokal, bukan file://.`;
    });
}

const K14 = {
  HEADER,
  parseCsvLine,
  parseDataset,
  classifyRaw,
  priorityScore,
  isHigherPriority,
  selectionSortRanking,
  linearSearchById,
  linearSearchByLocation,
  formatScore,
};

if (typeof module !== "undefined" && module.exports) {
  module.exports = K14;
}

if (typeof document !== "undefined") {
  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", initBrowser);
  } else {
    initBrowser();
  }
}
