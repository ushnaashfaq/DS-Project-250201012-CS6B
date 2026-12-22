#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Creates a file containing n parcel records
void generateFile(int n, string path) {
    string cities[8] = { "Karachi", "Lahore", "Islamabad", "Rawalpindi",
                        "Peshawar", "Quetta", "Multan", "Faisalabad" };
    string names[10] = { "Ali", "Sara", "Ahmed", "Fatima", "Hassan",
                        "Ayesha", "Usman", "Zainab", "Bilal", "Hira" };

    // Step 1: create unique IDs
    int* ids = new int[n];
    for (int i = 0; i < n; i++) {
        ids[i] = 1000000 + i;
    }

    // Step 2: shuffle the IDs into random order
    for (int i = n - 1; i > 0; i--) {
        int j = (rand() * 32768 + rand()) % (i + 1);
        int temp = ids[i];
        ids[i] = ids[j];
        ids[j] = temp;
    }

    // Step 3: write the records to the file
    ofstream file(path);
    for (int i = 0; i < n; i++) {
        double weight = (rand() % 3000 + 10) / 100.0;
        file << ids[i] << " "
            << names[rand() % 10] << " "
            << names[rand() % 10] << " "
            << cities[rand() % 8] << " "
            << weight << "\n";
    }
    file.close();
    delete[] ids;
    cout << "done " << n << endl;
}

int main() {
    srand(time(0));
    generateFile(10000, "data/parcels_10000.txt");
    generateFile(25000, "data/parcels_25000.txt");
    generateFile(50000, "data/parcels_50000.txt");
    generateFile(100000, "data/parcels_100000.txt");
    return 0;
}