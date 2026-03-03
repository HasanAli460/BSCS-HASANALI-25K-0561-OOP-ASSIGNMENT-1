#pragma once
#include <iostream>
#include <string>
using namespace std;


class Engine {
private:
    const int cylinderCount;   
    string fuelType;           
    float engineDisplacement;  //in cc
    int horsepower;
    string transmissionType;   

public:

    // default constructor 
    Engine() : cylinderCount(4) {
        fuelType = "Petrol";
        engineDisplacement = 1300;
        horsepower = 85;
        transmissionType = "Manual";
    }

    // parameterized constructor 
    Engine(int cyl, string fuel, float disp, int hp, string trans)
        : cylinderCount(cyl) {
        fuelType = fuel;
        engineDisplacement = disp;
        horsepower = hp;
        transmissionType = trans;
    }

    // copy constructor - used because of cylindercount is const  
    Engine(const Engine& other) : cylinderCount(other.cylinderCount) {
        fuelType = other.fuelType;
        engineDisplacement = other.engineDisplacement;
        horsepower = other.horsepower;
        transmissionType = other.transmissionType;
    }

    // getters
    int getCylinderCount() const { return cylinderCount; }
    string getFuelType() const { return fuelType; }
    float getEngineDisplacement() const { return engineDisplacement; }
    int getHorsepower() const { return horsepower; }
    string getTransmissionType() const { return transmissionType; }

    // setters 
    void setFuelType(string f) { fuelType = f; }
    void setEngineDisplacement(float e) { engineDisplacement = e; }
    void setHorsepower(int h) { horsepower = h; }
    void setTransmissionType(string t) { transmissionType = t; }

    //set this function const because i dont want changes in this 
    void displayEngineInfo() const {
        cout << "  Engine: " << cylinderCount << " cylinders, "
             << engineDisplacement << "cc, "
             << fuelType << ", "
             << transmissionType << ", "
             << horsepower << "hp" << endl;
    }

    
    bool isHybrid() const {
        if (fuelType == "Hybrid")
            return true;
        else
            return false;
    }

    
    bool isElectric() const {
        if (fuelType == "Electric")
            return true;
        else
            return false;
    }

    
    string getEngineSummary() const {
        return to_string(cylinderCount) + "-cyl " +
               to_string((int)engineDisplacement) + "cc " +
               fuelType + " " + transmissionType;
    }
};
