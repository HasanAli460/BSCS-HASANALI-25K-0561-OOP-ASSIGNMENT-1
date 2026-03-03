#pragma once
#include <iostream>
#include <string>
#include "Vehicle.h"
using namespace std;

// Listing class  for  a car posted for sale on the marketplace
// just like on pakwheels each listing has a price, status, and a vehicle 
// aggregation: between listing and vehicle vehicle will still exsist if listing is destroyed 

class Listing {
private:
    //static
    static int totalListings;

    // static const bcz it will remain same for all
    static const float PLATFORM_FEE;

    string listingID;
    Vehicle* vehicle;   
    long long askingPrice;
    string status;       
    string datePosted;
    string sellerID;

public:

    Listing(string id, Vehicle* v, long long price, string date, string seller) {
        listingID = id;
        vehicle = v;
        askingPrice = price;
        status = "Pending"; 
        datePosted = date;
        sellerID = seller;
        totalListings++;    
    }

    // destructor 
    ~Listing() {
        totalListings--;
        
    }

    // getters
    string getListingID() const { return listingID; }
    Vehicle* getVehicle() const { return vehicle; }
    long long getAskingPrice() const { return askingPrice; }
    string getStatus() const { return status; }
    string getDatePosted() const { return datePosted; }
    string getSellerID() const { return sellerID; }

    // setters
    void setAskingPrice(long long p) { askingPrice = p; }
    void setStatus(string s) { status = s; }

    // static functions to access static memebers
    static int getTotalListings() { return totalListings; }
    static float getPlatformFee() { return PLATFORM_FEE; }

    void displayListing() const {
        cout << "============================" << endl;
        cout << "Listing ID : " << listingID << endl;
        cout << "Status     : " << status << endl;
        cout << "Price      : PKR " << askingPrice << endl;
        cout << "Posted On  : " << datePosted << endl;
        cout << "Seller ID  : " << sellerID << endl;

        if (vehicle != nullptr)
            vehicle->displayVehicleInfo();
    }

    
    void approveListing() {
        status = "Approved";
    }

    
    void rejectListing() {
        status = "Rejected";
    }

    
    void markAsSold() {
        status = "Sold";
    }

    
    bool isAvailable() const {
        if (status == "Approved")
            return true;
        else
            return false;
    }
};


int Listing::totalListings = 0;
const float Listing::PLATFORM_FEE = 500.0f;
