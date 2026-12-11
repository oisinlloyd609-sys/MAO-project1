// Character.cpp
// Team MAO
#include "Character.h"
#include <cstdlib>
#include <limits>
#include <random>

using namespace std;

int randRange(int lo, int hi) {
    static mt19937 gen{random_device{}()};
    return uniform_int_distribution<int>(lo, hi)(gen);
}

int readChoice(int lo, int hi) {
    int choice;
    while (true) {
        cout << "> ";
        if (!(cin >> choice)) {
            if (cin.eof()) {
                cout << "\nInput closed. Exiting.\n";
                exit(0);
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else if (choice >= lo && choice <= hi) {
            return choice;
        }
        cout << "Please enter a number from " << lo << " to " << hi << ".\n";
    }
}