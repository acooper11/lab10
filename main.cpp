#include <iostream>
#include <fstream>
#include <string>
#include "calculator.h"

using namespace std;

int main() {
    string filename;
    cout << "Enter the input file name: ";
    cin >> filename;

    ifstream file(filename);
    if (!file) {
        cerr << "Error: Cannot open file " << filename << endl;
        return 1;
    }

    string a, b;
    while (file >> a >> b) {
        bool validA = isValidDouble(a);
        bool validB = isValidDouble(b);

        if (!validA && !validB) {
            cout << "Invalid numbers: " << a << " and " << b << endl;
        } else if (!validA) {
            cout << "Invalid number: " << a << endl;
        } else if (!validB) {
            cout << "Invalid number: " << b << endl;
        } else {
            // Both valid
            string result = addStrings(a, b);
            cout << a << " + " << b << " = " << result << endl;
        }
    }

    file.close();
    return 0;
}