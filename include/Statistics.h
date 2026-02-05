#pragma once
#include <vector>
#include "DataFrame.h"

// Εδώ αποθηκεύουμε όλα τα αποτελέσματα των υπολογισμών
struct StatsResult {
    std::vector<double> mean;     // Μέσος όρος για κάθε στήλη
    std::vector<double> median;   // Διάμεσος για κάθε στήλη
    std::vector<double> variance; // Διακύμανση για κάθε στήλη [cite: 27]

    // Οι στήλες που συγκρίνουμε για τη συσχέτιση (Προϋπηρεσία vs Μισθός) [cite: 63]
    int colA = 6; 
    int colB = 7; 
    double correlation = 0.0;     // Ο συντελεστής Pearson [cite: 28]
};

class Statistics {
public:
    // Η κύρια συνάρτηση που τρέχει όλους τους στατιστικούς υπολογισμούς 
    StatsResult compute(const DataFrame& df, int colA = 6, int colB = 7);

private:
    // Εσωτερικές συναρτήσεις για κάθε πράξη ξεχωριστά [cite: 88]
    static double computeMean(const std::vector<double>& v);
    
    // Εδώ παίρνουμε αντίγραφο (copy) γιατί η ταξινόμηση αλλάζει τη σειρά των δεδομένων 
    static double computeMedian(std::vector<double> v); 
    
    static double computeVarianceSample(const std::vector<double>& v, double mean);
    
    // Υπολογίζει αν υπάρχει γραμμική σχέση μεταξύ δύο μεταβλητών [cite: 28, 90]
    static double computeCorrelation(const std::vector<double>& x, const std::vector<double>& y);
};