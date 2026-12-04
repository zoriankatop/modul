
#include <iostream>
#include <string>
using namespace std;

enum TargetBody { Moon, Mars, Jupiter, Asteroid };

struct CommLog {
    string code;
    TargetBody target;
    double dataMB;
};

// Перевірка шифру
bool checkCode(const string& code) {
    int n = code.length();

    if (n < 5 || n > 8 || code[n - 3] != '-') {
        return false;
    }

    for (int i = 0; i < n - 3; i++) {
        if (code[i] < 'A' || code[i] > 'Z') return false;
    }

    if (code[n - 2] < '0' || code[n - 2] > '9') return false;
    if (code[n - 1] < '0' || code[n - 1] > '9') return false;

    return true;
}

// Пошук найбільшого сеансу
CommLog* findMax(CommLog logs[], int n, TargetBody body) {
    CommLog* max = nullptr;

    for (int i = 0; i < n; i++) {
        if (logs[i].target == body) {
            if (max == nullptr || logs[i].dataMB > max->dataMB) {
                max = &logs[i];
            }
        }
    }

    return max;
}

// Підрахунок даних і сеансів з Марсом
void calculate(CommLog logs[], int n, double& total, int& mars) {
    total = 0;
    mars = 0;

    for (int i = 0; i < n; i++) {
        total += logs[i].dataMB;

        if (logs[i].target == Mars) {
            mars++;
        }
    }
}

int main() {
    int n;
    cout << "Enter n: ";
    cin >> n;

    if (n <= 0) return 0;

    CommLog* logs = new CommLog[n];

    for (int i = 0; i < n; i++) {
        cout << "Code: ";
        cin >> logs[i].code;

        cout << (checkCode(logs[i].code) ? "Correct" : "Incorrect") << endl;

        int choice;
        cout << "Target (0-Moon, 1-Mars, 2-Jupiter, 3-Asteroid): ";
        cin >> choice;

        logs[i].target = (TargetBody)choice;

        cout << "Data MB: ";
        cin >> logs[i].dataMB;
    }

    int choice;
    cout << "Search target (0-Moon, 1-Mars, 2-Jupiter, 3-Asteroid): ";
    cin >> choice;

    CommLog* result = findMax(logs, n, (TargetBody)choice);

    if (result != nullptr) {
        cout << "Largest: " << result->code << endl;
        cout << "Data: " << result->dataMB << endl;
    } else {
        cout << "Not found" << endl;
    }

    double total;
    int mars;

    calculate(logs, n, total, mars);

    cout << "Total data: " << total << endl;
    cout << "Mars sessions: " << mars << endl;

    delete[] logs;

    return 0;
}
