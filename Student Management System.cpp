#include<iostream>
#include<string>
#include<algorithm>
#include<fstream>
using namespace std;

class Node
{
    private:
        string name;
        int rollno;
        string department;
        float cgpa;
        int height;
        Node *Leftchild;
        Node *Rightchild;

    public:
        Node(string n,int r,string d,float c)
        {
            name = n;
            rollno = r;
            department = d;
            cgpa = c;
            height = 1;
            Leftchild = NULL;
            Rightchild = NULL;
        }

        friend class Student;
};

class Student
{
    private:
        Node *root;

        int getHeight(Node *t)
        {
            if(t == NULL)
            {
                return 0;
            }

            return t->height;
        }

        void updateHeight(Node *t)
        {
            t->height = 1 + max(getHeight(t->Leftchild),getHeight(t->Rightchild));
        }

        void rotateLeft(Node *&t)
        {
            Node *temp = t->Rightchild;
            t->Rightchild = temp->Leftchild;
            temp->Leftchild = t;

            t->height = max(getHeight(t->Leftchild),getHeight(t->Rightchild)) + 1;
            temp->height = max(getHeight(temp->Leftchild),getHeight(temp->Rightchild)) + 1;

            t = temp;
        }

        void rotateRight(Node *&t)
        {
            Node *temp = t->Leftchild;
            t->Leftchild = temp->Rightchild;
            temp->Rightchild = t;

            t->height = max(getHeight(t->Leftchild),getHeight(t->Rightchild)) + 1;
            temp->height = max(getHeight(temp->Leftchild),getHeight(temp->Rightchild)) + 1;

            t = temp;
        }

        void rotateLeftRight(Node *&t)
        {
            rotateLeft(t->Leftchild);
            rotateRight(t);
        }

        void rotateRightLeft(Node *&t)
        {
            rotateRight(t->Rightchild);
            rotateLeft(t);
        }

        void rotateLeftLeft(Node *&t)
        {
            rotateRight(t);
        }

        void rotateRightRight(Node *&t)
        {
            rotateLeft(t);
        }

        void balance(Node *&t)
        {
            if(t == NULL)
            {
                return;
            }

            if(getHeight(t->Leftchild) - getHeight(t->Rightchild) > 1)
            {
                if(getHeight(t->Leftchild->Leftchild) >= getHeight(t->Leftchild->Rightchild))
                {
                    rotateRight(t);
                }
                else
                {
                    rotateLeftRight(t);
                }
            }
            else if(getHeight(t->Rightchild) - getHeight(t->Leftchild) > 1)
            {
                if(getHeight(t->Rightchild->Rightchild) >= getHeight(t->Rightchild->Leftchild))
                {
                    rotateLeft(t);
                }
                else
                {
                    rotateRightLeft(t);
                }
            }

            t->height = 1 + max(getHeight(t->Leftchild),getHeight(t->Rightchild));
        }

        Node *insert(string n,int r,const string &d,float c,Node *t)
        {
            if(t == NULL)
            {
                t = new Node(n,r,d,c);
            }
            else if(r < t->rollno)
            {
                t->Leftchild = insert(n,r,d,c,t->Leftchild);
            }
            else if(r > t->rollno)
            {
                t->Rightchild = insert(n,r,d,c,t->Rightchild);
            }

            balance(t);
            return t;
        }

        Node *findMin(Node *t)
        {
            if(t == NULL)
            {
                return NULL;
            }
            else if(t->Leftchild == NULL)
            {
                return t;
            }
            else
            {
                return findMin(t->Leftchild);
            }
        }

        Node *findMax(Node *t)
        {
            if(t == NULL)
            {
                return NULL;
            }
            else if(t->Rightchild == NULL)
            {
                return t;
            }
            else
            {
                return findMax(t->Rightchild);
            }
        }

        Node *remove(int r,Node *t)
        {
            Node *temp = NULL;

            if(t == NULL)
            {
                return NULL;
            }
            else if(r < t->rollno)
            {
                t->Leftchild = remove(r,t->Leftchild);
            }
            else if(r > t->rollno)
            {
                t->Rightchild = remove(r,t->Rightchild);
            }
            else if(t->Leftchild != NULL && t->Rightchild != NULL)
            {
                temp = findMin(t->Rightchild);

                t->name = temp->name;
                t->rollno = temp->rollno;
                t->department = temp->department;
                t->cgpa = temp->cgpa;

                t->Rightchild = remove(t->rollno,t->Rightchild);
            }
            else
            {
                temp = t;

                if(t->Leftchild == NULL)
                {
                    t = t->Rightchild;
                }
                else if(t->Rightchild == NULL)
                {
                    t = t->Leftchild;
                }

                delete temp;
            }

            if(t != NULL)
            {
                balance(t);
            }

            return t;
        }

        void in_Order(Node *t)
        {
            if(t == NULL)
            {
                return;
            }

            in_Order(t->Leftchild);

            cout<<"->Name: "<<t->name<<endl;
            cout<<"->Roll No: "<<t->rollno<<endl;
            cout<<"->Department: "<<t->department<<endl;
            cout<<"->CGPA: "<<t->cgpa<<endl;

            in_Order(t->Rightchild);
        }

        void pre_Order(Node *t)
        {
            if(t == NULL)
            {
                return;
            }

            cout<<"->Name: "<<t->name<<endl;
            cout<<"->Roll No: "<<t->rollno<<endl;
            cout<<"->Department: "<<t->department<<endl;
            cout<<"->CGPA: "<<t->cgpa<<endl;

            pre_Order(t->Leftchild);
            pre_Order(t->Rightchild);
        }

        void post_Order(Node *t)
        {
            if(t == NULL)
            {
                return;
            }

            post_Order(t->Leftchild);
            post_Order(t->Rightchild);

            cout<<"->Name: "<<t->name<<endl;
            cout<<"->Roll No: "<<t->rollno<<endl;
            cout<<"->Department: "<<t->department<<endl;
            cout<<"->CGPA: "<<t->cgpa<<endl;
        }

        void deleteAll(Node *t)
        {
            if(t == NULL)
            {
                return;
            }

            deleteAll(t->Leftchild);
            deleteAll(t->Rightchild);

            delete t;
        }

        Node *find(int r,Node *t)
        {
            if(t == NULL)
            {
                return NULL;
            }
            else if(r < t->rollno)
            {
                return find(r,t->Leftchild);
            }
            else if(r > t->rollno)
            {
                return find(r,t->Rightchild);
            }
            else
            {
                return t;
            }
        }

        void updateDetails(int r)
        {
            Node *temp = find(r,root);

            if(temp == NULL)
            {
                cout<<"Student is not found"<<endl;
                return;
            }

            string name,department;
            int newRollNo;
            float cgpa;

            cout<<"Enter the Name: ";
            getline(cin,name);

            cout<<"Enter the new Roll No: ";
            cin>>newRollNo;
            cin.ignore();

            if(newRollNo != r && find(newRollNo))
            {
                cout<<"This Roll No already exists"<<endl;
                return;
            }

            cout<<"Enter the Department: ";
            getline(cin,department);

            cout<<"Enter the CGPA: ";
            cin>>cgpa;

            if(cgpa < 0.0 || cgpa > 4.0)
            {
                cout<<"CGPA must be between 0.0 and 4.0."<<endl;
                return;
            }

            remove(r);
            insert(name,newRollNo,department,cgpa);

            cout<<"Record Updated Successfully"<<endl;
        }

        void printStudent(Node *t)
        {
            cout<<"Name: "<<t->name<<endl;
            cout<<"Roll No: "<<t->rollno<<endl;
            cout<<"Department: "<<t->department<<endl;
            cout<<"CGPA: "<<t->cgpa<<endl;
            cout<<"-----------------------------------"<<endl;
        }

        void searchName(Node *t,const string &n)
        {
            if(t == NULL)
                return;

            searchName(t->Leftchild,n);

            if(t->name == n)
                printStudent(t);

            searchName(t->Rightchild,n);
        }

        void displayPassedFailed(Node *t)
        {
            if(t == NULL)
            {
                return;
            }

            displayPassedFailed(t->Leftchild);

            if(t->cgpa >= 2.0)
            {
                cout<<"Passed Student:"<<endl;
                printStudent(t);
            }
            else
            {
                cout<<"Failed Student:"<<endl;
                printStudent(t);
            }

            displayPassedFailed(t->Rightchild);
        }

        void searchDepartment(Node *t,const string &d)
        {
            if(t == NULL)
                return;

            searchDepartment(t->Leftchild,d);

            if(t->department == d)
                printStudent(t);

            searchDepartment(t->Rightchild,d);
        }

        void countStudents(Node *t,int &total)
        {
            if(t == NULL)
                return;

            total++;

            countStudents(t->Leftchild,total);
            countStudents(t->Rightchild,total);
        }

        void calculateCGPA(Node *t,float &total,int &count)
        {
            if(t == NULL)
                return;

            total += t->cgpa;
            count++;

            calculateCGPA(t->Leftchild,total,count);
            calculateCGPA(t->Rightchild,total,count);
        }

        void findCGPAStudent(Node *t,Node *&highest,Node *&lowest)
        {
            if(t == NULL)
            {
                return;
            }

            if(highest == NULL || t->cgpa > highest->cgpa)
            {
                highest = t;
            }

            if(lowest == NULL || t->cgpa < lowest->cgpa)
            {
                lowest = t;
            }

            findCGPAStudent(t->Leftchild,highest,lowest);
            findCGPAStudent(t->Rightchild,highest,lowest);
        }

        void countPassed(Node *t,int &passed)
        {
            if(t == NULL)
            {
                return;
            }

            if(t->cgpa >= 2.0)
            {
                passed++;
            }

            countPassed(t->Leftchild,passed);
            countPassed(t->Rightchild,passed);
        }

        void countDepartment(Node *t)
        {
            if(t == NULL)
            {
                return;
            }

            countDepartment(t->Leftchild);
            cout<<t->department<<endl;
            countDepartment(t->Rightchild);
        }

        // ---------- FILE HANDLING (private helper) ----------
        // Writes every student to the file, one field per line
        void saveNode(Node *t,ofstream &out)
        {
            if(t == NULL)
            {
                return;
            }

            out<<t->name<<endl;
            out<<t->rollno<<endl;
            out<<t->department<<endl;
            out<<t->cgpa<<endl;

            saveNode(t->Leftchild,out);
            saveNode(t->Rightchild,out);
        }

    public:
        Student()
        {
            root = NULL;
        }

        bool insert(string n,int r,string d,float c)
        {
            if(find(r))
            {
                return false;
            }

            root = insert(n,r,d,c,root);
            return true;
        }

        bool find(int r)
        {
            return (find(r,root) == NULL ? 0 : 1);
        }

        void remove(int r)
        {
            root = remove(r,root);
        }

        void update(int r)
        {
            updateDetails(r);
        }

        void searchByName(string n)
        {
            int before = 0;
            int total = 0;

            countStudents(root,total);
            searchName(root,n);

            if(total == 0)
            {
                cout<<"No student records found"<<endl;
            }
        }

        void searchByDepartment(string d)
        {
            int total = 0;

            countStudents(root,total);

            if(total == 0)
            {
                cout<<"No student records found"<<endl;
                return;
            }

            searchDepartment(root,d);
        }

        void averageCGPA()
        {
            float total = 0;
            int count = 0;

            calculateCGPA(root,total,count);

            if(count == 0)
            {
                cout<<"No student records founds"<<endl;
                return;
            }

            cout<<"Average CGPA: "<<total/count<<endl;
        }

        void clearAllStudents()
        {
            deleteAll(root);
            root = NULL;

            cout<<"All Student Records Deleted Successfully"<<endl;
        }

        void highestLowestCGPA()
        {
            Node *highest = NULL;
            Node *lowest = NULL;

            findCGPAStudent(root,highest,lowest);

            if(highest == NULL)
            {
                cout<<"No student records found"<<endl;
                return;
            }

            cout<<"Student with Highest CGPA:"<<endl;
            printStudent(highest);

            cout<<"Student with Lowest CGPA:"<<endl;
            printStudent(lowest);
        }

        void passedStudents()
        {
            int passed = 0;
            int total = 0;

            countPassed(root,passed);
            countStudents(root,total);

            cout<<"========== PASSED STUDENTS =========="<<endl;

            displayPassedFailed(root);

            cout<<"Total Passed Students: "<<passed<<endl;
            cout<<"Total Failed Students: "<<total-passed<<endl;
        }

        void totalStudents()
        {
            int total = 0;

            countStudents(root,total);

            cout<<"Total Students: "<<total<<endl;
        }

        void minimumMaximumRollNo()
        {
            Node *minimum = findMin(root);
            Node *maximum = findMax(root);

            if(root == NULL)
            {
                cout<<"No student records found."<<endl;
                return;
            }

            cout<<"Minimum Roll No: "<<minimum->rollno<<endl;
            cout<<"Maximum Roll No: "<<maximum->rollno<<endl;
        }

        void departmentStatistics()
        {
            if(root == NULL)
            {
                cout << "No student records found." << endl;
                return;
            }

            cout << "========== DEPARTMENT  ==========" << endl;

            countDepartment(root);
        }

        void display()
        {
            if(root == NULL)
            {
                cout<<"No Student records Found"<<endl;
                return;
            }

            in_Order(root);
        }

        // ---------- FILE HANDLING (public functions) ----------
        // Saves all student records to "students.txt"
        void saveToFile()
        {
            ofstream out("students.txt");

            if(!out)
            {
                cout<<"Error: Could not open file for saving."<<endl;
                return;
            }

            saveNode(root,out);
            out.close();
        }

        // Loads all student records from "students.txt" (if it exists)
        void loadFromFile()
        {
            ifstream in("students.txt");

            if(!in)
            {
                return;
            }

            string n,d,r,c;

            while(getline(in,n) && getline(in,r) && getline(in,d) && getline(in,c))
            {
                insert(n,atoi(r.c_str()),d,(float)atof(c.c_str()));
            }

            in.close();
        }
};

int main()
{
    Student s;

    int choice, rollno;
    string name, department;
    float cgpa;
    char confirm;

    s.loadFromFile();

    do
    {
        cout<<"========== STUDENT MANAGEMENT SYSTEM =========="<<endl;
        cout<<"1. Insert Student Record"<<endl;
        cout<<"2. Delete Student Record"<<endl;
        cout<<"3. Search Student Record"<<endl;
        cout<<"4. Update Student Record"<<endl;
        cout<<"5. Display All Students"<<endl;
        cout<<"6. Search Student By Name"<<endl;
        cout<<"7. Search Student By Department"<<endl;
        cout<<"8. Calculate Average CGPA"<<endl;
        cout<<"9. Display Highest and Lowest CGPA"<<endl;
        cout<<"10. Display Passed and Failed Students"<<endl;
        cout<<"11. Display Total Students"<<endl;
        cout<<"12. Display Minimum and Maximum Roll No"<<endl;
        cout<<"13. Department Statistics"<<endl;
        cout<<"14. Delete All Students"<<endl;
        cout<<"15. Exit"<<endl;

        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                cout<<"Enter Student Name: ";
                cin.ignore();
                getline(cin,name);

                cout<<"Enter Roll No: ";
                cin>>rollno;

                cout<<"Enter Department: ";
                cin.ignore();
                getline(cin,department);

                cout<<"Enter CGPA: ";
                cin>>cgpa;

                if(rollno < 0 || cgpa < 0.0 || cgpa > 4.0)
                {
                    cout<<"Invalid Roll no or CGPA"<<endl;
                    break;
                }

                if(s.insert(name,rollno,department,cgpa))
                {
                    s.saveToFile();
                    cout<<"Student Record Inserted Successfully!"<<endl;
                }
                else
                    cout<<"Duplicate Roll No. Student was not inserted."<<endl;

                break;

            case 2:
                cout<<"Enter Roll No to Delete: ";
                cin>>rollno;

                if(s.find(rollno))
                {
                    cout<<"Are you sure you want to delete this Roll No? (Y / N): "<<endl;
                    cin>>confirm;

                    if(confirm == 'Y' || confirm == 'y')
                    {
                        s.remove(rollno);
                        s.saveToFile();
                        cout<<"Student deleted successfully"<<endl;
                    }
                    else
                    {
                        cout<<"Deletion cancelled"<<endl;
                    }
                }
                else
                {
                    cout<<"Student Not Found"<<endl;
                }

                break;

            case 3:
                cout<<"Enter Roll No to Search: "<<endl;
                cin>>rollno;

                if(s.find(rollno))
                {
                    cout<<"Student Found"<<endl;
                }
                else
                {
                    cout<<"Student Not Found"<<endl;
                }

                break;

            case 4:
                cout<<"Enter Roll No to Update: "<<endl;
                cin>>rollno;
                cin.ignore();

                s.update(rollno);
                s.saveToFile();
                break;

            case 5:
                cout<<"========== STUDENT RECORDS =========="<<endl;
                s.display();
                break;

            case 6:
                cout<<"Enter Student Name to Search: ";
                cin.ignore();
                getline(cin,name);

                s.searchByName(name);
                break;

            case 7:
                cout<<"Enter Department to Search: ";
                cin.ignore();
                getline(cin,department);

                s.searchByDepartment(department);
                break;

            case 8:
                s.averageCGPA();
                break;

            case 9:
                s.highestLowestCGPA();
                break;

            case 10:
                s.passedStudents();
                break;

            case 11:
                s.totalStudents();
                break;

            case 12:
                s.minimumMaximumRollNo();
                break;

            case 13:
                s.departmentStatistics();
                break;

            case 14:
                s.clearAllStudents();
                s.saveToFile();
                break;

            case 15:
                s.saveToFile();
                cout<<"Exiting the Program...."<<endl;
                break;

            default:
                cout<<"Invalid Choice please Try Again."<<endl;
        }

    }
    while(choice != 15);

    return 0;
}
