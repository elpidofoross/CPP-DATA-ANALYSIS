#pragma once
#include <string>
#include <vector>
#include "DataFrame.h"

// Αυτή η κλάση αναλαμβάνει να διαβάσει το αρχείο .csv [cite: 43]
class CSVReader {
public:
    // Διαβάζει το αρχείο και κρατάει ΜΟΝΟ τις στήλες με τα νούμερα που θέλουμε [cite: 81]
    // Κατά την ανάγνωση, πετάει ήδη όσες γραμμές έχουν γράμματα εκεί που έπρεπε να έχει νούμερα [cite: 82]
    DataFrame readSelectedNumericColumns(
        const std::string& filename,
        const std::vector<std::string>& numericColumnNames
    );
};