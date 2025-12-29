#include <iostream>
#include <fstream>
using namespace std;
class Book
{
private:
    string name, author;
    int id;

public:
    void setName(string name)
    {
        this->name = name;
    }
    void setAuthor(string author)
    {
        this->author = author;
    }
    void setId(int id)
    {
        this->id = id;
    }

    string getName()
    {
        return name;
    }
    string getAuthor()
    {
        return author;
    }
    int getId()
    {
        return id;
    }
    void bookinfo()
    {
        cout << "The data of a book is:  " << endl;
        cout << "Name : " << name << endl;
        cout << "Author: " << author << endl;
        cout << "Id: " << id << endl;
    }
    void fileFormatBook(ofstream& out)
{
    out << name << endl << author << endl<< id <<endl;
}
};
class Member
{
private:
    string mname;
    int mId, mbooksOccupied;

public:
    void setName(string mname)
    {
        this->mname = mname;
    }

    void setId(int mId)
    {
        this->mId = mId;
    }

    void setBooksOccupied(int mbooksOccupied)
    {
        this->mbooksOccupied = mbooksOccupied;
    }
    string getName()
    {
        return mname;
    }
    int getId()
    {
        return mId;
    }
    int getBooksOccupied()
    {
        return mbooksOccupied;
    }

    void memberinfo()
    {
        cout << "The data of a member is:  " << endl;
        cout << "Name : " << mname << endl;
        cout << "Id: " << mId << endl;
        cout << "Books ocuupied : " << mbooksOccupied << endl;
    }
};
class library
{
private:
    string libraryName;
    int bookCount = 0, memberCount = 0, occupyCount = 0, issuedBooks[100][2];

    static const int maxBook = 100;
    static const int maxMember = 100;

    Book *books[maxBook];
    Member *members[maxMember];

public:
    void addBook(string name, int id, string author)
    {

        if (maxBook > bookCount)
        {
            books[bookCount] = new Book;
            books[bookCount]->setName(name);
            books[bookCount]->setId(id);
            books[bookCount]->setAuthor(author);
            bookCount++;
        }
        else
        {
            cout << "Library is full ! " << endl;
        }
    }
    void registerMember(string mname, int mId, int mbooksOccupied)
    {
        if (maxMember > memberCount)
        {
            members[memberCount] = new Member;
            members[memberCount]->setName(mname);
            members[memberCount]->setId(mId);
            members[memberCount]->setBooksOccupied(mbooksOccupied);
            memberCount++;
        }
    }
    bool isIssued(int id)
    {
        for (int i = 0; i < occupyCount; i++)
        {
            if (issuedBooks[i][0] == id)
            {

                return true;
            }
        }
        return false;
    }
    void issueBook(int id, int mId)
    {

        if (isIssued(id) == false)
        {
            issuedBooks[occupyCount][0] = id;
            issuedBooks[occupyCount][1] = mId;
            cout << "Issued" << endl;
        }
        else
        {
            cout << "This book is already ocuupied" << endl;
        }
        occupyCount++;
    }
    void returnBook(int bookID)
    {
        for (int i = 0; i < occupyCount; i++)
        {
            if (issuedBooks[i][0] == bookID)
            { // Found the book
                cout << "Book " << bookID << " returned." << endl;

                // Shift remaining rows up
                for (int j = i; j < occupyCount - 1; j++)
                {
                    issuedBooks[j][0] = issuedBooks[j + 1][0]; // Shift bookID
                    issuedBooks[j][1] = issuedBooks[j + 1][1]; // Shift memberID
                }

                occupyCount--;
                return;
            }
        }
    }

    void displayMember()
    {
        for (int i = 0; i < memberCount; i++)
        {
            members[i]->memberinfo();
        }
    }
    void displayBooks()
    {
        for (int i = 0; i < bookCount; i++)
        {
            books[i]->bookinfo();
        }
    }
    void storeToFile()
    {
        ofstream out("library.txt"); // Write operation
    
        for (int i = 0; i < bookCount; i++)
        {
            books[i]->fileFormatBook(out);
        }
        
    }
};
int main()
{
    string mname, name, author;
    int id, choice = 0, mbooksOccupied, mId;
    bool isIssued;

    library obj;
    while (!(choice == 7))
    {

        cout << "Welcome to libraray" << endl;
        cout << "-------------------------" << endl;

        cout << "1. Add book" << endl
             << "2. Add a member" << endl
             << "3. Issue Book " << endl
             << "4. Return Book " << endl
             << "5. Show all members" << endl
             << "6. Show all books" << endl
             << "7. Exist" << endl;
        cin >> choice;
        if (choice == 1)
        {

            cout << "Enter the name of the book : " << endl;
            cin.ignore();
            getline(cin, name);

            cout << "Enter Id : " << endl;
            cin >> id;
            cout << "Enter author name :" << endl;
            cin >> author;
            obj.addBook(name, id, author);
            obj.storeToFile();
        }
        if (choice == 2)
        {
            cout << "Enter the name of the member : " << endl;
            getline(cin, mname);
            cin.ignore();
            cout << "Id : " << endl;
            cin >> mId;
            cout << "Books occupied : " << endl;
            cin >> mbooksOccupied;
            obj.registerMember(mname, mId, mbooksOccupied);
        }
        if (choice == 3)
        {
            cout << "Enter book id : " << endl;
            cin >> id;
            cout << "Enter member id : " << endl;
            cin >> mId;
            obj.isIssued(id);
            obj.issueBook(id, mId);
        }
        if (choice == 4)
        {
            cout << "Enter book id : " << endl;
            cin >> id;
            obj.returnBook(id);
        }
        if (choice == 5)
        {
            obj.displayMember();
        }
        if (choice == 6)
        {
            obj.displayBooks();
        }
        if (choice == 7)
        {
            return 0;
        }
    }
   
}