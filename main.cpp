#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_SUBJECTS = 20;

void printFlowchart() {
    cout << "\n==================== STUDY WORKFLOW FLOWCHART ====================\n";
    cout << " [1. Enter Subjects] ---> [2. Set Daily/Target Goals] ---> [3. Log Hours]\n";
    cout << "                                                                    |\n";
    cout << " [5. Display Summary] <--- [4. Compare Goal vs. Actual] <----------+\n";
    cout << "====================================================================\n";
}

void printBarGraph(double percent) {
    const int BAR_WIDTH = 20;
    int filled = static_cast<int>((percent / 100.0) * BAR_WIDTH);
    if (filled < 0) filled = 0;
    if (filled > BAR_WIDTH) filled = BAR_WIDTH;

    cout << "[";
    for (int i = 0; i < BAR_WIDTH; ++i) {
        if (i < filled) {
            cout << "#";
        } else {
            cout << "-";
        }
    }
    cout << "]";
}

void addSubject(string subjects[], double goals[], double completed[], int& count) {
    if (count >= MAX_SUBJECTS) {
        cout << "Maximum subject limit (" << MAX_SUBJECTS << ") reached!\n";
        return;
    }

    cin.ignore();
    cout << "\nEnter subject name: ";
    getline(cin, subjects[count]);

    cout << "Enter target goal hours: ";
    cin >> goals[count];

    cout << "Enter completed hours so far: ";
    cin >> completed[count];

    if (subjects[count].empty() || goals[count] <= 0 || completed[count] < 0) {
        cout << "Invalid input! Subject cannot be empty, goal must be > 0, and completed >= 0.\n";
        return;
    }

    count++;
    cout << "Subject added successfully!\n";
}

void logCompletedHours(const string subjects[], const double goals[], double completed[], int count) {
    if (count == 0) {
        cout << "\nNo subjects available. Please add a subject first.\n";
        return;
    }

    cout << "\n--- Select Subject to Log Hours ---\n";
    for (int i = 0; i < count; ++i) {
        cout << (i + 1) << ". " << subjects[i]
             << " (" << completed[i] << " / " << goals[i] << " hrs)\n";
    }

    int choice;
    double hoursToAdd;

    cout << "Enter subject number: ";
    cin >> choice;

    if (choice < 1 || choice > count) {
        cout << "Invalid subject choice!\n";
        return;
    }

    cout << "Enter hours completed today: ";
    cin >> hoursToAdd;

    if (hoursToAdd <= 0) {
        cout << "Hours must be greater than 0!\n";
        return;
    }

    completed[choice - 1] += hoursToAdd;
    cout << "Updated " << subjects[choice - 1] << " -> "
         << completed[choice - 1] << " / " << goals[choice - 1] << " hrs.\n";
}

void displayProgressSummary(const string subjects[], const double goals[], const double completed[], int count) {
    if (count == 0) {
        cout << "\nNo subjects recorded yet.\n";
        return;
    }

    double totalGoal = 0.0;
    double totalCompleted = 0.0;

    for (int i = 0; i < count; ++i) {
        totalGoal += goals[i];
        totalCompleted += completed[i];
    }

    cout << "\n================ SUBJECT-WISE SUMMARY & BAR GRAPH ================\n";
    cout << left << setw(20) << "Subject"
         << right << setw(7) << "Goal"
         << setw(8) << "Done"
         << setw(8) << "Left"
         << "  " << left << setw(22) << "Progress Bar"
         << right << setw(6) << "Goal%"
         << setw(8) << "Share%"
         << "  Status\n";
    cout << "----------------------------------------------------------------------------------\n";

    for (int i = 0; i < count; ++i) {
        double remaining = goals[i] - completed[i];
        if (remaining < 0.0) {
            remaining = 0.0;
        }

        double goalPercent = (completed[i] / goals[i]) * 100.0;
        if (goalPercent > 100.0) {
            goalPercent = 100.0;
        }

        double sharePercent = (totalCompleted > 0.0) ? (completed[i] / totalCompleted) * 100.0 : 0.0;

        string status = (completed[i] >= goals[i]) ? "Completed" : "In Progress";
        string shortName = (subjects[i].length() > 19) ? subjects[i].substr(0, 19) : subjects[i];

        cout << left << setw(20) << shortName
             << right << setw(7) << fixed << setprecision(1) << goals[i]
             << setw(8) << completed[i]
             << setw(8) << remaining
             << "  ";
        printBarGraph(goalPercent);
        cout << right << setw(5) << setprecision(0) << goalPercent << "%"
             << setw(7) << setprecision(1) << sharePercent << "%"
             << "  " << status << "\n";
    }

    double totalRemaining = totalGoal - totalCompleted;
    if (totalRemaining < 0.0) {
        totalRemaining = 0.0;
    }

    double overallPercent = (totalGoal > 0.0) ? (totalCompleted / totalGoal) * 100.0 : 0.0;
    if (overallPercent > 100.0) {
        overallPercent = 100.0;
    }

    cout << "----------------------------------------------------------------------------------\n";
    cout << "Total Target Goal:     " << fixed << setprecision(1) << totalGoal << " hrs\n";
    cout << "Total Completed Hours: " << totalCompleted << " hrs\n";
    cout << "Total Remaining Hours: " << totalRemaining << " hrs\n";
    cout << "Overall Goal Progress: " << setprecision(1) << overallPercent << "% ";
    printBarGraph(overallPercent);
    cout << "\n==================================================================================\n";
}

int main() {
    string subjects[MAX_SUBJECTS] = {
        "C++ Programming",
        "Python & AI",
        "Data Analytics"
    };
    double goals[MAX_SUBJECTS] = {20.0, 18.0, 15.0};
    double completed[MAX_SUBJECTS] = {15.0, 12.0, 15.0};
    int count = 3;

    int choice;

    do {
        cout << "\n===== STUDENT STUDY PLANNER & PROGRESS TRACKER =====\n";
        cout << "1. Add Subject and Goal Hours\n";
        cout << "2. Log Completed Study Hours\n";
        cout << "3. View Summary, Bar Graph & Time Share\n";
        cout << "4. View Study Execution Flowchart\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number from 1 to 5.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addSubject(subjects, goals, completed, count);
                break;
            case 2:
                logCompletedHours(subjects, goals, completed, count);
                break;
            case 3:
                displayProgressSummary(subjects, goals, completed, count);
                break;
            case 4:
                printFlowchart();
                break;
            case 5:
                cout << "Exiting Study Planner. Stay consistent!\n";
                break;
            default:
                cout << "Please choose a valid option (1-5).\n";
        }
    } while (choice != 5);

    return 0;
}