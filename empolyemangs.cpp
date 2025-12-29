#include <iostream>
#include <fstream>
using namespace std;
class Employee
{
private:
    string name;
    int id;
    float baseSalary;

public:
    Employee() {}
    Employee(string name, int id, float baseSalary)
    {
        this->name = name;
        this->id = id;
        this->baseSalary = baseSalary;
    }
    void setName(string name)
    {

        this->name = name;
    }
    void setId(int id)
    {
        this->id = id;
    }
    void setBaseSalary(float baseSalary)
    {
        this->baseSalary = baseSalary;
    }
    string getName()
    {
        return name;
    }
    int getId()
    {
        return id;
    }
    float getBaseSalary()
    {
        return baseSalary;
    }
    virtual float calculateSalary() = 0;
    virtual void display()
    {
        cout << "The name of employee is : " << getName() << endl;
        cout << "The Id of employee is : " << getId() << endl;
        cout << "The base salary of employee is : " << getBaseSalary() << endl;
    }
};
class FullTimeEmployee : public Employee
{
private:
    float bonus;

public:
    FullTimeEmployee() {}
    FullTimeEmployee(string name, int id, float baseSalary, float bonus) : Employee(name, id, baseSalary)
    {
        this->bonus = bonus;
    }
    void setBonus(float bonus)
    {
        this->bonus = bonus;
    }
    float getBonus()
    {
        return bonus;
    }

    float calculateSalary()
    {
        return bonus + getBaseSalary();
    }
    void display()
    {
        Employee::display(); // Display base class details
        cout << "Bonus: " << bonus << endl;
        cout << "The salary of full time employee after bonus is " << calculateSalary() << endl;
    }
};
class PartTimeEmployee : public Employee
{
private:
    int hoursWorked;
    float hourlyRate;

public:
    PartTimeEmployee(string name, int id, float baseSalary, int hoursWorked, float hourlyRate) : Employee(name, id, baseSalary)
    {
        this->hoursWorked = hoursWorked;
        this->hourlyRate = hourlyRate;
    }

    void setHoursWorked(int hoursWorked)
    {
        this->hoursWorked = hoursWorked;
    }
    void setHourlyRate(float hourlyRate)
    {
        this->hourlyRate = hourlyRate;
    }
    int getHoursWorked()
    {
        return hoursWorked;
    }
    float getHourlyRate()
    {
        return hourlyRate;
    }
    float calculateSalary()
    {
        return hoursWorked * hourlyRate + getBaseSalary();
    }
    void display()
    {
        Employee::display(); // Display base class details
        cout << "hourly rate :  " << hourlyRate << endl;
        cout << "hours worked :   " << hoursWorked << endl;
        cout << "The salaery of part-time employee per hour is : " << calculateSalary() << endl;
    }
};
class ContractualEmployee : public Employee
{
private:
    float contractAmount;

public:
    ContractualEmployee(float contractAmount, string name, int id, float baseSalary) : Employee(name, id, baseSalary)
    {
        this->contractAmount = contractAmount;
    }
    void setContractAmount(float contractAmount)
    {
        this->contractAmount = contractAmount;
    }
    float getContractAmount()
    {
        return contractAmount;
    }
    float calculateSalary()
    {

        return contractAmount;
    }
    void display()
    {
        Employee::display();
        cout << "The salary of contract base employee is : " << calculateSalary() << endl;
    }
};

int main()
{
    string name;
    int id, hoursWorked;
    float bonus, baseSalary, hourlyRate, contractAmount;
    int choice, capacity = 100, countemployee = 0;
    string type;

    Employee *arr[capacity];

    while (!(choice == 4))
    {
        cout << "Employee Management System" << endl;
        cout << "-------------------------" << endl;

        cout << "1. Add Employee" << endl
             << "2. View Employees" << endl
             << "3. Calculate Salaries" << endl
             << "4. Exit " << endl;
        cout << "Enter your choice : " << endl;
        cin >> choice;
        cin.ignore();
        if (choice == 1)
        {
            cout << "Enter employee type (Full Time/Part Time/Contractual)  " << endl;
            getline(cin, type);
            if (type == "Full Time" || type == "full time" || type == "Full time")
            {
                cout << "Enter the name of the employee : " << endl;
                cin >> name;
                cout << "Enter the Id : " << endl;
                cin >> id;
                cout << "Enter the base salary : " << endl;
                cin >> baseSalary;

                cout << "Enter the bonus : " << endl;
                cin >> bonus;
                arr[countemployee] = new FullTimeEmployee(name, id, baseSalary, bonus);
                countemployee++;
            }
            if (type == "part time" || type == "Part time" || type == "Part Time")
            {
                cout << "Enter the name of the employee : " << endl;
                cin >> name;
                cout << "Enter the Id : " << endl;
                cin >> id;
                cout << "Enter the hourly worked : " << endl;
                cin >> hoursWorked;
                cout << "Enter the base hourly rate : " << endl;
                cin >> hourlyRate;
                arr[countemployee] = new PartTimeEmployee(name, id, baseSalary, hoursWorked, hourlyRate);
                countemployee++;
            }
            if (type == "Contractual" || type == "contractual")
            {
                cout << "Enter the name of the employee : " << endl;
                cin >> name;
                cout << "Enter the Id : " << endl;
                cin >> id;
                cout << "Enter the contractual salary : " << endl;
                cin >> contractAmount;
                arr[countemployee] = new ContractualEmployee(contractAmount, name, id, baseSalary);
                countemployee++;
            }
        }

        if (choice == 2)
        {

            if (countemployee == 0)
            {
                cout << "There is no employee for which the salary would be calculated plz enter the data of the employee first" << endl;
            }
            else
            {
                for (int i = 0; i < countemployee; i++)
                {
                    arr[i]->display();
                }
            }
        }
        if (choice == 3)
        {
            if (countemployee == 0)
            {
                cout << "There is no employee to show plz enter the data of the employee first " << endl;
            }
            else
            {
                for (int i = 0; i < countemployee; i++)
                {
                    cout << "Salary for " << arr[i]->getName() << " is : " << arr[i]->calculateSalary() << endl;
                }
            }
        }
    }
    // for (int i = 0; i < countemployee; i++)
    // {
    //     delete arr[i];
    // }
    return 0;
}
