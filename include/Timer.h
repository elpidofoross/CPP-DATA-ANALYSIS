#pragma once
#include <chrono>

// Κλάση για να μετράμε πόσο γρήγορα εκτελείται κάθε στάδιο του κώδικα
class Timer {
public:
    // Ξεκινάει το χρονόμετρο
    void start();

    // Σταματάει το χρονόμετρο και επιστρέφει τον χρόνο σε χιλιοστά του δευτερολέπτου (ms)
    long long stopMs();

private:
    // Αποθηκεύει τη χρονική στιγμή της εκκίνησης
    std::chrono::steady_clock::time_point start_;
};