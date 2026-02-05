#include "Timer.h"

// Ξεκινάει τη μέτρηση του χρόνου
void Timer::start() {
    // Χρησιμοποιούμε τον steady_clock γιατί είναι "μονοτονικός" 
    // (δεν αλλάζει αν αλλάξει η ώρα του συστήματος), άρα ιδανικός για μετρήσεις
    start_ = std::chrono::steady_clock::now();
}

// Σταματάει τη μέτρηση και επιστρέφει τη διαφορά σε milliseconds
long long Timer::stopMs() {
    const auto end = std::chrono::steady_clock::now();
    
    // Υπολογίζουμε τη διάρκεια μεταξύ εκκίνησης και λήξης
    const auto elapsed = 
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start_);
    
    // Επιστρέφουμε τον αριθμό των ms για το timing_report.txt
    return elapsed.count();
}