#pragma once
#include <string>
#include <vector>

// Η κλάση-μαέστρος που συντονίζει όλη τη ροή της ανάλυσης
class DataAnalysis {
public:
    // Η βασική συνάρτηση που τα κάνει όλα:
    // 1. Φορτώνει το αρχείο, 2. Καθαρίζει τα λάθη, 3. Βγάζει στατιστικά, 4. Μετράει χρόνους
    int run(const std::string& inputCsv,
            const std::string& resultsOut,
            const std::string& timingOut);

private:
    // Η λίστα με τις 9 αριθμητικές στήλες που έχει το αρχείο μας
    std::vector<std::string> numericCols_ = {
        "Emp ID",
        "Age in Yrs.",
        "Weight in Kgs.",
        "Year of Joining",
        "Month of Joining",
        "Day of Joining",
        "Age in Company (Years)",
        "Salary",
        "Zip"
    };
};