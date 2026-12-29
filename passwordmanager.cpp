#include <iostream>
#include <fstream>
#include <string>
#include<windows.h>

using namespace std;


// ================= ABSTRACT CLASS =================

class Storage
{
public:
    virtual void saveData() = 0;
    virtual void loadData() = 0;

    virtual ~Storage() {}
};


// ================= EXCEPTION CLASS =================

class MyException
{
    string message;

public:
    MyException(string msg)
    {
        message = msg;
    }

    string getMessage()
    {
        return message;
    }
};


// ================= USER CLASS =================

class User
{
private:
    string username;
    string masterPassword;

public:
    User(string u, string p)
    {
        username = u;
        masterPassword = p;
    }

    virtual ~User() {}

    string getUsername()
    {
        return username;
    }

    string getMasterPassword()
    {
        return masterPassword;
    }

    virtual void displayInfo()
    {
        cout << "User: " << username << endl;
    }
};


// ================= ADMIN CLASS =================

class Admin : public User
{
public:
    Admin(string u, string p) : User(u, p) {}

    void displayInfo()
    {
        cout << "Logged in as Admin: "
             << getUsername() << endl;
    }
};


// ================= PASSWORD CLASS =================

class Password
{
private:
    string website;
    string username;
    string password;

public:
    Password(string w, string u, string p)
    {
        website = w;
        username = u;
        password = p;
    }

    string getWebsite()
    {
        return website;
    }

    string getUsername()
    {
        return username;
    }

    string getPassword()
    {
        return password;
    }
};


// ================= FILE MANAGER =================

class FileManager
{
public:

    void add(Password p)
    {
        ofstream file("passwords.txt", ios::app);

        if (!file)
            throw MyException("Cannot open password file.");

        file << p.getWebsite() << endl;
        file << p.getUsername() << endl;
        file << p.getPassword() << endl;

        file.close();
    }


    void view()
    {
        ifstream file("passwords.txt");

        if (!file)
            throw MyException("Password file does not exist.");

        string w, u, p;
        bool found = false;

		system("cls");
        cout << "\n========== SAVED PASSWORDS ==========\n";

        while (getline(file, w) &&
               getline(file, u) &&
               getline(file, p))
        {
            cout << "\nWebsite  : " << w;
            cout << "\nUsername : " << u;
            cout << "\nPassword : " << p << endl;

            found = true;
        }

        file.close();

        if (!found)
            throw MyException("No passwords saved.");
    }


    void search(string searchWebsite)
    {
        ifstream file("passwords.txt");

        if (!file)
            throw MyException("Password file does not exist.");

        string w, u, p;
        bool found = false;

        while (getline(file, w) &&
               getline(file, u) &&
               getline(file, p))
        {
            if (w == searchWebsite)
            {
            	system("cls");
                cout << "\n========== PASSWORD FOUND ==========\n";
                cout << "Website  : " << w << endl;
                cout << "Username : " << u << endl;
                cout << "Password : " << p << endl;

                found = true;
                break;
            }
        }

        file.close();

        if (!found)
        {
            throw MyException("Website not found.");
            system("pause");
    	}
    }


    void removePassword(string deleteWebsite)
    {
        ifstream file("passwords.txt");
        ofstream temp("temp.txt");

        if (!file || !temp)
            throw MyException("File operation failed.");

        string w, u, p;
        bool found = false;

        while (getline(file, w) &&
               getline(file, u) &&
               getline(file, p))
        {
            if (w == deleteWebsite)
            {
                found = true;
                continue;
            }

            temp << w << endl;
            temp << u << endl;
            temp << p << endl;
        }

        file.close();
        temp.close();

        remove("passwords.txt");
        rename("temp.txt", "passwords.txt");

        if (!found)
        {
            throw MyException("Website not found.");
            system("pause");
    	}

        cout << "\nPassword deleted successfully.\n";
        system("pause");
    }
};


// ================= PASSWORD MANAGER =================

class PasswordManager : public Storage
{
private:
    FileManager file;

public:

    void saveData()
    {
        cout << "Data saved.\n";
    }

    void loadData()
    {
        cout << "Data loaded.\n";
    }


    void addPassword()
    {
        string w, u, p;

        cout << "\nWebsite: ";
        cin >> w;

        cout << "Username: ";
        cin >> u;

        cout << "Password: ";
        cin >> p;

        if (w.empty() || u.empty() || p.empty())
            throw MyException("Fields cannot be empty.");

        Password pass(w, u, p);

        file.add(pass);

        cout << "\nPassword saved successfully.\n";
    }


    void viewPasswords()
    {
        file.view();
    }


    void searchPassword()
    {
        string w;

        cout << "\nEnter website: ";
        cin >> w;

        file.search(w);
    }


    void deletePassword()
    {
        string w;

        cout << "\nEnter website: ";
        cin >> w;

        file.removePassword(w);
    }
};


// ================= MAIN FUNCTION =================

int main()
{
    string username, password;

    cout << "====================================\n";
    cout << "       PASSWORD MANAGER SYSTEM\n";
    cout << "====================================\n";

    cout << "\nLOGIN PAGE\n";

    cout << "Username: ";
    cin >> username;

    cout << "Master Password: ";
    cin >> password;


    // Login
    if (username != "admin" || password != "1234")
    {
        cout << "\nLogin Failed!\n";
        cout << "Invalid username or password.\n";
        return 0;
    }

    cout << "\nLogin Successful!\n";
    system("pause");


    // Inheritance + Polymorphism
    Admin admin(username, password);

    User *user = &admin;

    user->displayInfo();


    PasswordManager manager;

    int choice;

    do
    {
    	system("cls");
        cout << "\n====================================\n";
        cout << "          PASSWORD MANAGER\n";
        cout << "====================================\n";

        cout << "1. Add Password\n";
        cout << "2. View Passwords\n";
        cout << "3. Search Password\n";
        cout << "4. Delete Password\n";
        cout << "5. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;


        try
        {
            switch (choice)
            {
            case 1:
                manager.addPassword();
                system("pause");
                break;

            case 2:
                manager.viewPasswords();
                system("pause");
                break;

            case 3:
                manager.searchPassword();
                system("pause");
                break;

            case 4:
                manager.deletePassword();
                system("pause");
                break;

            case 5:
                cout << "\nThank you!\n";
                break;

            default:
                throw MyException("Invalid menu choice.");
            }
        }

        catch (MyException &e)
        {
            cout << "\nERROR: " << e.getMessage() << endl;
        }

    } while (choice != 5);

    return 0;
}
