#include <algorithm>
#include <cmath>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

enum class Lokasi {
    Jalan,
    Industri,
    Permukiman,
    Taman
};

struct Record {
    std::string id;
    Lokasi lokasi;
    double konsentrasiA;
    double konsentrasiB;
    double durasiPaparan;
    std::string kategoriRisiko;
    int kelompokRentan;
};

std::string namaLokasi(Lokasi lokasi) {
    switch (lokasi) {
        case Lokasi::Jalan:
            return "Jalan";
        case Lokasi::Industri:
            return "Industri";
        case Lokasi::Permukiman:
            return "Permukiman";
        case Lokasi::Taman:
            return "Taman";
    }
    return "Jalan";
}

double faktorLokasi(Lokasi lokasi) {
    switch (lokasi) {
        case Lokasi::Jalan:
            return 0.62;
        case Lokasi::Industri:
            return 0.88;
        case Lokasi::Permukiman:
            return 0.42;
        case Lokasi::Taman:
            return 0.18;
    }
    return 0.0;
}

double batasi01(double nilai) {
    return std::clamp(nilai, 0.0, 1.0);
}

std::string kategoriDariIndeks(double indeks) {
    if (indeks < 0.20) {
        return "Sangat Rendah";
    }
    if (indeks < 0.40) {
        return "Rendah";
    }
    if (indeks < 0.60) {
        return "Sedang";
    }
    if (indeks < 0.80) {
        return "Tinggi";
    }
    return "Sangat Tinggi";
}

std::string kategoriDariNilai(double konsentrasiA, double konsentrasiB,
                              double durasi, int kelompokRentan) {
    const double indeks = batasi01(
        0.50 * (konsentrasiA / 500.0) +
        0.22 * (konsentrasiB / 300.0) +
        0.15 * (durasi / 24.0) +
        0.13 * (static_cast<double>(kelompokRentan) / 1000.0));
    return kategoriDariIndeks(indeks);
}

std::vector<Lokasi> susunLokasi(std::mt19937& rng) {
    std::vector<Lokasi> lokasi;
    lokasi.reserve(30);

    for (int i = 0; i < 10; ++i) {
        lokasi.push_back(Lokasi::Jalan);
    }
    for (int i = 0; i < 8; ++i) {
        lokasi.push_back(Lokasi::Industri);
    }
    for (int i = 0; i < 8; ++i) {
        lokasi.push_back(Lokasi::Permukiman);
    }
    for (int i = 0; i < 4; ++i) {
        lokasi.push_back(Lokasi::Taman);
    }

    std::shuffle(lokasi.begin(), lokasi.end(), rng);
    return lokasi;
}

std::vector<Record> buatDataset(std::uint32_t seed) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> acak(0.0, 1.0);
    std::normal_distribution<double> noise(0.0, 0.07);

    const std::vector<Lokasi> lokasi = susunLokasi(rng);
    std::vector<Record> data;
    data.reserve(30);

    for (int i = 0; i < 30; ++i) {
        const Lokasi lok = lokasi[static_cast<std::size_t>(i)];
        const double faktor = faktorLokasi(lok);

        const double skenario = batasi01(
            0.15 + 0.70 * acak(rng) + 0.35 * (faktor - 0.50) + 0.05 * noise(rng));

        const double tekanan = batasi01(
            0.75 * skenario + 0.15 * faktor + 0.10 * acak(rng) + 0.05 * noise(rng));

        const double konsentrasiA = 5.0 + 495.0 * batasi01(
            0.90 * tekanan + 0.10 * acak(rng));

        const double konsentrasiB = 3.0 + 297.0 * batasi01(
            0.75 * tekanan + 0.25 * acak(rng) + 0.04 * noise(rng));

        const double durasi = 0.5 + 23.0 * batasi01(
            0.40 * skenario + 0.20 * faktor + 0.40 * acak(rng) + 0.05 * noise(rng));

        const double indeksRentan = batasi01(
            0.10 * faktor + 0.55 * skenario + 0.20 * tekanan +
            0.15 * acak(rng) + 0.04 * noise(rng));

        const int kelompokRentan = static_cast<int>(
            std::lround(1000.0 * indeksRentan));

        const double indeksRisiko = batasi01(
            0.50 * (konsentrasiA / 500.0) +
            0.22 * (konsentrasiB / 300.0) +
            0.15 * (durasi / 24.0) +
            0.13 * (static_cast<double>(kelompokRentan) / 1000.0) +
            0.05 * noise(rng));

        Record rec;
        rec.id = "K14-" + std::string(i + 1 < 10 ? "00" : (i + 1 < 100 ? "0" : "")) +
                 std::to_string(i + 1);
        rec.lokasi = lok;
        rec.konsentrasiA = konsentrasiA;
        rec.konsentrasiB = konsentrasiB;
        rec.durasiPaparan = durasi;
        rec.kategoriRisiko = kategoriDariIndeks(indeksRisiko);
        rec.kelompokRentan = kelompokRentan;
        data.push_back(rec);
    }

    int indeksTaman = -1;
    int indeksIndustri = -1;
    for (int i = 0; i < static_cast<int>(data.size()); ++i) {
        if (indeksTaman < 0 && data[static_cast<std::size_t>(i)].lokasi == Lokasi::Taman) {
            indeksTaman = i;
        }
        if (indeksIndustri < 0 && data[static_cast<std::size_t>(i)].lokasi == Lokasi::Industri) {
            indeksIndustri = i;
        }
    }

    if (indeksTaman >= 0) {
        Record& rec = data[static_cast<std::size_t>(indeksTaman)];
        rec.konsentrasiA = 8.40;
        rec.konsentrasiB = 4.75;
        rec.durasiPaparan = 0.60;
        rec.kelompokRentan = 8;
        rec.kategoriRisiko = kategoriDariNilai(
            rec.konsentrasiA, rec.konsentrasiB, rec.durasiPaparan, rec.kelompokRentan);
    }

    if (indeksIndustri >= 0) {
        Record& rec = data[static_cast<std::size_t>(indeksIndustri)];
        rec.konsentrasiA = 496.80;
        rec.konsentrasiB = 298.20;
        rec.durasiPaparan = 23.90;
        rec.kelompokRentan = 992;
        rec.kategoriRisiko = kategoriDariNilai(
            rec.konsentrasiA, rec.konsentrasiB, rec.durasiPaparan, rec.kelompokRentan);
    }

    for (std::size_t i = 0; i < data.size(); ++i) {
        for (std::size_t j = i + 1; j < data.size(); ++j) {
            if (static_cast<int>(i) == indeksTaman || static_cast<int>(i) == indeksIndustri ||
                static_cast<int>(j) == indeksTaman || static_cast<int>(j) == indeksIndustri) {
                continue;
            }
            if (data[i].lokasi == data[j].lokasi &&
                data[i].kategoriRisiko == data[j].kategoriRisiko) {
                data[j].konsentrasiA = data[i].konsentrasiA;
                data[j].konsentrasiB = data[i].konsentrasiB;
                data[j].durasiPaparan = data[i].durasiPaparan;
                data[j].kelompokRentan = data[i].kelompokRentan;
                return data;
            }
        }
    }

    return data;
}

bool tulisDataset(const std::string& path, const std::vector<Record>& data,
                  std::uint32_t seed) {
    const std::filesystem::path tujuan(path);
    const std::filesystem::path direktori = tujuan.parent_path();

    try {
        if (!direktori.empty()) {
            std::filesystem::create_directories(direktori);
        }
    } catch (const std::filesystem::filesystem_error&) {
        std::cerr << "Gagal membuat direktori tujuan: " << direktori << '\n';
        return false;
    }

    std::ofstream file(tujuan);
    if (!file.is_open()) {
        std::cerr << "Gagal membuka file tujuan: " << path << '\n';
        return false;
    }

    file << "id,lokasi,konsentrasi_A,konsentrasi_B,durasi_paparan,"
            "kategori_risiko,kelompok_rentan,data_origin,seed\n";

    file << std::fixed << std::setprecision(2);
    for (const Record& rec : data) {
        file << rec.id << ','
             << namaLokasi(rec.lokasi) << ','
             << rec.konsentrasiA << ','
             << rec.konsentrasiB << ','
             << rec.durasiPaparan << ','
             << rec.kategoriRisiko << ','
             << rec.kelompokRentan << ','
             << "SYNTHETIC" << ','
             << seed << '\n';
    }

    if (!file.good()) {
        std::cerr << "Gagal menulis seluruh dataset: " << path << '\n';
        return false;
    }

    return true;
}

}

int main(int argc, char** argv) {
    std::uint32_t seed = 42;
    std::string output = "data/dataset_synthetic.csv";

    try {
        if (argc >= 2) {
            seed = static_cast<std::uint32_t>(std::stoul(argv[1]));
        }
        if (argc >= 3) {
            output = argv[2];
        }
    } catch (const std::exception&) {
        std::cerr << "Argumen tidak valid. Gunakan: generate_data [seed] [output]\n";
        return 1;
    }

    const std::vector<Record> data = buatDataset(seed);
    if (data.size() != 30) {
        std::cerr << "Jumlah record tidak tepat 30.\n";
        return 1;
    }

    if (!tulisDataset(output, data, seed)) {
        return 1;
    }

    std::cout << "Dataset sintetis berhasil dibuat.\n"
              << "Jumlah record: " << data.size() << '\n'
              << "Seed: " << seed << '\n'
              << "Output: " << output << '\n'
              << "Origin: SYNTHETIC\n";

    return 0;
}
