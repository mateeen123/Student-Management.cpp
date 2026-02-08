#include <iostream>
#include <fstream>
#include <string>
#include <limits> 
using namespace std;

struct Student {
    int id;
    string name;
    float marks[5];
    float percentage;
    float cgpa;
    char grade;
    int attendancePercent;
    string feeStatus;
};

Student s[100];
Student deletedStudent;
int countStudent = 0;
bool deletedFlag = false;


bool login() {
    string user, pass;
    cout << "===== ADMIN LOGIN =====\n";
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    if (user == "admin" && pass == "1234") {
        cout << "Login successful!\n";
        return true;
    } else {
        cout << "\aWrong username or password!\n";
        return false;
    }
}


int getValidInt(string prompt, int min = INT32_MIN, int max = INT32_MAX) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < min || value > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\aInvalid input! Please enter a valid number.\n";
        } else break;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

float getValidFloat(string prompt, float min = 0, float max = 100) {
    float value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < min || value > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\aInvalid input! Enter a number between " << min << " and " << max << ".\n";
        } else break;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

string getValidName(string prompt) {
    string name;
    while (true) {
        cout << prompt;
        getline(cin, name);
        bool valid = true;
        if (name.empty()) valid = false;
        for (char c : name) {
            if (!(isalpha(c) || c == ' ')) { valid = false; break; }
        }
        if (valid) break;
        else cout << "\aInvalid name! Only letters and spaces are allowed.\n";
    }
    return name;
}

string getFeeStatus() {
    string status;
    while (true) {
        cout << "Fee Status (Paid/Unpaid): ";
        getline(cin, status);
        for (auto &c : status) c = tolower(c);
        if (status == "paid" || status == "unpaid") break;
        else cout << "\aInvalid input! Enter Paid or Unpaid.\n";
    }
    return status;
}


void calculateResult(int i) {
    float total = 0;
    for (int j = 0; j < 5; j++) total += s[i].marks[j];

    s[i].percentage = total / 5;

    if (s[i].percentage >= 85) s[i].grade = 'A';
    else if (s[i].percentage >= 70) s[i].grade = 'B';
    else if (s[i].percentage >= 60) s[i].grade = 'C';
    else s[i].grade = 'F';

    s[i].cgpa = s[i].percentage / 25;
}


void addStudent() {
    s[countStudent].id = getValidInt("Enter Student ID: ", 1);

    s[countStudent].name = getValidName("Enter Full Name: ");

    cout << "Enter marks of 5 subjects (0-100):\n";
    for (int j = 0; j < 5; j++)
        s[countStudent].marks[j] = getValidFloat("Subject " + to_string(j + 1) + ": ");

    s[countStudent].attendancePercent = getValidInt("Attendance % (0-100): ", 0, 100);

    s[countStudent].feeStatus = getFeeStatus();

    calculateResult(countStudent);
    countStudent++;

    cout << "Student added successfully!\n";
}


void viewStudents() {
    if (countStudent == 0) {
        cout << "No student record!\n";
        return;
    }

    for (int i = 0; i < countStudent; i++) {
        cout << "\n-------------------------\n";
        cout << "ID: " << s[i].id << "\nName: " << s[i].name;
        cout << "\nPercentage: " << s[i].percentage;
        cout << "\nCGPA: " << s[i].cgpa;
        cout << "\nGrade: " << s[i].grade;
        cout << "\nAttendance: " << s[i].attendancePercent << "%";
        cout << "\nFee: " << s[i].feeStatus << "\n";
    }
}


void searchStudent() {
    int id = getValidInt("Enter ID to search: ");
    for (int i = 0; i < countStudent; i++) {
        if (s[i].id == id) {
            cout << "\nStudent Found: " << s[i].name << endl;
            return;
        }
    }
    cout << "\aStudent not found!\n";
}


void deleteStudent() {
    int id = getValidInt("Enter ID to delete: ");
    for (int i = 0; i < countStudent; i++) {
        if (s[i].id == id) {
            deletedStudent = s[i];
            deletedFlag = true;
            for (int j = i; j < countStudent - 1; j++) s[j] = s[j + 1];
            countStudent--;
            cout << "Deleted successfully!\n";
            return;
        }
    }
    cout << "\aID not found!\n";
}

void undoDelete() {
    if (deletedFlag) {
        s[countStudent] = deletedStudent;
        countStudent++;
        deletedFlag = false;
        cout << "Undo successful!\n";
    } else cout << "Nothing to undo!\n";
}


void topper() {
    if (countStudent == 0) return;

    float max = 0;
    int index = 0;
    for (int i = 0; i < countStudent; i++)
        if (s[i].percentage > max) { max = s[i].percentage; index = i; }

    cout << "Topper: " << s[index].name << " " << max << "%\n";
}

void attendanceAlert() {
    for (int i = 0; i < countStudent; i++)
        if (s[i].attendancePercent < 75)
            cout << "Low attendance: " << s[i].name << endl;
}

void scholarship() {
    for (int i = 0; i < countStudent; i++)
        if (s[i].percentage > 85)
            cout << "Scholarship Eligible: " << s[i].name << endl;
}

void performance() {
    for (int i = 0; i < countStudent; i++)
        if (s[i].cgpa < 2)
            cout << "Poor performance: " << s[i].name << endl;
}

void resultCard() {
    int id = getValidInt("Enter ID: ");
    for (int i = 0; i < countStudent; i++) {
        if (s[i].id == id) {
            cout << "\nRESULT CARD\n";
            cout << "Name: " << s[i].name;
            cout << "\nPercentage: " << s[i].percentage;
            cout << "\nGrade: " << s[i].grade << endl;
            return;
        }
    }
    cout << "\aStudent not found!\n";
}


void saveFile() {
    ofstream file("students.txt");
    for (int i = 0; i < countStudent; i++)
        file << s[i].id << " " << s[i].name << " " << s[i].percentage << " " << s[i].cgpa << "\n";
    file.close();
    cout << "Data saved to students.txt\n";
}


int main() {
    if (!login()) return 0;

    int choice;
    do {
        cout << "\n===== MENU =====\n";
        cout << "1 Add Student\n2 View Students\n3 Search Student\n4 Delete Student\n";
        cout << "5 Undo Delete\n6 Topper\n7 Attendance Alert\n8 Scholarship Checker\n";
        cout << "9 Performance Analysis\n10 Result Card\n11 Save File\n12 Exit\n";
        choice = getValidInt("Enter choice: ", 1, 12);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: undoDelete(); break;
            case 6: topper(); break;
            case 7: attendanceAlert(); break;
            case 8: scholarship(); break;
            case 9: performance(); break;
            case 10: resultCard(); break;
            case 11: saveFile(); break;
        }
    } while (choice != 12);

    return 0;
}



