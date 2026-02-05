#include "Statistics.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

// Υπολογισμός Μέσου Όρου: sum(x) / n
double Statistics::computeMean(const std::vector<double>& v) {
    if (v.empty()) return 0.0;
    double sum = 0.0;
    for (double x : v) sum += x;
    return sum / static_cast<double>(v.size());
}

// Υπολογισμός Διαμέσου: Ταξινομούμε και παίρνουμε τη μεσαία τιμή
double Statistics::computeMedian(std::vector<double> v) {
    if (v.empty()) return 0.0;
    std::sort(v.begin(), v.end()); // Ταξινόμηση του αντιγράφου
    const size_t n = v.size();
    if (n % 2 == 1) {
        return v[n / 2]; // Μονός αριθμός στοιχείων
    }
    return (v[n / 2 - 1] + v[n / 2]) / 2.0; // Ζυγός αριθμός στοιχείων
}

// Υπολογισμός Διακύμανσης Δείγματος (Sample Variance)
double Statistics::computeVarianceSample(const std::vector<double>& v, double mean) {
    const size_t n = v.size();
    if (n < 2) return 0.0;
    double sumSq = 0.0;
    for (double x : v) {
        const double d = x - mean;
        sumSq += d * d; // Άθροισμα τετραγώνων των αποκλίσεων
    }
    return sumSq / static_cast<double>(n - 1); // Διαίρεση με n-1 για δείγμα
}

// Υπολογισμός Συντελεστή Συσχέτισης Pearson
double Statistics::computeCorrelation(const std::vector<double>& x, const std::vector<double>& y) {
    if (x.size() != y.size() || x.size() < 2) return 0.0;

    const size_t n = x.size();
    const double meanX = computeMean(x);
    const double meanY = computeMean(y);

    double num = 0.0;   // Αριθμητής (Συνδιακύμανση)
    double denX = 0.0;  // Μέρος παρονομαστή για το x
    double denY = 0.0;  // Μέρος παρονομαστή για το y

    for (size_t i = 0; i < n; ++i) {
        const double dx = x[i] - meanX;
        const double dy = y[i] - meanY;
        num += dx * dy;
        denX += dx * dx;
        denY += dy * dy;
    }

    const double den = std::sqrt(denX * denY);
    if (den == 0.0) return 0.0; // Αποφυγή διαίρεσης με το μηδέν αν δεν υπάρχει διακύμανση
    return num / den;
}

// Κύρια συνάρτηση που οργανώνει τους υπολογισμούς για όλες τις στήλες
StatsResult Statistics::compute(const DataFrame& df, int colA, int colB) {
    if (df.rows.empty()) {
        throw std::runtime_error("Cannot compute statistics: dataset is empty.");
    }

    const size_t cols = df.headers.size();
    StatsResult res;
    res.mean.resize(cols);
    res.median.resize(cols);
    res.variance.resize(cols);
    res.colA = colA;
    res.colB = colB;

    // Μετατροπή των δεδομένων από γραμμές σε στήλες για ευκολότερο υπολογισμό
    std::vector<std::vector<double>> columns(cols);
    for (auto& c : columns) c.reserve(df.rows.size());

    for (const auto& row : df.rows) {
        if (row.size() != cols) continue;
        for (size_t j = 0; j < cols; ++j) {
            columns[j].push_back(row[j]);
        }
    }

    // Υπολογισμός βασικών μετρικών ανά στήλη
    for (size_t j = 0; j < cols; ++j) {
        const double m = computeMean(columns[j]);
        res.mean[j] = m;
        res.median[j] = computeMedian(columns[j]);
        res.variance[j] = computeVarianceSample(columns[j], m);
    }

    // Υπολογισμός συσχέτισης για τα δύο επιλεγμένα πεδία
    if (colA < 0 || colB < 0 || static_cast<size_t>(colA) >= cols || static_cast<size_t>(colB) >= cols) {
        throw std::runtime_error("Invalid correlation column indices.");
    }

    res.correlation = computeCorrelation(columns[colA], columns[colB]);
    return res;
}