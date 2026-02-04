#include <iostream>
using namespace std;

#define MAX 100

// ================= Person (Abstract) =================
class Person {
protected:
    string name;
    int age;
    string gender;

public:
    Person(string n="", int a=0, string g="")
        : name(n), age(a), gender(g) {}

    virtual void print() const = 0; // Pure virtual
};

// ================= Student =================
class Student : public Person {
private:
    int studentID;
    double gpa;

public:
    Student(string n="", int a=0, string g="", int id=0, double gp=0)
        : Person(n,a,g), studentID(id), gpa(gp) {}

    int getID() const { return studentID; }

    void print() const override {
        cout << "\nStudent ID: " << studentID
             << "\nName: " << name
             << "\nAge: " << age
             << "\nGender: " << gender
             << "\nGPA: " << gpa << "\n";
    }
};

// ================= Staff (Abstract) =================
class Staff : public Person {
protected:
    int staffID;
    double salary;

public:
    Staff(string n="", int a=0, string g="", int id=0, double s=0)
        : Person(n,a,g), staffID(id), salary(s) {}

    virtual void print() const = 0;
};

// ================= Teacher =================
class Teacher : public Staff {
private:
    string subject;

public:
    Teacher(string n="", int a=0, string g="", int id=0, double s=0, string sub="")
        : Staff(n,a,g,id,s), subject(sub) {}

    int getID() const { return staffID; }

    void print() const override {
        cout << "\nTeacher ID: " << staffID
             << "\nName: " << name
             << "\nSubject: " << subject
             << "\nSalary: " << salary << "\n";
    }

    friend void showSalary(const Teacher& t);
};

// ===== Friend Function =====
void showSalary(const Teacher& t) {
    cout << "\n[Friend] Salary of " << t.name
         << " = " << t.salary << "\n";
}

// ================= School =================
class School {
private:
    string schoolName;

    Student students[MAX];
    Teacher teachers[MAX];

    int studentCount = 0;
    int teacherCount = 0;

public:
    School(string name) { schoolName = name; }

    void addStudent(Student s) {
        if(studentCount < MAX){
            students[studentCount++] = s;
            cout << "Student Added Successfully\n";
        }
    }

    void addTeacher(Teacher t) {
        if(teacherCount < MAX){
            teachers[teacherCount++] = t;
            cout << "Teacher Added Successfully\n";
        }
    }

    void deleteStudent(int id){
        for(int i=0;i<studentCount;i++){
            if(students[i].getID()==id){
                for(int j=i;j<studentCount-1;j++)
                    students[j]=students[j+1];
                studentCount--;
                cout<<"Deleted Successfully\n";
                return;
            }
        }
        cout<<"Not Found\n";
    }

    void searchStudent(int id){
        for(int i=0;i<studentCount;i++){
            if(students[i].getID()==id){
                students[i].print();
                return;
            }
        }
        cout<<"Not Found\n";
    }

    void displayAll(){
        cout<<"\n===== Students =====\n";
        for(int i=0;i<studentCount;i++)
            students[i].print();

        cout<<"\n===== Teachers =====\n";
        for(int i=0;i<teacherCount;i++)
            teachers[i].print();
    }
};

// ================= Main =================
int main(){
    School school("Smart School");
    int choice;

    do{
        cout<<"\n===== School Management System =====\n";
        cout<<"1. Add Student\n";
        cout<<"2. Add Teacher\n";
        cout<<"3. Delete Student\n";
        cout<<"4. Search Student\n";
        cout<<"5. Display All\n";
        cout<<"6. Exit\n";
        cout<<"Choice: ";
        cin>>choice;

        if(choice==1){
            string name,gender;
            int age,id;
            double gpa;

            cout<<"Name: "; cin>>name;
            cout<<"Age: "; cin>>age;
            cout<<"Gender: "; cin>>gender;
            cout<<"ID: "; cin>>id;
            cout<<"GPA: "; cin>>gpa;

            school.addStudent(Student(name,age,gender,id,gpa));
        }

        else if(choice==2){
            string name,gender,subject;
            int age,id;
            double salary;

            cout<<"Name: "; cin>>name;
            cout<<"Age: "; cin>>age;
            cout<<"Gender: "; cin>>gender;
            cout<<"ID: "; cin>>id;
            cout<<"Salary: "; cin>>salary;
            cout<<"Subject: "; cin>>subject;

            Teacher t(name,age,gender,id,salary,subject);
            school.addTeacher(t);
            showSalary(t); // Friend Function
        }

        else if(choice==3){
            int id;
            cout<<"Enter Student ID: ";
            cin>>id;
            school.deleteStudent(id);
        }

        else if(choice==4){
            int id;
            cout<<"Enter Student ID: ";
            cin>>id;
            school.searchStudent(id);
        }

        else if(choice==5){
            school.displayAll();
        }

    }while(choice!=6);

    return 0;
}
