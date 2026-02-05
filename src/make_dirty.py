import csv

INP = "dataset.csv"        # Το αρχικό, καθαρό αρχείο
OUT = "dataset_dirty.csv"  # Το νέο αρχείο που θα περιέχει τα λάθη

# Οι γραμμές που επιλέγουμε να «χαλάσουμε» επίτηδες
targets = [5, 25, 123, 500, 999, 1500]

with open(INP, newline="", encoding="utf-8-sig") as f_in, open(OUT, "w", newline="", encoding="utf-8") as f_out:
    r = csv.DictReader(f_in)
    w = csv.DictWriter(f_out, fieldnames=r.fieldnames)
    w.writeheader()

    for i, row in enumerate(r, start=1):
        if i in targets:
            # Εδώ εισάγουμε διαφορετικά είδη προβληματικών δεδομένων:
            if i == 5:
                row["Salary"] = "-100"              # Λάθος: Αρνητικός μισθός
            elif i == 25:
                row["Age in Yrs."] = "200"          # Λάθος: Ηλικία εκτός ορίων
            elif i == 123:
                row["Weight in Kgs."] = "abc"       # Λάθος: Γράμματα αντί για νούμερα
            elif i == 500:
                row["Month of Joining"] = "13"      # Λάθος: Μήνας που δεν υπάρχει
            elif i == 999:
                row["Zip"] = "999999999"            # Λάθος: Πολύ μεγάλος Τ.Κ.
            elif i == 1500:
                row["Day of Joining"] = "0"         # Λάθος: Μη έγκυρη ημέρα

        w.writerow(row)

print("Wrote", OUT)