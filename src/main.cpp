#include "DataStore.h"
#include "Ui.h"
#include <iostream>

using namespace std;

int main() {
    try {
        DataStore store;
        // Auto-load at startup (if CSVs exist)
        store.loadFromFolder("data");

        Ui ui(store);
        ui.run();

        // Auto-save on exit
        store.saveToFolder("data");
    } catch (const exception& ex) {
        cerr << "Fatal error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
