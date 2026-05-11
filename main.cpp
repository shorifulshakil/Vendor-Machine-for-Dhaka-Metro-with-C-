
#include <iostream>
#include <set>
#include <string>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int FARE = 60;
const set<int> VALID_NOTES = {1, 2, 5, 10, 20, 50, 100};

enum State {
    Q0,
    Q1,
    Q2,
    Q3
};

string stateName(State s) {
    switch (s) {
        case Q0: return "Q0 (Start State)";
        case Q1: return "Q1 (Insufficient Amount)";
        case Q2: return "Q2 (Exact Amount Accepted)";
        case Q3: return "Q3 (Overpaid Accepted)";
    }
    return "Unknown";
}

State transition(State current, int total) {

    if (current == Q2 || current == Q3)
        return current;

    if (total < FARE)
        return Q1;

    if (total == FARE)
        return Q2;

    return Q3;
}

void showMessage(string title, string message) {

#ifdef _WIN32
    MessageBoxA(NULL, message.c_str(), title.c_str(), MB_OK);
#else
    cout << title << "\n" << message << endl;
#endif
}

int main() {

    State currentState = Q0;
    int totalInserted = 0;

    showMessage(
        "Dhaka Metro Rail TVM",
        "Welcome to MRT Line 6 Ticket Machine\n"
        "Fare: 60 BDT\n"
        "Accepted Notes: 1,2,5,10,20,50,100"
    );

    while (true) {

        string input;

        cout << "\n_________________________________________\n";
        cout << "Current State : " << stateName(currentState) << endl;
        cout << "Total Inserted: " << totalInserted << " BDT" << endl;
        cout << "Remaining     : " << max(0, FARE - totalInserted) << " BDT" << endl;
        cout << "_____________________________________\n";

        cout << "Insert Note (0 to cancel): ";
        cin >> input;

        stringstream ss(input);
        int note;

        if (!(ss >> note)) {
            showMessage(
                "Invalid Input",
                "Please enter numeric value only."
            );
            continue;
        }

        if (note == 0) {

            stringstream msg;

            msg << "Transaction Cancelled.\n";
            msg << "Refund Returned: " << totalInserted << " BDT";

            showMessage("Cancelled", msg.str());

            break;
        }

        if (VALID_NOTES.find(note) == VALID_NOTES.end()) {

            showMessage(
                "Rejected Note",
                "Invalid denomination.\n"
                "Accepted: 1,2,5,10,20,50,100"
            );

            continue;
        }

        int provisional = totalInserted + note;

        State nextState = transition(currentState, provisional);

        totalInserted = provisional;
        currentState = nextState;

        if (currentState == Q1) {

            stringstream msg;

            msg << "Amount Inserted: " << totalInserted << " BDT\n";
            msg << "Please insert "
                << (FARE - totalInserted)
                << " more BDT.";

            showMessage("Insufficient Amount", msg.str());
        }
        else if (currentState == Q2) {

            stringstream msg;

            msg << "Exact Fare Received.\n";
            msg << "Ticket Issued Successfully!\n\n";
            msg << "Paid: " << totalInserted << " BDT\n";
            msg << "Change: 0 BDT";

            showMessage("Ticket Issued", msg.str());

            break;
        }

        else if (currentState == Q3) {

            int change = totalInserted - FARE;

            stringstream msg;

            msg << "Ticket Issued Successfully!\n\n";
            msg << "Paid   : " << totalInserted << " BDT\n";
            msg << "Fare   : " << FARE << " BDT\n";
            msg << "Change : " << change << " BDT";

            showMessage("Overpaid - Change Returned", msg.str());

            break;
        }
    }

    return 0;
}