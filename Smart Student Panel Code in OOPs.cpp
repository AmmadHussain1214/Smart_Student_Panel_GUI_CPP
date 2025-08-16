#include<iostream>
#include<vector>
using namespace std;

class Student {

    int rollno, age;
    string name;

public:
    Student(int stdId, string stdName, int stdAge) {
        rollno = stdId;
        name = stdName;
        age = stdAge;
        cout<<"\t\t-----Student Added-----"<<endl;
    }

    void setRollno(int stdId) {
        rollno = stdId;
    }
    int getRollno() {
        return rollno;
    }
    void setName(string stdName) {
        name = stdName;
    }
    string getName() {
        return name;
    }
    void setAge(int stdAge) {
        age = stdAge;
    }
    int getAge() {
        return age;
    }
    void displayStudent() {
        cout << "Roll No : " << rollno << endl;
        cout << "Name    : " << name << endl;
        cout << "Age     : " << age << endl;
    }
};


void updateStudent(vector<Student>& students) {
    int rollno;
    bool found = false;
    int choice;

    cout << "\t\tEnter Roll no to Update Record: ";
    cin>>rollno;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].getRollno() == rollno) {
            found = true;

            cout << "\t\t---Student Found---" << endl;
            cout << "\t\t1. Update Rollno" << endl;
            cout << "\t\t2. Update Name" << endl;
            cout << "\t\t3. Update Age" << endl;
            cout << "\t\tEnter Your Choice: ";
            cin >> choice;
            cout<<"\t\t-----Record Being Updated-----"<<endl;

            switch (choice) {
                case 1: {
                    int newRollno;
                    cout << "\t\tEnter New Rollno: ";
                    cin >> newRollno;
                    students[i].setRollno(newRollno);
                    break;
                }
                case 2: {
                    string newName;
                    cout << "\t\tEnter New Name: ";
                    cin.ignore();
                    getline(cin, newName);
                    students[i].setName(newName);
                    break;
                }
                case 3: {
                    int newAge;
                    cout << "\t\tEnter New Age: ";
                    cin >> newAge;
                    students[i].setAge(newAge);
                    break;
                }
                default:
                    cout << "\t\tInvalid Choice" << endl;
            }
            break;
        }
    }
    if (!found) {
        cout << "\t\t---Record Not Found---" << endl;
    }
}


void SearchStudent(vector<Student>& students) {
    int rollno;
    cout << "\t\tEnter Rollno: ";
    cin >> rollno;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].getRollno() == rollno) {
            cout << "\t\t---Student Found---" << endl;
            students[i].displayStudent();
            return;
        }
    }
    cout << "\t\t---Record Not Found---" << endl;
}


void DisplayAllStudent(vector<Student>& students) {
    if (students.empty()) {
        cout << "\t\t---No Student Found---" << endl;
        return;
    }
    for (int i = 0; i < students.size(); i++) {
        students[i].displayStudent();
        cout << endl;
    }
}


void addNewStudent(vector<Student>& students) {
    int rollno, age;
    string name;
    cout << "Enter Rollno: ";
    cin >> rollno;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].getRollno() == rollno) {
            cout << "\t\tStudent Already Exists" << endl;
            return;
        }
    }

    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter Age: ";
    cin >> age;

    Student newStudent(rollno, name, age);
    students.push_back(newStudent);
    cout << "\t\t---Student Added Successfully---" << endl;
}


void deleteStudent(vector<Student>& students) {
    int rollno;
    cout << "Enter Roll no to Delete: ";
    cin>> rollno;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].getRollno() == rollno) {
            students.erase(students.begin() + i);
            cout << "\t\t---Student Removed Successfully---" << endl;
            return;
        }
    }
    cout << "\t\t---Student Not Found---" << endl;
}

int main() {
    vector<Student> students;
    char choice;

    do {
        system("cls");
        int op;
        cout << "\n\t\t--------------------------------";
        cout << "\n\t\t*** Smart Student Panel  ***";
        cout << "\n\t\t--------------------------------";
        cout << "\n\t\t1. Add New Student";
        cout << "\n\t\t2. Display All Students";
        cout << "\n\t\t3. Search Student";
        cout << "\n\t\t4. Update Student";
        cout << "\n\t\t5. Delete Student";
        cout << "\n\t\t6. Exit";
        cout << "\n\t\tEnter Your Choice: ";
        cin >> op;

        switch (op) {
            case 1:
                addNewStudent(students);
                break;
            case 2:
                DisplayAllStudent(students);
                break;
            case 3:
                SearchStudent(students);
                break;
            case 4:
                updateStudent(students);
                break;
            case 5:
                deleteStudent(students);
                break;
            case 6:
                cout << "\t\tExiting Program..." << endl;
                return 0;
            default:
                cout << "\t\tInvalid Choice" << endl;
        }

        cout << "\n\t\tDo You Want to Continue [y/n]?: ";
        cin >> choice;

    } while (choice == 'y' || choice == 'n');

    return 0;
}
