#include "CSVReader.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <vector>

// Καθαρίζει τα κενά διαστήματα πριν και μετά από μια λέξη 
static void trimInPlace(std::string& s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(),
        [](unsigned char ch) { return !std::isspace(ch); }));
    s.erase(std::find_if(s.rbegin(), s.rend(),
        [](unsigned char ch) { return !std::isspace(ch); }).base(), s.end());
}

// Αφαιρεί το "κρυφό" σημάδι UTF-8 BOM αν υπάρχει στην αρχή του αρχείου 
static void removeUtf8BomInPlace(std::string& s) {
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF) {
        s.erase(0, 3);
    }
}

// Χωρίζει τη γραμμή σε κελιά, προσέχοντας αν κάποιο κείμενο είναι σε εισαγωγικά 
static std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> cells;
    std::string cell;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes; // Μπαίνουμε ή βγαίνουμε από εισαγωγικά 
        } else if (c == ',' && !inQuotes) {
            cells.push_back(cell);
            cell.clear();
        } else {
            cell.push_back(c);
        }
    }
    cells.push_back(cell);
    return cells;
}

DataFrame CSVReader::readSelectedNumericColumns(
    const std::string& filename,
    const std::vector<std::string>& numericColumnNames
) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open CSV file: " + filename);
    }

    std::string line;
    if (!std::getline(file, line)) {
        throw std::runtime_error("CSV file is empty: " + filename);
    }

    // Διαβάζουμε την πρώτη γραμμή (headers) και τις καθαρίζουμε 
    auto headers = splitCSVLine(line);
    for (auto& h : headers) {
        removeUtf8BomInPlace(h);
        trimInPlace(h);
    }

    // Φτιάχνουμε έναν χάρτη για να βρίσκουμε γρήγορα σε ποια στήλη αντιστοιχεί κάθε όνομα 
    std::unordered_map<std::string, size_t> headerIndex;
    headerIndex.reserve(headers.size());
    for (size_t i = 0; i < headers.size(); ++i) {
        headerIndex[headers[i]] = i;
    }

    // Βρίσκουμε τις θέσεις των στηλών που μας ζήτησε ο χρήστης 
    std::vector<size_t> numericIdx;
    for (const auto& name : numericColumnNames) {
        auto it = headerIndex.find(name);
        if (it == headerIndex.end()) {
            throw std::runtime_error("Missing required column in CSV: " + name);
        }
        numericIdx.push_back(it->second);
    }

    DataFrame df;
    df.headers = numericColumnNames;

    // Διαβάζουμε τα δεδομένα γραμμή-γραμμή 
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        const auto cells = splitCSVLine(line);
        if (cells.size() < headers.size()) continue; // Προσπερνάμε χαλασμένες γραμμές

        std::vector<double> row;
        bool ok = true;

        for (size_t idx : numericIdx) {
            try {
                std::string s = cells[idx];
                trimInPlace(s);
                row.push_back(std::stod(s)); // Μετατροπή κειμένου σε αριθμό (double) 
            } catch (...) {
                ok = false; // Αν δεν είναι αριθμός, ακυρώνουμε όλη τη γραμμή 
                break;
            }
        }

        if (ok) {
            df.rows.push_back(std::move(row));
        }
    }

    return df;
}