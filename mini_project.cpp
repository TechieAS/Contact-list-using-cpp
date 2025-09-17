#include <iostream>
#include <string>

using namespace std;

class Contact
{
public:
    string name;
    string phone;

    Contact() {}
    Contact(string n, string p)
    {
        name = n;
        phone = p;
    }
};

class ContactList
{
private:
    Contact **contacts;
    int size;
    int capacity;

    void resize()
    {
        capacity *= 2;
        Contact **newContacts = new Contact *[capacity];
        for (int i = 0; i < size; ++i)
        {
            newContacts[i] = contacts[i];
        }
        delete[] contacts;
        contacts = newContacts;
    }

public:
    ContactList()
    {
        capacity = 2;
        size = 0;
        contacts = new Contact *[capacity];
    }

    void addContact()
    {
        if (size == capacity)
        {
            resize();
        }

        string name, phone;
        cout << "Enter name: ";
        cin >> name;
        cout << "Enter phone number: ";
        cin >> phone;

        contacts[size++] = new Contact(name, phone);
        cout << "Contact added successfully!\n";
    }

    void displayContacts()
    {
        if (size == 0)
        {
            cout << "No contacts to display.\n";
            return;
        }

        cout << "\n--- Contact List ---\n";
        for (int i = 0; i < size; ++i)
        {
            cout << i + 1 << ". Name: " << contacts[i]->name
                 << ", Phone: " << contacts[i]->phone << "\n";
        }
    }

    void searchContact()
    {
        string searchName;
        cout << "Enter name to search: ";
        cin >> searchName;

        for (int i = 0; i < size; ++i)
        {
            if (contacts[i]->name == searchName)
            {
                cout << "Found: " << contacts[i]->name << " - " << contacts[i]->phone << "\n";
                return;
            }
        }

        cout << "Contact not found.\n";
    }

    void deleteContact()
    {
        string deleteName;
        cout << "Enter name to delete: ";
        cin >> deleteName;

        int index = -1;
        for (int i = 0; i < size; ++i)
        {
            if (contacts[i]->name == deleteName)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            cout << "Contact not found.\n";
            return;
        }

        delete contacts[index];
        for (int i = index; i < size - 1; ++i)
        {
            contacts[i] = contacts[i + 1];
        }

        size--;
        cout << "Contact deleted successfully.\n";
    }

    ~ContactList()
    {
        for (int i = 0; i < size; ++i)
        {
            delete contacts[i];
        }
        delete[] contacts;
    }
};

int main()
{
    ContactList cl;
    int choice;

    do
    {
        cout << "\n--- Contact List Menu ---\n";
        cout << "1. Add Contact\n";
        cout << "2. Display Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cl.addContact();
            break;
        case 2:
            cl.displayContacts();
            break;
        case 3:
            cl.searchContact();
            break;
        case 4:
            cl.deleteContact();
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);

    return 0;
}