#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>
#include <cctype>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

struct Package {
    string trackingNumber;
    string recipient;
    string destination;
    double weight;
    string status;
};

bool isBlank(const string& value) {
    for (char ch : value) {
        if (!isspace(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

string askText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int askNumber(const string& prompt) {
    int number;
    while (true) {
        cout << prompt;
        if (cin >> number) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }
        cout << "Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double askWeight() {
    double weight;
    while (true) {
        cout << "Weight: ";
        if (cin >> weight && isfinite(weight) && weight > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return weight;
        }
        cout << "Weight must be a number greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void printPackage(const Package& p) {
    cout << "Tracking: " << p.trackingNumber << " | Recipient: " << p.recipient
         << " | Destination: " << p.destination << " | Weight: "
         << fixed << setprecision(2) << p.weight << " | Status: " << p.status << '\n';
}

// Returns -1 when a tracking number is not found.
int linearSearch(const vector<Package>& packages, const string& tracking) {
    for (size_t i = 0; i < packages.size(); i++) {
        if (packages[i].trackingNumber == tracking) return static_cast<int>(i);
    }
    return -1;
}

void addPackage(vector<Package>& packages, queue<string>& waiting,
                unordered_map<string, size_t>& lookup) {
    string tracking = askText("Tracking number: ");
    if (isBlank(tracking) || lookup.find(tracking) != lookup.end()) {
        cout << "Tracking number cannot be empty or already used.\n";
        return;
    }
    string recipient = askText("Recipient: ");
    string destination = askText("Destination: ");
    if (isBlank(recipient) || isBlank(destination)) {
        cout << "Recipient and destination cannot be empty.\n";
        return;
    }
    double weight = askWeight();
    packages.push_back({tracking, recipient, destination, weight, "Waiting"});
    lookup[tracking] = packages.size() - 1;
    waiting.push(tracking);
    cout << "Package added.\n";
}

void processNext(vector<Package>& packages, queue<string>& waiting,
                 const unordered_map<string, size_t>& lookup) {
    if (waiting.empty()) {
        cout << "No waiting packages.\n";
        return;
    }
    string tracking = waiting.front();
    waiting.pop();
    Package& p = packages.at(lookup.at(tracking));
    p.status = "Processed";
    cout << "Processed: ";
    printPackage(p);
}

void findPackage(const vector<Package>& packages,
                 const unordered_map<string, size_t>& lookup) {
    string tracking = askText("Tracking number to find: ");
    auto it = lookup.find(tracking);
    if (it == lookup.end()) cout << "Package not found.\n";
    else printPackage(packages[it->second]);
}

void updateStatus(vector<Package>& packages,
                  const unordered_map<string, size_t>& lookup) {
    string tracking = askText("Tracking number to update: ");
    auto it = lookup.find(tracking);
    if (it == lookup.end()) {
        cout << "Package not found.\n";
        return;
    }
    Package& p = packages[it->second];
    if (p.status == "Processed") p.status = "In Transit";
    else if (p.status == "In Transit") p.status = "Delivered";
    else {
        cout << "Invalid status change from " << p.status << ".\n";
        return;
    }
    cout << "Status updated to " << p.status << ".\n";
}

void displayWaiting(const vector<Package>& packages, queue<string> waiting,
                    const unordered_map<string, size_t>& lookup) {
    if (waiting.empty()) {
        cout << "No waiting packages.\n";
        return;
    }
    while (!waiting.empty()) {
        printPackage(packages[lookup.at(waiting.front())]);
        waiting.pop();
    }
}

void displayAll(const vector<Package>& packages) {
    if (packages.empty()) {
        cout << "No packages yet.\n";
        return;
    }
    for (const Package& p : packages) printPackage(p);
}

// Selection sort on a copy, not on the original vector.
void selectionSort(vector<Package>& report, int option) {
    for (size_t i = 0; i < report.size(); i++) {
        size_t smallest = i;
        for (size_t j = i + 1; j < report.size(); j++) {
            bool comesFirst = option == 1
                ? report[j].trackingNumber < report[smallest].trackingNumber
                : report[j].weight < report[smallest].weight;
            if (comesFirst) smallest = j;
        }
        if (smallest != i) {
            Package temp = report[i];
            report[i] = report[smallest];
            report[smallest] = temp;
        }
    }
}

void sortedReport(const vector<Package>& packages) {
    if (packages.empty()) {
        cout << "No packages to sort.\n";
        return;
    }
    cout << "1. Tracking number\n2. Weight (lightest first)\n";
    int option = askNumber("Sort by: ");
    if (option != 1 && option != 2) {
        cout << "Invalid sorting option.\n";
        return;
    }
    vector<Package> report = packages;
    selectionSort(report, option);
    displayAll(report);
}

void systemSummary(const vector<Package>& packages) {
    int waiting = 0, processed = 0, transit = 0, delivered = 0;
    double totalWeight = 0;
    const Package* heaviest = nullptr;
    for (const Package& p : packages) {
        if (p.status == "Waiting") waiting++;
        else if (p.status == "Processed") processed++;
        else if (p.status == "In Transit") transit++;
        else if (p.status == "Delivered") delivered++;
        totalWeight += p.weight;
        if (heaviest == nullptr || p.weight > heaviest->weight) heaviest = &p;
    }
    cout << "Total packages: " << packages.size() << '\n';
    cout << "Waiting: " << waiting << " | Processed: " << processed
         << " | In Transit: " << transit << " | Delivered: " << delivered << '\n';
    cout << fixed << setprecision(2) << "Total weight: " << totalWeight << '\n';
    cout << "Average weight: "
         << (packages.empty() ? 0.0 : totalWeight / packages.size()) << '\n';
    if (heaviest != nullptr) {
        cout << "Heaviest package: ";
        printPackage(*heaviest);
    } else cout << "Heaviest package: None\n";
}

void showMenu() {
    cout << "\nPACKAGE DELIVERY TRACKING SYSTEM\n"
         << "--------------------------------\n"
         << "1. Add Package\n2. Process Next Package\n"
         << "3. Find Package by Tracking Number\n4. Update Package Status\n"
         << "5. Display Waiting Packages\n6. Display All Packages\n"
         << "7. Display Sorted Package Report\n8. Display System Summary\n"
         << "9. Exit\n";
}

int main() {
    vector<Package> packages;
    queue<string> waiting;
    unordered_map<string, size_t> lookup;
    while (true) {
        showMenu();
        int choice = askNumber("Choose an option: ");
        switch (choice) {
            case 1: addPackage(packages, waiting, lookup); break;
            case 2: processNext(packages, waiting, lookup); break;
            case 3: findPackage(packages, lookup); break;
            case 4: updateStatus(packages, lookup); break;
            case 5: displayWaiting(packages, waiting, lookup); break;
            case 6: displayAll(packages); break;
            case 7: sortedReport(packages); break;
            case 8: systemSummary(packages); break;
            case 9: cout << "Goodbye!\n"; return 0;
            default: cout << "Please choose 1 through 9.\n";
        }
    }
}
