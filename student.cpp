#include <iostream>
#include <cctype> // For isalpha function

using namespace std;
class Student
{
protected:
    int age = 0;
    char gen;
    string name;
    float marks[5];
    float total_marks = 100;

public:
    Student() {};
    Student(int age1, char gen1, string name1, float marks1[5]);
    void setGen(char gen1);
    void setName(string name1);
    void setMarks(float marks1[5]);
    void displayData();
    void displayAllData();

    int getAge();
    char getGen();
    string getName();
    float getMarks();
};

Student ::Student(int age1, char gen1, string name1, float marks1[5])
{
    age = age1;
    gen = gen1;
    name = name1;
    for (int i = 0; i < 5; i++)
    {
        marks[i] = marks1[i];
    }
}

void Student ::setGen(char gen1)
{
    gen = gen1;
}
void Student ::setName(string name1)
{
    name = name1;
}
void Student ::setMarks(float marks1[5])
{
    for (int i = 0; i < 5; ++i)
    {
        marks[i] = marks1[i];
    }
}

int Student ::getAge()
{
    return age;
}
char Student ::getGen()
{
    return gen;
}
string Student ::getName()
{
    return name;
}
float Student ::getMarks()
{
    return marks[4];
}

void Student ::displayData()
{

    cout << "The age ,gendar,name of student are: " << age << "," << gen << "," << name << "." << endl;
    // cout << "The gender of the " << name << " is " << endl;
    // cout << "The name of the student is " << endl;
    cout << "The marks of  " << name << " of 5 subjects are: ";
    for (int i = 0; i < 5; i++)
    {
        cout << marks[i];
        if (i < 4)
        {

            cout << ",";
        }
        if (i == 4)
        {
            cout << ".";
        }
    }
    cout << endl;
}

class Exam : private Student
{
private:
    float setObtain_marks()
    {
        float obtain_marks = 0;
        for (int i = 0; i < 5; i++)
        {
            obtain_marks = marks[i] + obtain_marks;
        }
        return obtain_marks;
    }

public:
    float percentage = 0;
    // / Default constructor
    Exam() : Student() {}
    Exam(int age1, char gen1, string name1, float marks1[5]) : Student(age1, gen1, name1, marks1)
    {
        setObtain_marks();
    }

    float setPercentage();
    float getObtain_marks();
    float getPercentage();
    void display();

    char getGendar()
    {
        return gen;
    }
    void displayStudentData()
    {
        displayData(); // Call Student's display method
    }
    string getName_inExam()
    {
        return getName();
    }
};

float Exam ::setPercentage()
{
    return ((setObtain_marks() / (total_marks * 5)) * 100);
}
float Exam ::getObtain_marks()
{
    return setObtain_marks();
}
float Exam ::getPercentage()
{
    return setPercentage();
}

void Exam ::display()
{
    cout << "The total obtained marks  are  " << setObtain_marks() << endl;
    cout << "The percenage is : " << setPercentage() << "%" << endl;
}

int main()
{

    int age2;
    char gen2;
    string name2;
    float marks2[5];
    int student_tot;
    char userChoice;
    bool numValid = false;
    char userPermission;

    cout << "Enter total students in a class" << endl;
    cin >> student_tot;
    Exam student_Data[student_tot];
    for (int i = 0; i < student_tot; i++)
    {
        cout << "Enter " << i + 1 << " student's  age" << endl;
        cin >> age2;

        while (!(age2 > 10 && age2 < 100))
        {
            cout << "Invalid age !" << endl
                 << "Your age should be greater than 10 and less than 100" << endl;
            cout << "Enter " << i + 1 << " student's  age" << endl;
            cin >> age2;
        }

        cout << "Enter " << i + 1 << " student's gander" << endl;
        cin >> gen2;

        while (!(gen2 == 'F' || gen2 == 'M' || gen2 == 'f' || gen2 == 'm'))
        {
            cout << "Invalid gander !" << endl
                 << "Your gender should be Male (m/M) or Female(f/F)" << endl;
            cout << "Enter " << i + 1 << " student's gander" << endl;
            cin >> gen2;
        }

        cout << "Enter " << i + 1 << " student's name" << endl;
        cin >> name2;

        for (int i = 0; i < name2.length(); i++)
        {
            while (!(isalpha(name2[i])))
            {
                cout << "invalid name ! your name should consist only alphabets" << endl;
                cout << "Enter " << i + 1 << " student's name" << endl;
                cin >> name2;
            }
        }

        for (int i = 0; i < 5; i++)
        {

            cout << "Enter marks of the " << i + 1 << " subject:" << endl;
            cin >> marks2[i];
            while ((marks2[i] < 0 || marks2[i] > 100))
            {
                cout << "Invalid number! Marks should be between 0 and 100." << endl;
                cout << "Enter marks of the " << i + 1 << " subject:" << endl;
                cin >> marks2[i];
            }
        }

        Exam s1(age2, gen2, name2, marks2);

        s1.getObtain_marks();

        s1.setPercentage();
        s1.displayStudentData();
        s1.display();
        student_Data[i] = Exam(age2, gen2, name2, marks2);
    }
    do
    {

        cout << "Do you want to search anything by character answer in(y/n,Y/N)" << endl;
        cin >> userPermission;
        if (userPermission == 'y' || userPermission == 'Y')
        {
            cout << "Enter a charcter  you are looking for " << endl;
            cin >> userChoice;

            for (int i = 0; i < student_tot; i++)
            {

                if (student_Data[i].getGendar() == userChoice)
                {
                    student_Data[i].displayStudentData();
                    student_Data[i].display();
                }
                for (int j = 0; j < student_Data[i].getName_inExam().length(); j++)
                {
                    if (student_Data[i].getName_inExam()[j] == userChoice)
                    {
                        student_Data[i].displayStudentData();
                        student_Data[i].display();
                    }
                }
            }
        }
    } while (userPermission == 'y' || userPermission == 'Y');

    return 0;
}