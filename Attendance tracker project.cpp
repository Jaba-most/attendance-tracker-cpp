#include <iostream>
#include <vector>
#include <map>
#include <fstream>
using namespace std;

struct Student {
    string id;
    string name;
    int present = 0;
    int total = 0;
};

vector<Student> students;
map<string, vector<bool>> attendance; // date -> attendance record

void addStudents() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        Student s;

        cout << "\nEnter student ID: ";
        getline(cin, s.id);

        cout << "Enter student name: ";
        getline(cin, s.name);

        students.push_back(s);
    }

    cout << "\nStudents added successfully.\n";
}

void markAttendance() {
    if (students.empty()) {
        cout << "No students found. Add students first.\n";
        return;
    }

    string date;
    cout << "Enter date (YYYY-MM-DD): ";
    cin >> date;

    vector<bool> record;

    cout << "\nMark attendance:\n";

    for (int i = 0; i < students.size(); i++) {
        char status;
        cout << students[i].id << " | " << students[i].name << " present? (y/n): ";
        cin >> status;

        bool isPresent = (status == 'y' || status == 'Y');
        record.push_back(isPresent);

        students[i].total++;
        if (isPresent) students[i].present++;
    }

    attendance[date] = record;
    cout << "Attendance recorded for " << date << ".\n";
}

void showDates() {
    if (attendance.empty()) {
        cout << "No attendance dates recorded yet.\n";
        return;
    }

    cout << "\nRecorded Attendance Dates:\n";
    for (auto &entry : attendance) {
        cout << entry.first << endl;
    }
}

void showReport() {
    if (students.empty()) {
        cout << "No students available.\n";
        return;
    }

    cout << "\nAttendance Summary\n";
    cout << "-------------------\n";

    for (auto &s : students) {
        double percent = (s.total == 0) ? 0 : (double)s.present / s.total * 100;

        cout << s.id << " | " << s.name << " | ";
        cout << percent << "%";

        if (percent < 75) {
            cout << "  DEFAULTER";
        }

        cout << endl;
    }
}

void exportReport() {
    ofstream file("attendance_report.txt");

    file << "Attendance Summary\n";
    file << "-------------------\n";

    for (auto &s : students) {
        double percent = (s.total == 0) ? 0 : (double)s.present / s.total * 100;

        file << s.id << " | " << s.name << " | ";
        file << percent << "%";

        if (percent < 75) {
            file << "  DEFAULTER";
        }

        file << endl;
    }

    file.close();
    cout << "Report exported to attendance_report.txt\n";
}

int main() {
    int choice;

    do {
        cout << "\n====== Attendance Tracker ======\n";
        cout << "1. Add Students\n";
        cout << "2. Mark Attendance\n";
        cout << "3. View Attendance Report\n";
        cout << "4. Show Attendance Dates\n";
        cout << "5. Export Report\n";
        cout << "6. Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudents();
                break;
            case 2:
                markAttendance();
                break;
            case 3:
                showReport();
                break;
            case 4:
                showDates();
                break;
            case 5:
                exportReport();
                break;
            case 6:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    return 0;
}
