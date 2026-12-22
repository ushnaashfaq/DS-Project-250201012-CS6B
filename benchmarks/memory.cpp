#define main menu_main          // reuse the classes from main.cpp
#include "../src/main.cpp"
#undef main

int main() {
    int which;                  // 1 Array, 2 LinkedList, 3 BST
    string size;
    cin >> which >> size;

    if (which == 1) arr = new DynamicArray;
    else if (which == 2) ll = new LinkedList;
    else tree = new BST;

    ifstream file("data/parcels_" + size + ".txt");
    Parcel p;
    while (file >> p.id >> p.sender >> p.receiver >> p.city >> p.weight) {
        insertIn(which, p);
    }

    // ask Windows for the peak RAM of this program (in MB)
    string names[3] = {"Array", "LinkedList", "BST"};
    string command = "powershell -NoProfile -Command \"$r = '" + size + ","
        + names[which - 1] + ",' + (Get-Process -Name memory).PeakWorkingSet64/1MB;"
        + " $r; Add-Content benchmarks/memory.csv $r\"";
    system(command.c_str());
    return 0;
}