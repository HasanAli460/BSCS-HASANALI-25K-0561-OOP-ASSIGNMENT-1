// main.cpp
// Car Marketplace System - CS1004 OOP Assignment 1

#include <iostream>
#include <string>
#include "Engine.h"
#include "Location.h"
#include "Vehicle.h"
#include "Car.h"
#include "Message.h"
#include "Listing.h"
#include "Favorite.h"
#include "Person.h"
#include "Seller.h"
#include "Buyer.h"
#include "Admin.h"
#include "Marketplace.h"

using namespace std;

int main() {

    cout << "Welcome to PakWheels Console based  System" << endl;

    
    Engine e1(8, "Petrol", 4400.0f, 600, "Automatic");
    Location loc1("Karachi", "Sindh", "75500");
    Car* car1 = new Car("BMW", "M5", 2022, 18000.0f, "Carbon Black",
                        e1, loc1, "Sedan", 4, "AWD", true, "KHI-2022-M5X");

   

    Engine e2(0, "Electric", 0.0f, 670, "Single Speed");
    Location loc2("Lahore", "Punjab", "54000");
    Car* car2 = new Car("BYD", "Shark 6", 2024, 8000.0f, "Glacier White",
                        e2, loc2, "SUV", 4, "AWD", true, "LHR-2024-BYD");

    

    Engine e3(6, "Petrol", 2500.0f, 203, "Automatic");
    Location loc3("Islamabad", "ICT", "44000");
    Car* car3 = new Car("Toyota", "Mark X", 2014, 65000.0f, "Pearl White",
                        e3, loc3, "Sedan", 4, "RWD", true, "ISB-2014-MRX");

    // sellers
    Seller seller1("S001", "Hasan Ali", "hasan@gmail.com", "03001234567", "pass123");
    seller1.setShopName("Toyota Central Motors");

    Seller seller2("S002", "Hussain", "hussain@gmail.com", "03111234567", "pass456");
    seller2.setShopName("Dewan Motors");

    // buyers
    Buyer buyer1("B001", "Saad", "saad@gmail.com", "03211234567", "buypass1");
    buyer1.setBudget(12000000);
    buyer1.setPreferredCity("Karachi");

    Buyer buyer2("B002", "Muneeb", "muneeb@gmail.com", "03451234567", "buypass2");
    buyer2.setBudget(9000000);
    buyer2.setPreferredCity("Lahore");

    // admin
    Admin admin1("A001", "Suneel Munj", "suneel@pakwheels.com", "03331234567", "adminpass", 9999);

    // listings
    Listing* l1 = new Listing("L001", car1, 11500000, "01-03-2026", seller1.getPersonID());
    Listing* l2 = new Listing("L002", car2, 8900000, "01-03-2026", seller2.getPersonID());
    Listing* l3 = new Listing("L003", car3, 4200000, "02-03-2026", seller1.getPersonID());

    seller1.createListing(l1);
    seller1.createListing(l3);
    seller2.createListing(l2);

    // marketplace
    Marketplace market("PakWheels Clone", "01-03-2026");
    market.addListing(l1);
    market.addListing(l2);
    market.addListing(l3);

    // admin approves l1 and l2, l3 stays pending
    cout << "\nAdmin approving listings..." << endl;
    admin1.approveListing(l1);
    admin1.approveListing(l2);

    // buyers save favorites
    Favorite* fav1 = new Favorite("FAV001", l1, buyer1.getPersonID(), "02-03-2026");
    fav1->setNotes("Looks clean, check service history before meeting");
    buyer1.addToFavorites(fav1);

    Favorite* fav2 = new Favorite("FAV002", l2, buyer2.getPersonID(), "02-03-2026");
    fav2->setNotes("EV hai, confirm charging setup at home first");
    buyer2.addToFavorites(fav2);

    // buyers send messages to sellers
    
    Message* msg1 = new Message("MSG001", buyer1.getPersonID(), seller1.getPersonID(),
        "Bhai is BMW ki condition kaisi hai? Koi accident history toh nahi? Price mein thora flexibility hai?",
        "02-03-2026 10:30");
    seller1.receiveMessage(msg1);
    cout << "Saad sent a message to Hasan Ali" << endl;

    
    Message* msg2 = new Message("MSG002", buyer2.getPersonID(), seller2.getPersonID(),
        "Bhai EV ka insurance aur registration Karachi mein easy hai? First time EV le raha hun.",
        "02-03-2026 11:15");
    seller2.receiveMessage(msg2);
    cout << "Muneeb sent a message to Hussain" << endl;

    
    Message* msg3 = new Message("MSG003", buyer1.getPersonID(), seller1.getPersonID(),
        "Mark X ka import year kya hai? Local ya imported? Mileage genuine lagta hai?",
        "02-03-2026 12:00");
    seller1.receiveMessage(msg3);
    cout << "Saad sent a message to Hasan Ali" << endl;

    
    cout << "\nSeller inboxes:\n" << endl;
    seller1.viewMessages();
    seller2.viewMessages();

    int choice = 0;

    while (true) {
        cout << "\nMain Menu" << endl;
        cout << "1.  Show approved listings" << endl;
        cout << "2.  Search by brand" << endl;
        cout << "3.  Search by model" << endl;
        cout << "4.  Filter by price range" << endl;
        cout << "5.  Filter by year range" << endl;
        cout << "6.  Filter by max mileage" << endl;
        cout << "7.  Update listing price" << endl;
        cout << "8.  Delete a listing" << endl;
        cout << "9.  View seller listings" << endl;
        cout << "10. View buyer favorites" << endl;
        cout << "11. Admin view all listings" << endl;
        cout << "12. Admin approve a listing" << endl;
        cout << "13. Admin  reject a listing" << endl;
        cout << "14. Marketplace stats" << endl;
        cout << "15. Total users and listings" << endl;
        cout << "0.  Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Goodbye!" << endl;
            break;
        }
        else if (choice == 1) {
            market.showApprovedListings();
        }
        else if (choice == 2) {
            string brand;
            cout << "Enter brand (e.g. BMW, Toyota, BYD): ";
            cin >> brand;
            market.searchByBrand(brand);
        }
        else if (choice == 3) {
            string model;
            cout << "Enter model (e.g. M5, Mark X): ";
            cin >> model;
            market.searchByModel(model);
        }
        else if (choice == 4) {
            long long minP, maxP;
            cout << "Enter min price: ";
            cin >> minP;
            cout << "Enter max price: ";
            cin >> maxP;
            market.filterByPrice(minP, maxP);
        }
        else if (choice == 5) {
            int y1, y2;
            cout << "Enter from year: ";
            cin >> y1;
            cout << "Enter to year: ";
            cin >> y2;
            market.filterByYear(y1, y2);
        }
        else if (choice == 6) {
            float maxKm;
            cout << "Enter max mileage (km): ";
            cin >> maxKm;
            market.filterByMileage(maxKm);
        }
        else if (choice == 7) {
            string id;
            long long price;
            cout << "Enter listing ID: ";
            cin >> id;
            cout << "Enter new price: ";
            cin >> price;
            market.updateListingPrice(id, price);
        }
        else if (choice == 8) {
            string id;
            cout << "Enter listing id to delete: ";
            cin >> id;
            market.deleteListing(id);
        }
        else if (choice == 9) {
            cout << "1. Hasan Ali\n2. Hussain\nChoice: ";
            int s;
            cin >> s;
            if (s == 1) seller1.viewMyListings();
            else if (s == 2) seller2.viewMyListings();
            else cout << "Invalid choice." << endl;
        }
        else if (choice == 10) {
            cout << "1. Saad\n2. Muneeb\nChoice: ";
            int b;
            cin >> b;
            if (b == 1) buyer1.viewFavorites();
            else if (b == 2) buyer2.viewFavorites();
            else cout << "Invalid choice." << endl;
        }
        else if (choice == 11) {
            market.showAllListings();
        }
        else if (choice == 12) {
            string id;
            cout << "Enter listing ID to approve: ";
            cin >> id;
            if (id == "L001") admin1.approveListing(l1);
            else if (id == "L002") admin1.approveListing(l2);
            else if (id == "L003") admin1.approveListing(l3);
            else cout << "Listing not found." << endl;
        }
        else if (choice == 13) {
            string id;
            cout << "Enter listing ID to reject: ";
            cin >> id;
            if (id == "L001") admin1.rejectListing(l1);
            else if (id == "L002") admin1.rejectListing(l2);
            else if (id == "L003") admin1.rejectListing(l3);
            else cout << "Listing not found." << endl;
        }
        else if (choice == 14) {
            market.displayMarketplaceStats();
            cout << endl;
            admin1.displayStats();
        }
        else if (choice == 15) {
            cout << "Total Users    : " << Person::getTotalUsers() << endl;
            cout << "Total Listings : " << Listing::getTotalListings() << endl;
            cout << "Platform Fee   : PKR " << Listing::getPlatformFee() << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    }

    // free  memory
    delete car1;
    delete car2;
    delete car3;
    delete l1;
    delete l2;
    delete l3;
    delete fav1;
    delete fav2;
    delete msg1;
    delete msg2;
    delete msg3;

    return 0;
}






