#include <iostream>
#include <string>
#include "DataAnalysis.h"

int main(int argc, char** argv) {
    try {
        // Προεπιλεγμένο αρχείο εισόδου αν ο χρήστης δεν ορίσει κάποιο άλλο
        std::string input = "dataset.csv";

        // Αν ο χρήστης δώσει όρισμα στη γραμμή εντολών, το χρησιμοποιούμε ως αρχείο εισόδου
        if (argc >= 2) {
            input = argv[1];
        }

        // Δημιουργία του αντικειμένου ανάλυσης και εκτέλεση του pipeline
        DataAnalysis engine;
        int code = engine.run(input, "results.txt", "timing_report.txt");

        // Ενημέρωση του χρήστη για την επιτυχή ολοκλήρωση
        std::cout << "Done. Input: " << input
                  << " -> results.txt, timing_report.txt\n";
        
        return code;

    } catch (const std::exception& ex) {
        // Σε περίπτωση σφάλματος (π.χ. δεν υπάρχει το αρχείο), τυπώνουμε το μήνυμα λάθους
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
}