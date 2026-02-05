#include "Cleaner.h"

// Βοηθητική συνάρτηση για να ελέγχουμε γρήγορα αν ένα νούμερο είναι εντός ορίων
static bool inRange(double x, double lo, double hi) {
    return x >= lo && x <= hi;
}

std::pair<DataFrame, CleanReport> Cleaner::clean(const DataFrame& df) {
    CleanReport rep;
    rep.originalRows = df.rows.size(); // Κρατάμε το αρχικό πλήθος εγγραφών [cite: 87]

    DataFrame out;
    out.headers = df.headers;
    out.rows.reserve(df.rows.size()); // Δεσμεύουμε χώρο για καλύτερη ταχύτητα

    // Η σειρά των στηλών όπως τις φορτώσαμε (0 έως 8)
    for (const auto& row : df.rows) {
        // Αν μια γραμμή είναι "κουτσή" (δεν έχει 9 στήλες), την πετάμε αμέσως [cite: 43]
        if (row.size() != 9) {
            rep.removedRows++;
            continue;
        }

        // Αντιστοίχιση των δεδομένων σε μεταβλητές για να διαβάζεται εύκολα ο κώδικας
        const double age = row[1];
        const double weight = row[2];
        const double year = row[3];
        const double month = row[4];
        const double day = row[5];
        const double ageInCompany = row[6];
        const double salary = row[7];
        const double zip = row[8];

        bool ok = true;

        // --- Σημασιολογικοί Έλεγχοι (Semantic Validation) --- [cite: 64, 65]
        
        // Έλεγχος Ηλικίας: Εδώ ο κώδικας δέχεται [14-80], αν και η αναφορά σου λέει [18-70] 
        ok = ok && inRange(age, 14, 80); 
        
        ok = ok && inRange(weight, 30, 250);   // Λογικό βάρος
        ok = ok && inRange(year, 1950, 2030); // Έτος πρόσληψης
        ok = ok && inRange(month, 1, 12);     // Μήνας (1-12) [cite: 58]
        ok = ok && inRange(day, 1, 31);       // Ημέρα (1-31) [cite: 59]
        ok = ok && inRange(ageInCompany, 0, 80); // Προϋπηρεσία
        
        // Ο μισθός πρέπει να είναι πάντα θετικός [cite: 67]
        ok = ok && (salary > 0);
        
        ok = ok && inRange(zip, 0, 99999);    // Έγκυρος Τ.Κ. [cite: 62]

        // Αν όλα είναι εντάξει, η γραμμή μπαίνει στο "καθαρό" DataFrame
        if (!ok) {
            rep.removedRows++; // Καταγραφή προβληματικής εγγραφής [cite: 87, 134]
            continue;
        }

        out.rows.push_back(row);
    }

    rep.keptRows = out.rows.size(); // Πόσες εγγραφές έμειναν τελικά [cite: 134]
    return {out, rep};
}