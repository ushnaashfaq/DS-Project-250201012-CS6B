#define main menu_main          // reuse the classes from main.cpp
#include "../src/main.cpp"
#undef main

double elapsed(clock_t start) {
    return (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
}

void save(ofstream& out, int n, string name, double ins, double sea,
          double upd, double del, long bytes) {
    double mem = bytes / 1048576.0;
    cout << name << " | insert " << ins << " | search " << sea << " | update "
         << upd << " | delete " << del << " | memory " << mem << " MB" << endl;
    out << n << "," << name << "," << ins << "," << sea << "," << upd << ","
        << del << "," << mem << endl;
}

int main() {
    int sizes[4] = {10000, 25000, 50000, 100000};
    string files[4] = {"data/parcels_10000.txt", "data/parcels_25000.txt",
                       "data/parcels_50000.txt", "data/parcels_100000.txt"};
    ofstream out("benchmarks/results.csv");
    out << "N,Structure,Insert_ms,Search_ms,Update_ms,Delete_ms,Memory_MB" << endl;
    int ops = 10000;

    for (int s = 0; s < 4; s++) {
        Parcel* r = new Parcel[sizes[s]];
        ifstream file(files[s]);
        int n = 0;
        while (n < sizes[s] && file >> r[n].id >> r[n].sender >> r[n].receiver
                                    >> r[n].city >> r[n].weight) {
            n++;
        }
        if (n == 0) {
            cout << "Data file not found." << endl;
            delete[] r;
            continue;
        }
        int step = n / ops;
        if (step < 1) step = 1;
        cout << "=== N = " << n << " ===" << endl;

        clock_t start;
        double ins, sea, upd, del;
        long bytes;
        int found;

        DynamicArray a;
        start = clock();
        for (int i = 0; i < n; i++) a.insert(r[i]);
        ins = elapsed(start);
        bytes = a.memoryUsed();
        found = 0;
        start = clock();
        for (int i = 0; i < ops; i++) if (a.search(r[i * step].id) != -1) found++;
        sea = elapsed(start);
        start = clock();
        for (int i = 0; i < ops; i++) a.update(r[i * step].id, r[i * step]);
        upd = elapsed(start);
        start = clock();
        for (int i = 0; i < ops; i++) a.remove(r[i * step].id);
        del = elapsed(start);
        cout << "found " << found << endl;
        save(out, n, "Array", ins, sea, upd, del, bytes);

        LinkedList l;
        start = clock();
        for (int i = 0; i < n; i++) l.insert(r[i]);
        ins = elapsed(start);
        bytes = l.memoryUsed();
        found = 0;
        start = clock();
        for (int i = 0; i < ops; i++) if (l.search(r[i * step].id) != NULL) found++;
        sea = elapsed(start);
        start = clock();
        for (int i = 0; i < ops; i++) l.update(r[i * step].id, r[i * step]);
        upd = elapsed(start);
        start = clock();
        for (int i = 0; i < ops; i++) l.remove(r[i * step].id);
        del = elapsed(start);
        cout << "found " << found << endl;
        save(out, n, "LinkedList", ins, sea, upd, del, bytes);

        BST t;
        start = clock();
        for (int i = 0; i < n; i++) t.insert(r[i]);
        ins = elapsed(start);
        bytes = t.memoryUsed();
        found = 0;
        start = clock();
        for (int i = 0; i < ops; i++) if (t.search(r[i * step].id) != NULL) found++;
        sea = elapsed(start);
        start = clock();
        for (int i = 0; i < ops; i++) t.update(r[i * step].id, r[i * step]);
        upd = elapsed(start);
        start = clock();
        for (int i = 0; i < ops; i++) t.remove(r[i * step].id);
        del = elapsed(start);
        cout << "found " << found << endl;
        save(out, n, "BST", ins, sea, upd, del, bytes);

        delete[] r;
    }
    cout << "results.csv saved." << endl;
    return 0;
}