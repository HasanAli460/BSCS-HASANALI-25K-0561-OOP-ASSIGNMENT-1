#pragma once
#include <iostream>
#include <string>
using namespace std;


class Person {
protected:
    // static because this counts ALL users in the system not per object

    static int totalUsers;

    string personID;
    string name;
    string email;
    string phoneNumber;
    string passwordHash;  

public:

    Person() {
        personID = "";
        name = "";
        email = "";
        phoneNumber = "";
        passwordHash = "";
        totalUsers++;
    }

    // parameterized constructor 
    Person(string id, string n, string e, string phone, string pass) {
        personID = id;
        name = n;
        email = e;
        phoneNumber = phone;
        passwordHash = pass;
        totalUsers++;  
    }

    
    virtual ~Person() {
        totalUsers--;
    }

    // getters
    string getPersonID() const { return personID; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhoneNumber() const { return phoneNumber; }

    // setters
    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }
    void setPhoneNumber(string p) { phoneNumber = p; }
    void setPasswordHash(string p) { passwordHash = p; }

    
    static int getTotalUsers() { return totalUsers; }

    virtual void displayProfile() const {
        cout << "Name  : " << name << endl;
        cout << "Email : " << email << endl;
        cout << "Phone : " << phoneNumber << endl;
    }

    
    bool login(string pass) const {
        if (pass == passwordHash)
            return true;
        else
            return false;
    }

    
    void logout() const {
        cout << name << " has logged out." << endl;
    }


    virtual string getRole() const {
        return "Person";
    }
};


int Person::totalUsers = 0;
