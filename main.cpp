#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <cctype>
#include <map>
#include <vector>
#include <sstream>
using namespace std;

map<int, vector<string>> library;

class Book
{
private:
    int bookID;
    string bookName;
    string author;
    bool status; // issued or not
    // vector<string> category;

public:
    void setBook()
    {
        cout << "\nEnter Book ID: ";
        cin >> bookID;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Book Name: ";
        getline(cin, bookName);

        cout << "Enter author's name: ";
        getline(cin, author);

        status = false; // by default it is not issued, we will change this status later
        cout << "Book added successfully!\n";
    }

    string toFileString() { return to_string(bookID) + "," + bookName + "," + author + "," + (status ? "1" : "0"); }
};

vector<string> split(string line)
{
    vector<string> parts;
    string temp;
    stringstream ss(line);

    while (getline(ss, temp, ','))
    {
        parts.push_back(temp);
    }

    return parts;
}

void loadData()
{
    ifstream fin("dataset.txt");
    string line;

    while (getline(fin, line))
    {
        vector<string> data = split(line);
        int id = stoi(data[0]);

        library[id] = {data[1], data[2], data[3]}; // library is the map, map[key] = values
    }

    fin.close();
}

void saveData()
{
    ofstream fout("dataset.txt");

    for (auto &p : library)
    {
        fout << p.first << ","
             << p.second[0] << ","
             << p.second[1] << ","
             << p.second[2] << endl;
    }

    fout.close();
}

string toLowerCase(string str)
{
    for (int i = 0; i < str.length(); i++)
    {
        str[i] = tolower(str[i]);
    }
    return str;
}

void searchBook() // Searches by book title-keywords, and lists all matching titles
{
    string keyword;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter book name: ";
    getline(cin, keyword);

    keyword = toLowerCase(keyword);
    bool found = false;

    cout << "\n\nYOUR SEARCH RESULT ---> " << endl;

    for (auto &p : library)
    {
        string name = toLowerCase(p.second[0]);

        if (name.find(keyword) != string::npos)
        {
            cout << p.first << " | " << p.second[0] << " | " << p.second[1] << " | " << (p.second[2] == "1" ? "Issued" : "Available") << endl;
            found = true;
        }
    }

    if (!found)
        cout << "No matches found.\n";
}

void displayBooks()
{
    cout << "\n\n";

    for (auto &p : library)
    {
        cout << p.first << " | " << p.second[0] << " | " << p.second[1] << " | " << (p.second[2] == "1" ? "Issued" : "Available") << endl;
    }
}

void issueBook()
{
    int id;
    cout << "Enter Book ID to issue: ";
    cin >> id;

    if (library.find(id) == library.end())
    {
        cout << "Book not found\n";
        return;
    }

    if (library[id][2] == "1")
    {
        cout << "Book already issued\n";
    }
    else
    {
        library[id][2] = "1";
        cout << "Book issued successfully\n";
        saveData();
    }
}

void returnBook()
{
    int id;
    cout << "Enter Book ID to return: ";
    cin >> id;

    if (library.find(id) == library.end())
    {
        cout << "Book not found\n";
        return;
    }

    library[id][2] = "0";
    cout << "Book returned successfully\n";
    saveData();
}

int main()
{
    loadData();
    int input = 0;

    while (true)
    {
        cout << "\n\n1. Search a book\n2. Display all books\n3. Add book to library\n4. Issue a book\n5. Return book\n6.EXIT\n";
        cout << "\n\tEnter your selection: ";
        cin >> input;

        switch (input)
        {
        case 1:
            searchBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
        {
            Book obj;
            obj.setBook();

            string record = obj.toFileString();
            vector<string> data = split(record);
            int id = stoi(data[0]);

            if (library.find(id) != library.end())
            {
                cout << "Book ID already exists!\n";
                break;
            }

            ofstream fout("dataset.txt", ios::app);
            fout << obj.toFileString() << endl;
            fout.close();

            library[stoi(data[0])] = {data[1], data[2], data[3]};
            break;
        }

        case 4:
            issueBook();
            break;

        case 5:
            returnBook();
            break;

        case 6:
            return 0;
        }
    }
}