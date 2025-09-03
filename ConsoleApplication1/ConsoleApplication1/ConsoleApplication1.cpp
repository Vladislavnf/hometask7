#include <iostream>
#include <fstream>
#include <vector>
#include <string>   
#include <cstring>  
using namespace std;

class Contact {
private:
    char* name;              
    string homePhone;
    string workPhone;
    string mobilePhone;
    string extraInfo;

public:
    // Конструктор
    Contact(const char* n = "", const string& home = "", const string& work = "",
        const string& mobile = "", const string& extra = "") {
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
        homePhone = home;
        workPhone = work;
        mobilePhone = mobile;
        extraInfo = extra;
    }

    // Конструктор копіювання
    Contact(const Contact& other) {
        name = new char[strlen(other.name) + 1];
        strcpy_s(name, strlen(other.name) + 1, other.name);
        homePhone = other.homePhone;
        workPhone = other.workPhone;
        mobilePhone = other.mobilePhone;
        extraInfo = other.extraInfo;
    }

    
    Contact& operator=(const Contact& other) {
        if (this == &other) return *this;
        delete[] name;
        name = new char[strlen(other.name) + 1];
        strcpy_s(name, strlen(other.name) + 1, other.name);
        homePhone = other.homePhone;
        workPhone = other.workPhone;
        mobilePhone = other.mobilePhone;
        extraInfo = other.extraInfo;
        return *this;
    }

    
    ~Contact() {
        delete[] name;
    }

    
    void input() {
        string temp;
        cout << "ПІБ: ";
        getline(cin, temp);
        delete[] name;
        name = new char[temp.size() + 1];
        strcpy_s(name, temp.size() + 1, temp.c_str());

        cout << "Домашній телефон: ";
        getline(cin, homePhone);
        cout << "Робочий телефон: ";
        getline(cin, workPhone);
        cout << "Мобільний телефон: ";
        getline(cin, mobilePhone);
        cout << "Додаткова інформація: ";
        getline(cin, extraInfo);
    }

   
    void display() const {
        cout << "ПІБ: " << name << "\n"
            << "Домашній: " << homePhone << "\n"
            << "Робочий: " << workPhone << "\n"
            << "Мобільний: " << mobilePhone << "\n"
            << "Додаткова інформація: " << extraInfo << "\n";
    }

    const char* getName() const { return name; }

  
    void save(ofstream& out) const {
        out << name << "\n"
            << homePhone << "\n"
            << workPhone << "\n"
            << mobilePhone << "\n"
            << extraInfo << "\n";
    }

   
    void load(ifstream& in) {
        string n;
        if (!getline(in, n)) return;

        delete[] name;
        name = new char[n.size() + 1];
        strcpy_s(name, n.size() + 1, n.c_str());

        getline(in, homePhone);
        getline(in, workPhone);
        getline(in, mobilePhone);
        getline(in, extraInfo);
    }
};

class PhoneBook {
private:
    vector<Contact> contacts;

public:
    void addContact() {
        Contact c;
        cin.ignore();  
        c.input();
        contacts.push_back(c);
    }

    void deleteContact(const string& name) {
        for (auto it = contacts.begin(); it != contacts.end(); ++it) {
            if (name == it->getName()) {
                contacts.erase(it);
                cout << "Абонента видалено.\n";
                return;
            }
        }
        cout << "Абонента не знайдено.\n";
    }

    void searchContact(const string& name) const {
        for (const auto& c : contacts) {
            if (name == c.getName()) {
                c.display();
                return;
            }
        }
        cout << "Абонента не знайдено.\n";
    }

    void showAll() const {
        for (const auto& c : contacts) {
            c.display();
            cout << "----------------------\n";
        }
    }

    void saveToFile(const string& filename) const {
        ofstream out(filename);
        for (const auto& c : contacts) {
            c.save(out);
            out << "#\n";
        }
    }

    void loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in) return;

        contacts.clear();
        while (true) {
            Contact c;
            c.load(in);
            if (in.eof()) break;
            contacts.push_back(c);
            string separator;
            getline(in, separator); 
        }
    }
};

int main() {
    PhoneBook book;
    int choice;
    string name;

    while (true) {
        cout << "\n1. Додати абонента\n"
            << "2. Видалити абонента\n"
            << "3. Знайти абонента\n"
            << "4. Показати всіх\n"
            << "5. Зберегти у файл\n"
            << "6. Завантажити з файлу\n"
            << "0. Вихід\n"
            << "Ваш вибір: ";
        cin >> choice;
        cin.ignore(); 

        switch (choice) {
        case 1:
            book.addContact();
            break;
        case 2:
            cout << "Введіть ПІБ для видалення: ";
            getline(cin, name);
            book.deleteContact(name);
            break;
        case 3:
            cout << "Введіть ПІБ для пошуку: ";
            getline(cin, name);
            book.searchContact(name);
            break;
        case 4:
            book.showAll();
            break;
        case 5:
            book.saveToFile("contacts.txt");
            cout << "Збережено у файл.\n";
            break;
        case 6:
            book.loadFromFile("contacts.txt");
            cout << "Завантажено з файлу.\n";
            break;
        case 0:
            return 0;
        default:
            cout << "Невірний вибір!\n";
        }
    }
}
