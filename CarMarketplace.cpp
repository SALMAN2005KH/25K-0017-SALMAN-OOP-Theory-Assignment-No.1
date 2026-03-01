#include <iostream>
#include <string>
using namespace std;

class Vehicle 
{
private:
    int vehicleId;
    string brandName;
    string modelName;
    int manufacturingYear;
    double price;
    int mileage;

public:
    static int totalVehicles;
    string vehicleType;   // removed const

    Vehicle() : vehicleId(0), brandName(""),
                modelName(""), manufacturingYear(0),
                price(0), mileage(0), vehicleType("Car") {
        totalVehicles++;
    }

    Vehicle(int id, string brand, string model, int year, double vehiclePrice, int vehicleMileage)
        : vehicleId(id), brandName(brand),
          modelName(model), manufacturingYear(year),
          price(vehiclePrice), mileage(vehicleMileage), vehicleType("Car") {
        totalVehicles++;
    }

    Vehicle(const Vehicle &other)
        : vehicleId(other.vehicleId),
          brandName(other.brandName), modelName(other.modelName),
          manufacturingYear(other.manufacturingYear),
          price(other.price), mileage(other.mileage),
          vehicleType("Car") {
        totalVehicles++;
    }

    int getVehicleId() const { return vehicleId; }
    string getBrandName() const { return brandName; }
    string getModelName() const { return modelName; }
    int getManufacturingYear() const { return manufacturingYear; }
    double getPrice() const { return price; }
    int getMileage() const { return mileage; }

    void displayVehicle() const {
        cout << "ID: " << vehicleId
             << " | " << brandName << " " << modelName
             << " | Year: " << manufacturingYear
             << " | Price: " << price
             << " | Mileage: " << mileage << endl;
    }
};

int Vehicle::totalVehicles = 0;

class Listing 
{
private:
    Vehicle vehicle;
    bool approved;

public:
    Listing() : approved(false) {}

    Listing(const Vehicle& vehicleObject)
        : vehicle(vehicleObject), approved(false) {}

    void approveListing() { approved = true; }
    void removeListing() { approved = false; }
    bool isApproved() const { return approved; }

    const Vehicle& getVehicle() const { return vehicle; }

    void displayListing() const {
        if (approved) {
            vehicle.displayVehicle();
        }
    }
};

class FavoriteList 
{
private:
    Listing favoriteListings[5];
    int favoriteCount;

public:
    FavoriteList() : favoriteCount(0) {}

    void addToFavorites(const Listing& listingObject) {
        if (favoriteCount < 5 && listingObject.isApproved()) {
            favoriteListings[favoriteCount++] = listingObject;
        }
    }

    void displayFavorites() const {
        cout << "\n---- Favorite Vehicles ----" << endl;
        for (int i = 0; i < favoriteCount; i++) {
            favoriteListings[i].displayListing();
        }
    }
};

class User {
protected:
    string userName;
    string emailAddress;

public:
    User() : userName(""), emailAddress("") {}
    User(string name, string email)
        : userName(name), emailAddress(email) {}

    virtual void displayUser() const {
        cout << "User Name: " << userName
             << " | Email: " << emailAddress << endl;
    }
};

class Buyer : public User {
private:
    FavoriteList favoriteList;

public:
    Buyer(string name, string email) : User(name, email) {}

    void saveFavoriteVehicle(const Listing& listingObject) {
        favoriteList.addToFavorites(listingObject);
    }

    void viewFavoriteVehicles() const {
        favoriteList.displayFavorites();
    }

    void sendMessageToSeller(string sellerName, string messageText) const {
        cout << "\n----- New Message -----" << endl;
        cout << "From: " << userName << endl;
        cout << "To: " << sellerName << endl;
        cout << "Message: " << messageText << endl;
        cout << "-----------------------" << endl;
    }
};

class Seller : public User {
private:
    Listing sellerListings[5];
    int listingCount;

public:
    Seller(string name, string email)
        : User(name, email), listingCount(0) {}

    void addListing(const Listing& listingObject) {
        if (listingCount < 5) {
            sellerListings[listingCount++] = listingObject;
        }
    }

    void deleteListing(int index) {
        if (index >= 0 && index < listingCount) {
            sellerListings[index].removeListing();
        }
    }

    void displayMyListings() const {
        cout << "\n--- Seller Listings ---" << endl;
        for (int i = 0; i < listingCount; i++) {
            sellerListings[i].displayListing();
        }
    }
};

class Admin : public User {
public:
    Admin(string name, string email)
        : User(name, email) {}

    void approveListing(Listing &listingObject) {
        listingObject.approveListing();
    }

    void removeListing(Listing &listingObject) {
        listingObject.removeListing();
    }
};

class Marketplace {
private:
    Listing allListings[10];
    int listingCount;

public:
    static int totalUsers;

    Marketplace() : listingCount(0) {}

    void addListing(const Listing& listingObject) {
        if (listingCount < 10) {
            allListings[listingCount++] = listingObject;
        }
    }

    void displayAllListings() const {
        cout << "\n--- All Approved Listings ---" << endl;
        for (int i = 0; i < listingCount; i++) {
            allListings[i].displayListing();
        }
    }

    void searchByBrand(string searchBrand) const {
        cout << "\n--- Search Result (Brand: "
             << searchBrand << ") ---" << endl;
        for (int i = 0; i < listingCount; i++) {
            if (allListings[i].getVehicle().getBrandName() == searchBrand) {
                allListings[i].displayListing();
            }
        }
    }
};

int Marketplace::totalUsers = 0;

int main() {
    Vehicle carOne(1, "Toyota", "Corolla", 2020, 2500000, 50000);
    Vehicle carTwo(2, "Honda", "Civic", 2021, 3200000, 40000);

    Listing listingOne(carOne);
    Listing listingTwo(carTwo);

    Admin admin("Admin", "admin@marketplace.com");
    admin.approveListing(listingOne);
    admin.approveListing(listingTwo);

    Seller seller("Ali", "ali@gmail.com");
    seller.addListing(listingOne);
    seller.addListing(listingTwo);

    Buyer buyer("Ahmed", "ahmed@gmail.com");
    buyer.saveFavoriteVehicle(listingOne);

    Marketplace marketplace;
    marketplace.addListing(listingOne);
    marketplace.addListing(listingTwo);

    marketplace.displayAllListings();
    marketplace.searchByBrand("Toyota");

    buyer.viewFavoriteVehicles();
    buyer.sendMessageToSeller("Ali", "Is this car still available?");

    return 0;
}