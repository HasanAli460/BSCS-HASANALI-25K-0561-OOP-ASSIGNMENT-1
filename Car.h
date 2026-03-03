#pragma once
#include <iostream>
#include <string>
#include "Vehicle.h"
using namespace std;


class Car : public Vehicle {
private:
    string bodyType;           
    int numberOfDoors;
    string driveType;          
    bool hasAC;
    string registrationNumber; 

public:

    
    Car() : Vehicle() {
        bodyType = "Sedan";
        numberOfDoors = 4;
        driveType = "FWD";
        hasAC = true;
        registrationNumber = "";
    }

    
    Car(string b, string m, int y, float ml, string c,
        Engine eng, Location loc,
        string bt, int nd, string dt, bool ac, string reg)
        : Vehicle(b, m, y, ml, c, eng, loc) {
        bodyType = bt;
        numberOfDoors = nd;
        driveType = dt;
        hasAC = ac;
        registrationNumber = reg;
    }

    
    Car(const Car& other) : Vehicle(other) {
        bodyType = other.bodyType;
        numberOfDoors = other.numberOfDoors;
        driveType = other.driveType;
        hasAC = other.hasAC;
        registrationNumber = other.registrationNumber;
    }

    // getters
    string getBodyType() const { return bodyType; }
    int getNumberOfDoors() const { return numberOfDoors; }
    string getDriveType() const { return driveType; }
    bool getHasAC() const { return hasAC; }
    string getRegistrationNumber() const { return registrationNumber; }

    // setters
    void setBodyType(string bt) { bodyType = bt; }
    void setNumberOfDoors(int nd) { numberOfDoors = nd; }
    void setDriveType(string dt) { driveType = dt; }
    void setHasAC(bool ac) { hasAC = ac; }
    void setRegistrationNumber(string reg) { registrationNumber = reg; }

   
    void displayCarInfo() const {
        cout << "----- Car Details -----" << endl;
        displayVehicleInfo();
        cout << "  Body: " << bodyType
             << " | Doors: " << numberOfDoors
             << " | Drive: " << driveType
             << " | AC: " << (hasAC ? "Yes" : "No") << endl;

        if (registrationNumber == "")
            cout << "  Reg#: Not Registered" << endl;
        else
            cout << "  Reg#: " << registrationNumber << endl;
    }

    
    float calculateDepreciation() const {
        int age = 2026 - year;
        return mileage * 0.85f + age * 80000;
    }

    
    bool isRegistered() const {
        if (registrationNumber != "")
            return true;
        else
            return false;
    }

    
    string getCarSummary() const {
        return to_string(year) + " " + brand + " " + model + " (" + bodyType + ")";
    }
};
