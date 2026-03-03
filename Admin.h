#pragma once
#include <iostream>
#include <string>
#include "Person.h"
#include "Listing.h"
#include "Seller.h"
using namespace std;

// Admin class manages the marketplace, approves or removes listings
// on pakwheels admins review listings before they go live

class Admin : public Person {
private:
    int adminLevel;       
    string department;
    int totalApprovals;   
    int totalRejections;
    const int adminCode;  
    bool isActive;

public:

    
    Admin(string id, string n, string e, string phone, string pass, int code)
        : Person(id, n, e, phone, pass), adminCode(code) {
        adminLevel = 1;
        department = "General";
        totalApprovals = 0;
        totalRejections = 0;
        isActive = true;
    }

    
    Admin(const Admin& other)
        : Person(other.personID, other.name, other.email, other.phoneNumber, other.passwordHash),
          adminCode(other.adminCode) {
        adminLevel = other.adminLevel;
        department = other.department;
        totalApprovals = other.totalApprovals;
        totalRejections = other.totalRejections;
        isActive = other.isActive;
    }

    // getters
    int getAdminLevel() const { return adminLevel; }
    string getDepartment() const { return department; }
    int getTotalApprovals() const { return totalApprovals; }
    int getTotalRejections() const { return totalRejections; }
    int getAdminCode() const { return adminCode; }
    bool getIsActive() const { return isActive; }

    // setters
    void setAdminLevel(int l) { adminLevel = l; }
    void setDepartment(string d) { department = d; }
    void setIsActive(bool a) { isActive = a; }

    
    void approveListing(Listing* l) {
        l->approveListing();
        totalApprovals++;
        cout << "Listing " << l->getListingID() << " approved by " << name << endl;
    }

    // rejects a listing
    void rejectListing(Listing* l) {
        l->rejectListing();
        totalRejections++;
        cout << "Listing " << l->getListingID() << " rejected by " << name << endl;
    }

    // removes listing from a specific seller
    void removeListingFromSeller(Listing* l, Seller& s) {
        l->rejectListing();
        s.removeListing(l->getListingID());
        totalRejections++;
        cout << "Admin " << name << " removed listing: " << l->getListingID() << endl;
    }

    
    void displayStats() const {
        cout << "===== Admin Stats =====" << endl;
        cout << "Name       : " << name << endl;
        cout << "Level      : " << adminLevel << endl;
        cout << "Department : " << department << endl;
        cout << "Approved   : " << totalApprovals << endl;
        cout << "Rejected   : " << totalRejections << endl;
        cout << "Status     : " << (isActive ? "Active" : "Inactive") << endl;
    }

    void displayProfile() const override {
        Person::displayProfile();
        cout << "Role  : Admin (Level " << adminLevel << ")" << endl;
        cout << "Dept  : " << department << endl;
    }

    string getRole() const override {
        return "Admin";
    }
};
