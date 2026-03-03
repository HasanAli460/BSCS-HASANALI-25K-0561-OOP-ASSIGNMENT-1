#pragma once
#include <iostream>
#include <string>
#include "Person.h"
#include "Favorite.h"
#include "Message.h"
using namespace std;

class Buyer : public Person {
private:
    Favorite* favorites[50];
    int favoriteCount;
    long long budget;
    string preferredCity;
    int searchCount;

public:

    // default constructor - 
    Buyer() : Person() {
        favoriteCount = 0;
        budget = 0;
        preferredCity = "Any";
        searchCount = 0;
    }

    // parameterized constructor - 
    Buyer(string id, string n, string e, string phone, string pass)
        : Person(id, n, e, phone, pass) {
        favoriteCount = 0;
        budget = 0;
        preferredCity = "Any";
        searchCount = 0;
    }

    // copy constructor
    Buyer(const Buyer& other)
        : Person(other.personID, other.name, other.email, other.phoneNumber, other.passwordHash) {
        favoriteCount = other.favoriteCount;
        budget = other.budget;
        preferredCity = other.preferredCity;
        searchCount = other.searchCount;
        for (int i = 0; i < favoriteCount; i++)
            favorites[i] = other.favorites[i];
    }

    long long getBudget() const { return budget; }
    string getPreferredCity() const { return preferredCity; }
    int getFavoriteCount() const { return favoriteCount; }
    int getSearchCount() const { return searchCount; }
    void setBudget(long long b) { budget = b; }
    void setPreferredCity(string c) { preferredCity = c; }

    void addToFavorites(Favorite* f) {
        if (favoriteCount < 50) {
            favorites[favoriteCount] = f;
            favoriteCount++;
            cout << "Listing saved to favorites." << endl;
        } else {
            cout << "Favorites list is full." << endl;
        }
    }

    void removeFavorite(string id) {
        for (int i = 0; i < favoriteCount; i++) {
            if (favorites[i]->getFavoriteID() == id) {
                for (int j = i; j < favoriteCount - 1; j++)
                    favorites[j] = favorites[j + 1];
                favoriteCount--;
                cout << "Removed from favorites." << endl;
                return;
            }
        }
        cout << "Favorite not found." << endl;
    }

    void viewFavorites() const {
        if (favoriteCount == 0) {
            cout << "No favorites saved yet." << endl;
            return;
        }
        cout << "\n" << name << "'s Favorites:\n" << endl;
        for (int i = 0; i < favoriteCount; i++)
            favorites[i]->displayFavorite();
    }

    void recordSearch() {
        searchCount++;
    }

    void displayProfile() const override {
        Person::displayProfile();
        cout << "Role   : Buyer" << endl;
        cout << "Budget : PKR " << budget << endl;
        cout << "City   : " << preferredCity << endl;
    }

    string getRole() const override {
        return "Buyer";
    }
};







