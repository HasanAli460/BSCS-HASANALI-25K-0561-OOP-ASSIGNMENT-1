#pragma once
#include <iostream>
#include <string>
using namespace std;


class Location {
private:
    string city;
    string province;
    string zipCode;
    const string countryCode;  
    bool isVerified;           

public:

    

    Location() : countryCode("PK") {
        city = "Unknown";
        province = "Unknown";
        zipCode = "00000";
        isVerified = false;
    }

    
    Location(string c, string p, string z) : countryCode("PK") {
        city = c;
        province = p;
        zipCode = z;
        isVerified = true;
    }

    
    Location(const Location& other) : countryCode("PK") {
        city = other.city;
        province = other.province;
        zipCode = other.zipCode;
        isVerified = other.isVerified;
    }

    // getters
    string getCity() const { return city; }
    string getProvince() const { return province; }
    string getZipCode() const { return zipCode; }
    string getCountryCode() const { return countryCode; }
    bool getIsVerified() const { return isVerified; }

    // setters - 
    void setCity(string c) { city = c; }
    void setProvince(string p) { province = p; }
    void setZipCode(string z) { zipCode = z; }
    void setIsVerified(bool v) { isVerified = v; }

    void displayLocationInfo() const {
        cout << "  Location: " << city << ", " << province << ", " << countryCode << endl;
    }

    
    string getFullAddress() const {
        return city + ", " + province + " - " + zipCode;
    }

    
    bool isSameCity(const Location& other) const {
        if (city == other.city)
            return true;
        else
            return false;
    }

    
    bool isValid() const {
        if (city != "Unknown" && province != "Unknown")
            return true;
        else
            return false;
    }
};
