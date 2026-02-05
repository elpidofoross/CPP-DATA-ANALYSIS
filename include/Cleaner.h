#pragma once
#include <utility>
#include "DataFrame.h"

// Κρατάμε τα νούμερα για το πόσες γραμμές πετάξαμε
struct CleanReport {
    size_t originalRows = 0; // Πόσες είχαμε στην αρχή
    size_t removedRows = 0;  // Πόσες ήταν λάθος
    size_t keptRows = 0;     // Πόσες έμειναν τελικά
};

class Cleaner {
public:
    [cite_start]// Η κύρια συνάρτηση που φιλτράρει τα δεδομένα [cite: 44, 65]
    [cite_start]// Ελέγχει ηλικίες (18-70), μισθούς (>0) και ημερομηνίες [cite: 66, 67, 69]
    std::pair<DataFrame, CleanReport> clean(const DataFrame& df);
};