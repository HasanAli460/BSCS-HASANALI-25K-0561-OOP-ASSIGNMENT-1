#pragma once
#include <iostream>
#include <string>
#include "Person.h"
#include "Listing.h"
#include "Message.h"
using namespace std;


class Seller : public Person {
private:
    Listing* listings[50];  
    int listingCount;
    double rating;          
    Message* inbox[50];     
    int messageCount;
    string shopName;        

public:

    Seller(string id, string n, string e, string phone, string pass)
        : Person(id, n, e, phone, pass) {
        listingCount = 0;
        rating = 0.0;
        messageCount = 0;
        shopName = "Individual Seller";  
    }

    
    Seller(const Seller& other) : Person(other.personID, other.name, other.email, other.phoneNumber, other.passwordHash) {
        listingCount = other.listingCount;
        rating = other.rating;
        messageCount = other.messageCount;
        shopName = other.shopName;

        for (int i = 0; i < listingCount; i++)
            listings[i] = other.listings[i];

        for (int i = 0; i < messageCount; i++)
            inbox[i] = other.inbox[i];
    }

    
    double getRating() const { return rating; }
    int getListingCount() const { return listingCount; }
    string getShopName() const { return shopName; }

    
    void setRating(double r) { rating = r; }
    void setShopName(string s) { shopName = s; }

    // adds a new listing to sellers list
    void createListing(Listing* l) {
        if (listingCount < 50) {
            listings[listingCount] = l;
            listingCount++;
            cout << "Listing added by " << name << endl;
        } else {
            cout << "Cannot add more listings, limit reached." << endl;
        }
    }

    // removes a listing by id shifts remaining ones left
    void removeListing(string id) {
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->getListingID() == id) {
                
                for (int j = i; j < listingCount - 1; j++)
                    listings[j] = listings[j + 1];
                listingCount--;
                cout << "Listing " << id << " removed from seller." << endl;
                return;
            }
        }
        cout << "Listing not found." << endl;
    }


    void viewMyListings() const {
        if (listingCount == 0) {
            cout << "No listings posted yet." << endl;
            return;
        }
        cout << "===== Listings by " << name << " =====" << endl;
        for (int i = 0; i < listingCount; i++)
            listings[i]->displayListing();
    }

    
    void receiveMessage(Message* m) {
        if (messageCount < 50) {
            inbox[messageCount] = m;
            messageCount++;
            cout << "New message received from: " << m->getSenderID() << endl;
        } else {
            cout << "Inbox full." << endl;
        }
    }

    
    void viewMessages() const {
        if (messageCount == 0) {
            cout << "No messages." << endl;
            return;
        }
        cout << "===== Inbox of " << name << " =====" << endl;
        for (int i = 0; i < messageCount; i++) {
            inbox[i]->displayMessage();
            inbox[i]->markAsRead();
        }
    }

    
    void updateListingPrice(string id, long long newPrice) {
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->getListingID() == id) {
                listings[i]->setAskingPrice(newPrice);
                cout << "Price updated to PKR " << newPrice << endl;
                return;
            }
        }
        cout << "Listing not found." << endl;
    }

    void displayProfile() const override {
        Person::displayProfile();
        cout << "Role   : Seller" << endl;
        cout << "Shop   : " << shopName << endl;
        cout << "Rating : " << rating << "/5" << endl;
        cout << "Listings: " << listingCount << endl;
    }

    string getRole() const override {
        return "Seller";
    }
};
