#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;

class Student {
private:
    string name;
    int rollNumber;
    string department;
    double gpa;
    string contactInfo;

public:
    Student() {}
    Student(string n, int r, string d, double g, string c)
        : name(n), rollNumber(r), department(d), gpa(g), contactInfo(c) {}

    // Getters and Setters
    string getName() const { return name; }
    int getRollNumber() const { return rollNumber; }
    string getDepartment() const { return department; }
    double getGPA() const { return gpa; }
    string getContact() const { return contactInfo; }

    void setName(string n) { name = n; }
    void setDepartment(string d) { department = d; }
    void setGPA(double g) { gpa = g; }
    void setContact(string c) { contactInfo = c; }

    // Convert to string for file storage
    string toString() const {
        return name + "," + to_string(rollNumber) + "," + department + "," +
               to_string(gpa) + "," + contactInfo + "\n";
    }

    // Load student from comma-separated line
    static Student fromString(const string& line) {
        Student s;
        string temp;
        vector<string> tokens;
        for (char ch : line) {
            if (ch == ',') {
                tokens.push_back(temp);
                temp.clear();
            } else temp += ch;
        }
        tokens.push_back(temp);
        if (tokens.size() == 5) {
            s.name = tokens[0];
            s.rollNumber = stoi(tokens[1]);
            s.department = tokens[2];
            s.gpa = stod(tokens[3]);
            s.contactInfo = tokens[4];
        }
        return s;
    }

    void display() const {
        cout << left << setw(15) << name
             << setw(10) << rollNumber
             << setw(15) << department
             << setw(10) << fixed << setprecision(2) << gpa
             << setw(20) << contactInfo << endl;
    }
};

class StudentManager {
private:
    vector<Student> students;
    const string filename = "students.txt";

    void loadFromFile() {
        students.clear();
        ifstream file(filename);
        string line;
        while (getline(file, line)) {
            if (!line.empty())
                students.push_back(Student::fromString(line));
        }
        file.close();
    }

    void saveToFile() {
        ofstream file(filename, ios::trunc);
        for (const auto& s : students) {
            file << s.toString();
        }
        file.close();
    }

public:
    StudentManager() {
        loadFromFile();
    }

    bool rollExists(int roll) {
        for (auto& s : students)
            if (s.getRollNumber() == roll)
                return true;
        return false;
    }

    void addStudent() {
        string name, dept, contact;
        int roll;
        double gpa;

        cout << "Enter Roll Number: ";
        cin >> roll;
        if (rollExists(roll)) {
            cout << "Error: Roll Number already exists.\n";
            return;
        }

        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Department: ";
        getline(cin, dept);
        cout << "Enter GPA: ";
        cin >> gpa;
        cin.ignore();
        cout << "Enter Contact Info: ";
        getline(cin, contact);

        students.emplace_back(name, roll, dept, gpa, contact);
        saveToFile();
        cout << "Student added successfully!\n";
    }

    void viewAll() {
        if (students.empty()) {
            cout << "No records found.\n";
            return;
        }
        cout << left << setw(15) << "Name"
             << setw(10) << "RollNo"
             << setw(15) << "Department"
             << setw(10) << "GPA"
             << setw(20) << "Contact Info" << endl;
        cout << string(70, '-') << endl;
        for (auto& s : students)
            s.display();
    }

    void viewByRoll() {
        int roll;
        cout << "Enter Roll Number: ";
        cin >> roll;
        for (auto& s : students) {
            if (s.getRollNumber() == roll) {
                cout << "\nStudent Details:\n";
                s.display();
                return;
            }
        }
        cout << "No student found with that Roll Number.\n";
    }

    void updateStudent() {
        int roll;
        cout << "Enter Roll Number to update: ";
        cin >> roll;
        for (auto& s : students) {
            if (s.getRollNumber() == roll) {
                double gpa;
                string contact;
                cout << "Enter new GPA: ";
                cin >> gpa;
                cin.ignore();
                cout << "Enter new Contact Info: ";
                getline(cin, contact);

                s.setGPA(gpa);
                s.setContact(contact);
                saveToFile();
                cout << "Record updated successfully.\n";
                return;
            }
        }
        cout << "Record not found.\n";
    }

    void deleteStudent() {
        int roll;
        cout << "Enter Roll Number to delete: ";
        cin >> roll;
        auto it = remove_if(students.begin(), students.end(),
                            [roll](Student& s) { return s.getRollNumber() == roll; });
        if (it != students.end()) {
            students.erase(it, students.end());
            saveToFile();
            cout << "Record deleted successfully.\n";
        } else {
            cout << "Record not found.\n";
        }
    }

    void searchByNameOrDept() {
        cin.ignore();
        string query;
        cout << "Enter Name or Department to search: ";
        getline(cin, query);

        bool found = false;
        for (auto& s : students) {
            if (s.getName() == query || s.getDepartment() == query) {
                if (!found) {
                    cout << left << setw(15) << "Name"
                         << setw(10) << "RollNo"
                         << setw(15) << "Department"
                         << setw(10) << "GPA"
                         << setw(20) << "Contact Info" << endl;
                    cout << string(70, '-') << endl;
                }
                s.display();
                found = true;
            }
        }
        if (!found)
            cout << "No matching record found.\n";
    }

    void sortRecords() {
        int choice;
        cout << "Sort by: 1. GPA  2. Roll Number\nChoice: ";
        cin >> choice;
        if (choice == 1)
            sort(students.begin(), students.end(),
                 [](Student& a, Student& b) { return a.getGPA() > b.getGPA(); });
        else
            sort(students.begin(), students.end(),
                 [](Student& a, Student& b) { return a.getRollNumber() < b.getRollNumber(); });

        saveToFile();
        cout << "Records sorted successfully.\n";
        viewAll();
    }
};

int main() {
    StudentManager sm;
    int choice;
    do {
        cout << "\n===== Student Record Management System =====\n";
        cout << "1. Add New Student\n";
        cout << "2. View All Students\n";
        cout << "3. View Student by Roll Number\n";
        cout << "4. Update Student Information\n";
        cout << "5. Delete Student Record\n";
        cout << "6. Search by Name or Department\n";
        cout << "7. Sort Records\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: sm.addStudent(); break;
            case 2: sm.viewAll(); break;
            case 3: sm.viewByRoll(); break;
            case 4: sm.updateStudent(); break;
            case 5: sm.deleteStudent(); break;
            case 6: sm.searchByNameOrDept(); break;
            case 7: sm.sortRecords(); break;
            case 0: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}

