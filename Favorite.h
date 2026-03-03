#pragma once
#include <iostream>
#include <string>
#include "Listing.h"
using namespace std;


class Favorite {
private:
    string favoriteID;
    Listing* savedListing;  // (aggregation)
    string buyerID;
    string dateSaved;
    string notes;         

public:

    // parameterized constructor 
    Favorite(string fid, Listing* l, string buyer, string date) {
        favoriteID = fid;
        savedListing = l;
        buyerID = buyer;
        dateSaved = date;
        notes = "";  
    }

    // copy constructor 
    Favorite(const Favorite& other) {
        favoriteID = other.favoriteID;
        savedListing = other.savedListing;  
        buyerID = other.buyerID;
        dateSaved = other.dateSaved;
        notes = other.notes;
    }

    // getters
    string getFavoriteID() const { return favoriteID; }
    Listing* getSavedListing() const { return savedListing; }
    string getBuyerID() const { return buyerID; }
    string getDateSaved() const { return dateSaved; }
    string getNotes() const { return notes; }

    // setter - 
    void setNotes(string n) { notes = n; }
// const function 
    void displayFavorite() const {
        cout << "Favorite ID : " << favoriteID << endl;
        cout << "Saved On    : " << dateSaved << endl;

        if (notes == "")
            cout << "Notes       : None" << endl;
        else
            cout << "Notes       : " << notes << endl;

        if (savedListing != nullptr)
            savedListing->displayListing();
        else
            cout << "Listing no longer exists." << endl;
    }

    
    bool isStillAvailable() const {
        if (savedListing != nullptr && savedListing->isAvailable())
            return true;
        else
            return false;
    }

    
    void updateNote(string newNote) {
        notes = newNote;
        cout << "Note updated for favorite " << favoriteID << endl;
    }

    
    void printSummary() const {
        cout << "[" << favoriteID << "] Saved: " << dateSaved;
        if (savedListing != nullptr)
            cout << " | Price: PKR " << savedListing->getAskingPrice();
        cout << endl;
    }
};
