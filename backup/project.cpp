#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

class student {
    int rollno;
    string name;
    int p_marks, c_marks, m_marks, e_marks, cs_marks;
    float per;
    char grade;

  void calculate() {
        per = (p_marks + c_marks + m_marks + e_marks + cs_marks) / 5.0;
        if (per >= 90)
            grade = 'A';
        else if (per >= 80 && per < 90)
            grade = 'B';
        else if (per >= 70 && per < 80)
            grade = 'C';
        else if (per >= 60 && per < 70)
            grade = 'D';
        else if (per >= 50 && per < 60)
            grade = 'E';
        else
            grade = 'F';
    }

public:
    void getdata() {
        cout << "\nEnter The roll number of student: ";
        cin >> rollno;
        cin.ignore();  // To consume the newline character left by cin
        cout << "\nEnter The Name of student: ";
        getline(cin, name);
        cout << "\nEnter The marks in AEC out of 100: ";
        cin >> p_marks;
        cout << "\nEnter The marks in DSA out of 100: ";
        cin >> c_marks;
        cout << "\nEnter The marks in Maths 3 out of 100: ";
        cin >> m_marks;
        cout << "\nEnter The marks in ST out of 100: ";
        cin >> e_marks;
        cout << "\nEnter The marks in DLD out of 100: ";
        cin >> cs_marks;
        calculate();
    }

    void showdata() const {
        cout << "\nRoll number of student: " << rollno;
        cout << "\nName of student: " << name;
        cout << "\nMarks in Physics: " << p_marks;
        cout << "\nMarks in Chemistry: " << c_marks;
        cout << "\nMarks in Maths: " << m_marks;
        cout << "\nMarks in English: " << e_marks;
        cout << "\nMarks in Computer Science: " << cs_marks;
        cout << "\nPercentage of student is: " << fixed << setprecision(2) << per;
        cout << "\nGrade of student is: " << grade;
    }

    void show_tabular() const {
        cout << rollno << setw(12) << name << setw(10) << p_marks << setw(3) << c_marks
             << setw(3) << m_marks << setw(3) << e_marks << setw(3) << cs_marks
             << setw(6) << fixed << setprecision(2) << per << " " << grade << endl;
    }

    int retrollno() const {
        return rollno;
    }
};

// Global declaration for stream object and student object
fstream fp;
student st;

// Function to write student data to a file
// Function to write student data to a file
// Function to write student data to a file
// Function to write student data to a file
// Function to write student data to a file
void write_student() {
    int flag = 0;
    student s;
    st.getdata(); // Call st.getdata() before the roll number check
    fp.open("student.dat", ios::in);
    if (fp) {
        while (fp.read(reinterpret_cast<char*>(&s), sizeof(student))) {
            if (s.retrollno() == st.retrollno()) {
                cout << "\n\nRoll number already exists.";
                cout << "\n\nPlease try again.";
                flag = 1;
                break;
            }
        }
        fp.close();
    }
    if (!flag) {
        fp.open("student.dat", ios::app);
        fp.write(reinterpret_cast<char*>(&st), sizeof(student));
        fp.close();
        cout << "\n\nStudent record has been created.";
    }
    cin.ignore();
    cin.get();  // Pause for user to press a key
}
// Function to display all records
void display_all() {
    cout << "\n\n\n\t\tDISPLAY ALL RECORDS\n\n";
    fp.open("student.dat", ios::in);
    if (!fp) {
        cout << "ERROR! File could not be opened. Please create a file first";
        cin.ignore();
        cin.get();
        return;
    }
    while (fp.read(reinterpret_cast<char*>(&st), sizeof(student))) {
        st.showdata();
        cout << "\n\n====================================\n";
    }
    fp.close();
    cin.ignore();
    cin.get();
}

// Function to display a specific student record
void display_sp(int n) {
    bool found = false;
    fp.open("student.dat", ios::in);
    if (!fp) {
        cout << "ERROR! File could not be opened. Please create a file first";
        cin.ignore();
        cin.get();
        return;
    }
    while (fp.read(reinterpret_cast<char*>(&st), sizeof(student))) {
        if (st.retrollno() == n) {
            st.showdata();
            found = true;
        }
    }
    fp.close();
    if (!found)
        cout << "\n\nRecord not found.";
    cin.ignore();
    cin.get();
}

// Function to modify a student's record
void modify_student() {
    int no;
    bool found = false;
    cout << "\n\n\tTo Modify ";
    cout << "\n\n\tPlease Enter The roll number of the student: ";
    cin >> no;
    fp.open("student.dat", ios::in | ios::out);
    if (!fp) {
        cout << "ERROR! File could not be opened. Please create a file first";
        cin.ignore();
        cin.get();
        return;
    }
    while (!fp.eof() && found == false) {
        fp.read(reinterpret_cast<char*>(&st), sizeof(student));
        if (st.retrollno() == no) {
            st.showdata();
            cout << "\n\nPlease enter the new details of the student" << endl;
            st.getdata();
            int pos = -1 * static_cast<int>(sizeof(st));
            fp.seekp(pos, ios::cur);
            fp.write(reinterpret_cast<char*>(&st), sizeof(student));
            cout << "\n\n\t Record Updated";
            found = true;
        }
    }
    fp.close();
    if (!found)
        cout << "\n\n Record Not Found ";
    cin.ignore();
    cin.get();
}

// Function to delete a student record
void delete_student() {
    int no;
    cout << "\n\n\n\tDelete Record";
    cout << "\n\nPlease Enter The roll number of student You Want To Delete: ";
    cin >> no;
    fp.open("student.dat", ios::in | ios::out);
    if (!fp) {
        cout << "ERROR! File could not be opened. Please create a file first";
        cin.ignore();
        cin.get();
        return;
    }
    fstream fp2;
    fp2.open("Temp.dat", ios::out);
    while (fp.read(reinterpret_cast<char*>(&st), sizeof(student))) {
        if (st.retrollno() != no) {
            fp2.write(reinterpret_cast<char*>(&st), sizeof(student));
        }
    }
    fp2.close();
    fp.close();
    remove("student.dat");
    rename("Temp.dat", "student.dat");
    cout << "\n\n\tRecord Deleted";
    cin.ignore();
    cin.get();
}

// Function to display class results
void class_result() {
    cout << "\n\n\t\tALL STUDENTS RESULT\n\n";
    fp.open("student.dat", ios::in);
    if (!fp) {
        cout << "ERROR!!! File could not be opened. Go to Entry Menu to create a File\n\n";
        return;
    }
    cout << "====================================================\n";
    cout << "Roll No. Name       AEC DSA M3 ST DLD  Average  Grade\n";
    cout << "====================================================\n";
    while (fp.read(reinterpret_cast<char*>(&st), sizeof(student))) {
        st.show_tabular();
    }
    fp.close();
    cin.ignore();
    cin.get();
}

// Function to display the result menu
void result() {
    int ans, rno;
    cout << "\n\n\nRESULT MENU";
    cout << "\n\n1. Class Result\n2. Student Report Card\n3. Back to Main Menu";
    cout << "\n\nEnter Choice (1/2): ";
    cin >> ans;
    switch (ans) {
    case 1:
        class_result();
        break;
    case 2:
        
            cout << "\n\nEnter Roll Number Of Student: ";
            cin >> rno;
            display_sp(rno);
           
        
            break;
    case 3:
        break;
    default:
        cout << "\a";
    }
}

// Function to display the entry menu
void entry_menu() {
    char ch2;
    cout << "\n\n\n\tENTRY MENU";
    cout << "\n1. CREATE STUDENT RECORD";
    cout << "\n2. DISPLAY ALL STUDENT RECORDS";
    cout << "\n3. SEARCH STUDENT RECORD ";
    cout << "\n4. MODIFY STUDENT RECORD";
    cout << "\n5. DELETE STUDENT RECORD";
    cout << "\n6. BACK TO MAIN MENU";
    cout << "\n\nPlease Enter Your Choice (1-6): ";
    cin >> ch2;
    switch (ch2) {
    case '1':
        write_student();
        break;
    case '2':
        display_all();
        break;
    case '3': {
        int num;
        cout << "\n\nPlease Enter The roll number: ";
        cin >> num;
        display_sp(num);
        break;
    }
    case '4':
        modify_student();
        break;
    case '5':
        delete_student();
        break;
    case '6':
        break;
    default:
        cout << "\a";
        entry_menu();
    }
}

// Main function
int main() {
    char ch;
    
    do {
        cout << "\n\n\n\tMAIN MENU";
        cout << "\n1. RESULT MENU";
        cout << "\n2. ENTRY/EDIT MENU";
        cout << "\n3. EXIT";
        cout << "\n\nPlease Select Your Option (1-3): ";
        cin >> ch;
        switch (ch) {
        case '1':
            result();
            break;
        case '2':
            entry_menu();
            break;
        case '3':
            exit(0);
        default:
            cout << "\a";
        }
    } while (ch != '3');
    return 0;
}