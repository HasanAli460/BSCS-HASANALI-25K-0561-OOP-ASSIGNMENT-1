#pragma once
#include <iostream>
#include <string>
#include "Engine.h"
#include "Location.h"
using namespace std;


class Vehicle {
protected:
    // used protected so Car class can access these directly,
    //if i used private the car class which is the child class cant access 
    string brand;
    string model;
    int year;
    float mileage;     // in km
    string color;
    Engine engine;     // composition - Engine is part of Vehicle
    Location location; //   composition- Location is part of Vehicle

public:

   
    Vehicle() {
        brand = "Unknown";
        model = "Unknown";
        year = 2020;
        mileage = 0;
        color = "White";
        
    }

    // parameterized constructor 
    Vehicle(string b, string m, int y, float mil, string col, Engine eng, Location loc)
        : engine(eng), location(loc) {
        brand = b;
        model = m;
        year = y;
        mileage = mil;
        color = col;
    }

    // copy constructor - 
    Vehicle(const Vehicle& other) : engine(other.engine), location(other.location) {
        brand = other.brand;
        model = other.model;
        year = other.year;
        mileage = other.mileage;
        color = other.color;
    }

    // getters
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    int getYear() const { return year; }
    float getMileage() const { return mileage; }
    string getColor() const { return color; }
    Engine& getEngine() { return engine; }
    Location& getLocation() { return location; }

    // setters
    void setBrand(string b) { brand = b; }
    void setModel(string m) { model = m; }
    void setYear(int y) { year = y; }
    void setMileage(float m) { mileage = m; }
    void setColor(string c) { color = c; }

    void displayVehicleInfo() const {
        cout << year << " " << brand << " " << model
             << " | Color: " << color
             << " | Mileage: " << mileage << " km" << endl;
        engine.displayEngineInfo();
        location.displayLocationInfo();
    }

    
    // i just made a simple formula
    float calculateDepreciation() const {
        int age = 2026 - year;
        return mileage * 0.5f + age * 50000;
    }

    
    int getAge() const {
        return 2026 - year;
    }

    
    bool isElectricVehicle() const {
        return engine.isElectric();
    }
};
