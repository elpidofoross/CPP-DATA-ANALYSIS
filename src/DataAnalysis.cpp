#include "DataAnalysis.h"
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include "Timer.h"
#include "CSVReader.h"
#include "Cleaner.h"
#include "Statistics.h"

int DataAnalysis::run(const std::string& inputCsv,
                      const std::string& resultsOut,
                      const std::string& timingOut) {
    
    // 1) Φόρτωση: Διαβάζουμε τις στήλες που ορίσαμε και μετράμε πόσο χρόνο πήρε
    Timer tLoad; tLoad.start();
    CSVReader reader;
    auto df = reader.readSelectedNumericColumns(inputCsv, numericCols_);
    long long loadMs = tLoad.stopMs();

    // 2) Καθαρισμός: Εφαρμόζουμε τους κανόνες εγκυρότητας για να διώξουμε τα λάθη
    Timer tClean; tClean.start();
    Cleaner cleaner;
    auto [cleanDf, report] = cleaner.clean(df);
    long long cleanMs = tClean.stopMs();

    // 3) Στατιστικά: Υπολογίζουμε μέσους όρους και τη συσχέτιση Προϋπηρεσίας - Μισθού
    Timer tStats; tStats.start();
    Statistics stats;
    auto result = stats.compute(cleanDf, 6, 7); // Στήλες: Age in Company vs Salary
    long long statsMs = tStats.stopMs();

    // 4) Εξαγωγή: Δημιουργούμε τα αρχεία αποτελεσμάτων και αναφορών
    Timer tExport; tExport.start();

    // ---- results.txt: Εδώ γράφουμε τα στατιστικά ευρήματα ----
    {
        std::ofstream out(resultsOut);
        if (!out.is_open()) {
            throw std::runtime_error("Could not write results file: " + resultsOut);
        }

        out << "DATA ANALYSIS RESULTS\n";
        out << "=====================\n\n";
        out << "Input file: " << inputCsv << "\n";
        out << "Original rows: " << report.originalRows << "\n";
        out << "Removed rows: " << report.removedRows << "\n";
        out << "Kept rows: " << report.keptRows << "\n\n";

        out << std::fixed << std::setprecision(6);

        // Εκτύπωση της συσχέτισης Pearson
        out << "Correlation (" << cleanDf.headers[result.colA]
            << " vs " << cleanDf.headers[result.colB] << "): "
            << result.correlation << "\n\n";

        out << "Per-column statistics:\n";
        out << "----------------------\n";

        // Αναλυτικά στατιστικά για κάθε στήλη ξεχωριστά
        for (size_t i = 0; i < cleanDf.headers.size(); ++i) {
            out << cleanDf.headers[i] << "\n";
            out << "  mean:     " << result.mean[i] << "\n";
            out << "  median:   " << result.median[i] << "\n";
            out << "  variance: " << result.variance[i] << "\n\n";
        }
    }

    // ---- timing_report.txt: Εδώ καταγράφουμε την απόδοση της C++ ----
    {
        std::ofstream out(timingOut);
        if (!out.is_open()) {
            throw std::runtime_error("Could not write timing report: " + timingOut);
        }

        out << "TIMING REPORT (milliseconds)\n";
        out << "============================\n\n";
        out << "Load:    " << loadMs << " ms\n";
        out << "Clean:   " << cleanMs << " ms\n";
        out << "Compute: " << statsMs << " ms\n";

        long long exportMs = tExport.stopMs();
        out << "Export:  " << exportMs << " ms\n";
    }

    return 0;
}