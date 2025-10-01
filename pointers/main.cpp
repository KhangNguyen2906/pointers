#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <string>
#include <utility>
using namespace std;

struct Student
{
    string name_;
    string birth_day_;
};

// Prints the given student and preceding text if such is given.
void print(Student* student, const string& pre_text = "")
{
    cout << pre_text;
    if(student)
    {
        cout << student->name_ << " --- " << student->birth_day_ << endl;
    }
    else
    {
        cout << "None" << endl;
    }
}
void find_same(const vector<Student*>& program1, const vector<Student*>& program2){
    vector<Student*> same_student;
    for (const auto pstudents:program1){
        if(pstudents == nullptr){
            continue;
        }
        if(find(program2.begin(), program2.end(), pstudents) != program2.end() && pstudents!=nullptr){
            same_student.push_back(pstudents);
        }
    }
    for (Student* student: same_student){
        cout << "* Same student in two courses: ";
        print(student);
    }
}

void find_identical(const vector<Student*>& program){
    map<pair<string, string>, int> appear_time;
    for(Student* student:program){
        if(student == nullptr){
            continue;
        }
        pair<string,string> key = {student->name_, student->birth_day_};
        if(appear_time.find(key) != appear_time.end()){
            appear_time[key] += 1;
        }else{
            appear_time[key] = 1;
        }
    }
    vector<pair<string, string>> identical_student;
    for(const auto& entry: appear_time){
        if(entry.second>=2){
            identical_student.push_back(entry.first);
        }
    }
    if(identical_student.empty()){
        return;
    }
    if (!appear_time.empty()){
        for(const auto& entry: appear_time){
            if(entry.second >=2){
                cout<<"* Identical students in a course: ";
                cout<<entry.first.first << " --- " << entry.first.second <<endl;
            }
        }
    }

}

Student* find_first_occurrence(const string& name, const string& birth_date, const vector<Student*> program){
    Student* student_found = nullptr;
    for(Student* student: program){
        if (student == nullptr){
            continue;
        }
        else if(student->name_ == name && student->birth_day_ == birth_date){
            student_found = student;
            return student_found;
        }
    }
    return nullptr;
}
// TODO: Write the new functions here

// Don't remove! Needed for tests.
#ifndef POINTERS_TEST
#define POINTERS_TEST
// Don't remove! Needed for tests.

// Main function (an example test case)
int main()
{
    // Students
    Student stud1{"Mortti", "2001-01-01"};
    Student stud2{"Vertti", "2002-02-02"};
    Student stud3{"Mortti", "2001-01-01"};

    // Assigning students to courses
    vector<Student*> prog1 = {nullptr, &stud1, &stud2};
    vector<Student*> prog2 = {&stud1, &stud2, nullptr, &stud3};
    vector<Student*> prog3 = {&stud1, &stud3};

    // Different seaches
    cout << "Seaching for same students from two different courses" << endl;
    find_same(prog1, prog2);

    cout << endl << "Searching for identical students from a course" << endl;
    find_identical(prog3);

    cout << endl << "Searching for a certain student from a course" << endl;
    Student* wanted = find_first_occurrence("Mortti", "2001-01-01", prog1);
    print(wanted, "* ");
    wanted = find_first_occurrence("Mortti", "2002-02-02", prog1);
    print(wanted, "* ");

    return EXIT_SUCCESS;
}

// Don't remove! Needed for tests.
#endif //POINTERS_TEST
// Don't remove! Needed for tests.
