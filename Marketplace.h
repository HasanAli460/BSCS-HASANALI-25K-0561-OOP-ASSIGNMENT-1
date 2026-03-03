#pragma once
#include <iostream>
#include <string>
#include "Listing.h"
using namespace std;

class Marketplace {
private:
    Listing* listings[100];
    int listingCount;
    const string marketplaceName; 
    double totalRevenue;
    bool isActive;
    string launchDate;

public:

    
    Marketplace() : marketplaceName("PakWheels Clone") {
        listingCount = 0;
        totalRevenue = 0.0;
        isActive = true;
        launchDate = "01-01-2026";
    }

    
    Marketplace(string name, string date) : marketplaceName(name) {
        listingCount = 0;
        totalRevenue = 0.0;
        isActive = true;
        launchDate = date;
    }

    string getMarketplaceName() const { return marketplaceName; }
    int getListingCount() const { return listingCount; }
    double getTotalRevenue() const { return totalRevenue; }
    bool getIsActive() const { return isActive; }
    void setIsActive(bool a) { isActive = a; }

    void addListing(Listing* l) {
        if (listingCount < 100) {
            listings[listingCount] = l;
            listingCount++;
            totalRevenue += Listing::getPlatformFee();
            cout << "Listing " << l->getListingID() << " added to marketplace." << endl;
        } else {
            cout << "Marketplace is full." << endl;
        }
    }

    void deleteListing(string id) {
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->getListingID() == id) {
                listings[i]->rejectListing();
                for (int j = i; j < listingCount - 1; j++)
                    listings[j] = listings[j + 1];
                listingCount--;
                cout << "Listing " << id << " removed." << endl;
                return;
            }
        }
        cout << "Listing not found." << endl;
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

    // const function 
    void showApprovedListings() const {
        cout << "\nAvailable Listings on " << marketplaceName << ":\n" << endl;
        bool found = false;
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->isAvailable()) {
                listings[i]->displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No approved listings right now." << endl;
    }

    
    void showAllListings() const {
        cout << "\nAll Listings (Admin View):\n" << endl;
        for (int i = 0; i < listingCount; i++)
            listings[i]->displayListing();
    }

    void searchByBrand(string brand) const {
        cout << "\nSearch results for brand: " << brand << "\n" << endl;
        bool found = false;
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->isAvailable() &&
                listings[i]->getVehicle() != nullptr &&
                listings[i]->getVehicle()->getBrand() == brand) {
                listings[i]->displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No results found." << endl;
    }

    void searchByModel(string model) const {
        cout << "\nSearch results for model: " << model << "\n" << endl;
        bool found = false;
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->isAvailable() &&
                listings[i]->getVehicle() != nullptr &&
                listings[i]->getVehicle()->getModel() == model) {
                listings[i]->displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No results found." << endl;
    }

    void filterByPrice(long long minP, long long maxP) const {
        cout << "\nListings between PKR " << minP << " and " << maxP << ":\n" << endl;
        bool found = false;
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->isAvailable() &&
                listings[i]->getAskingPrice() >= minP &&
                listings[i]->getAskingPrice() <= maxP) {
                listings[i]->displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No listings in this range." << endl;
    }

    void filterByYear(int fromYear, int toYear) const {
        cout << "\nListings from " << fromYear << " to " << toYear << ":\n" << endl;
        bool found = false;
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->isAvailable() && listings[i]->getVehicle() != nullptr) {
                int y = listings[i]->getVehicle()->getYear();
                if (y >= fromYear && y <= toYear) {
                    listings[i]->displayListing();
                    found = true;
                }
            }
        }
        if (!found)
            cout << "No listings in this year range." << endl;
    }

    void filterByMileage(float maxMileage) const {
        cout << "\nListings under " << maxMileage << " km:\n" << endl;
        bool found = false;
        for (int i = 0; i < listingCount; i++) {
            if (listings[i]->isAvailable() &&
                listings[i]->getVehicle() != nullptr &&
                listings[i]->getVehicle()->getMileage() <= maxMileage) {
                listings[i]->displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No listings under this mileage." << endl;
    }

    void displayMarketplaceStats() const {
        cout << "\n" << marketplaceName << " Stats:" << endl;
        cout << "Total Listings : " << listingCount << endl;
        cout << "Total Revenue  : PKR " << totalRevenue << endl;
        cout << "Status         : " << (isActive ? "Active" : "Inactive") << endl;
        cout << "Launch Date    : " << launchDate << endl;
    }
};






