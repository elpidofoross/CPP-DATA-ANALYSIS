#pragma once
#include <string>
#include <vector>

// Η βασική δομή που κρατάει τα δεδομένα μας στη μνήμη
struct DataFrame {
    // Τα ονόματα των στηλών (π.χ. "Age", "Salary")
    std::vector<std::string> headers; 
    
    // Τα ίδια τα δεδομένα μας οργανωμένα σε γραμμές
    // Χρησιμοποιούμε double για να έχουμε ακρίβεια στα νούμερα
    std::vector<std::vector<double>> rows; 
};