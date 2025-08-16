#include <windows.h>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
using namespace std;

// ------------------------- Your OOP Code -------------------------
class Student {
private:
    int rollno, age;
    string name;

public:
    Student(int stdId, string stdName, int stdAge) {
        rollno = stdId;
        name = stdName;
        age = stdAge;
    }

    void setRollno(int stdId) { rollno = stdId; }
    int getRollno() { return rollno; }
    void setName(string stdName) { name = stdName; }
    string getName() { return name; }
    void setAge(int stdAge) { age = stdAge; }
    int getAge() { return age; }

    string displayStudent() {
        stringstream ss;
        ss << "Roll No: " << rollno << "\r\n";
        ss << "Name   : " << name << "\r\n";
        ss << "Age    : " << age << "\r\n";
        return ss.str();
    }
};

// ------------------------- Global Data -------------------------
vector<Student> students;

HWND hRoll, hName, hAge, hOutput, hSearch, hUpdateChoice;

// ------------------------- Helper Functions -------------------------
void ClearInputs() {
    SetWindowText(hRoll, "");
    SetWindowText(hName, "");
    SetWindowText(hAge, "");
    SetWindowText(hSearch, "");
    SetWindowText(hUpdateChoice, "");
    SetWindowText(hOutput, "");
}

string GetWindowString(HWND hwnd) {
    char buffer[256];
    GetWindowText(hwnd, buffer, 256);
    return string(buffer);
}

void AddStudent(HWND hwnd) {
    int roll = stoi(GetWindowString(hRoll));
    string name = GetWindowString(hName);
    int age = stoi(GetWindowString(hAge));

    for (auto& s : students) {
        if (s.getRollno() == roll) {
            MessageBox(hwnd, "Student Already Exists!", "Error", MB_OK | MB_ICONERROR);
            return;
        }
    }

    students.push_back(Student(roll, name, age));
    MessageBox(hwnd, "Student Added Successfully!", "Success", MB_OK | MB_ICONINFORMATION);
    ClearInputs();
}

void DisplayAll() {
    stringstream ss;
    if (students.empty()) {
        ss << "No students found.\r\n";
    } else {
        for (auto& s : students) {
            ss << s.displayStudent() << "\r\n";
        }
    }
    SetWindowText(hOutput, ss.str().c_str());
}

void SearchStudent(HWND hwnd) {
    int roll = stoi(GetWindowString(hSearch));
    for (auto& s : students) {
        if (s.getRollno() == roll) {
            SetWindowText(hOutput, s.displayStudent().c_str());
            return;
        }
    }
    MessageBox(hwnd, "Student Not Found!", "Search", MB_OK | MB_ICONEXCLAMATION);
}

void DeleteStudent(HWND hwnd) {
    int roll = stoi(GetWindowString(hSearch));
    auto it = remove_if(students.begin(), students.end(), [roll](Student& s) {
        return s.getRollno() == roll;
    });
    if (it != students.end()) {
        students.erase(it, students.end());
        MessageBox(hwnd, "Student Deleted Successfully!", "Deleted", MB_OK | MB_ICONINFORMATION);
    } else {
        MessageBox(hwnd, "Student Not Found!", "Error", MB_OK | MB_ICONEXCLAMATION);
    }
    ClearInputs();
}

void UpdateStudent(HWND hwnd) {
    int roll = stoi(GetWindowString(hSearch));
    string choice = GetWindowString(hUpdateChoice);
    for (auto& s : students) {
        if (s.getRollno() == roll) {
            if (choice == "1") {
                int newRoll = stoi(GetWindowString(hRoll));
                s.setRollno(newRoll);
                MessageBox(hwnd, "Roll No Updated!", "Updated", MB_OK | MB_ICONINFORMATION);
            } else if (choice == "2") {
                string newName = GetWindowString(hName);
                s.setName(newName);
                MessageBox(hwnd, "Name Updated!", "Updated", MB_OK | MB_ICONINFORMATION);
            } else if (choice == "3") {
                int newAge = stoi(GetWindowString(hAge));
                s.setAge(newAge);
                MessageBox(hwnd, "Age Updated!", "Updated", MB_OK | MB_ICONINFORMATION);
            } else {
                MessageBox(hwnd, "Invalid Choice! Use 1, 2, or 3.", "Error", MB_OK | MB_ICONERROR);
            }
            ClearInputs();
            return;
        }
    }
    MessageBox(hwnd, "Student Not Found!", "Error", MB_OK | MB_ICONEXCLAMATION);
}

// ------------------------- WinAPI Code -------------------------
LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_COMMAND:
        switch (wp) {
        case 1: AddStudent(hwnd); break;
        case 2: DisplayAll(); break;
        case 3: SearchStudent(hwnd); break;
        case 4: UpdateStudent(hwnd); break;
        case 5: DeleteStudent(hwnd); break;
        case 6: PostQuitMessage(0); break;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default: return DefWindowProc(hwnd, msg, wp, lp);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR args, int nCmdShow) {
    WNDCLASSW wc = { 0 };
    wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hInstance = hInst;
    wc.lpszClassName = L"StudentWin";
    wc.lpfnWndProc = WindowProcedure;

    if (!RegisterClassW(&wc)) return -1;

    HWND hwnd = CreateWindowW(L"StudentWin", L"Student Management System", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        100, 100, 650, 600, NULL, NULL, NULL, NULL);

    CreateWindowW(L"static", L"Roll No:", WS_VISIBLE | WS_CHILD, 20, 20, 70, 20, hwnd, NULL, NULL, NULL);
    hRoll = CreateWindowW(L"edit", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 90, 20, 150, 20, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"static", L"Name:", WS_VISIBLE | WS_CHILD, 20, 50, 70, 20, hwnd, NULL, NULL, NULL);
    hName = CreateWindowW(L"edit", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 90, 50, 150, 20, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"static", L"Age:", WS_VISIBLE | WS_CHILD, 20, 80, 70, 20, hwnd, NULL, NULL, NULL);
    hAge = CreateWindowW(L"edit", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 90, 80, 150, 20, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"static", L"Search/Update:", WS_VISIBLE | WS_CHILD, 20, 120, 140, 20, hwnd, NULL, NULL, NULL);
    hSearch = CreateWindowW(L"edit", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 130, 120, 100, 20, hwnd, NULL, NULL, NULL);
    CreateWindowW(L"static", L"(Enter Roll No to Search or Update)", WS_VISIBLE | WS_CHILD, 235, 120, 250, 20, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"static", L"Update Choice:", WS_VISIBLE | WS_CHILD, 20, 150, 200, 20, hwnd, NULL, NULL, NULL);
    hUpdateChoice = CreateWindowW(L"edit", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 130, 150, 100, 20, hwnd, NULL, NULL, NULL);
    CreateWindowW(L"static", L"(Enter 1 for Roll No, 2 for Name, 3 for Age)", WS_VISIBLE | WS_CHILD, 235, 150, 300, 20, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"button", L"Add", WS_VISIBLE | WS_CHILD, 20, 190, 80, 30, hwnd, (HMENU)1, NULL, NULL);
    CreateWindowW(L"button", L"Display All", WS_VISIBLE | WS_CHILD, 110, 190, 80, 30, hwnd, (HMENU)2, NULL, NULL);
    CreateWindowW(L"button", L"Search", WS_VISIBLE | WS_CHILD, 200, 190, 80, 30, hwnd, (HMENU)3, NULL, NULL);
    CreateWindowW(L"button", L"Update", WS_VISIBLE | WS_CHILD, 290, 190, 80, 30, hwnd, (HMENU)4, NULL, NULL);
    CreateWindowW(L"button", L"Delete", WS_VISIBLE | WS_CHILD, 380, 190, 80, 30, hwnd, (HMENU)5, NULL, NULL);
    CreateWindowW(L"button", L"Exit", WS_VISIBLE | WS_CHILD, 470, 190, 80, 30, hwnd, (HMENU)6, NULL, NULL);

    hOutput = CreateWindowW(L"edit", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL,
        20, 240, 600, 300, hwnd, NULL, NULL, NULL);

    MSG msg = { 0 };
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
