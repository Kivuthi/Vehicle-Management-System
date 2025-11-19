
#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace std;

// Global variable
string companyName = "AutoTech Industries";

//Task one
// Base Class
class Vehicle {
protected:
    string brand;
    string model;
public:
    static int count; // static variable


//constructor
    Vehicle(string b, string m) {
        brand = b;
        model = m;
        count++;
    }

    virtual void displayInfo() {
        cout << "Brand: " << brand << ", Model: " << model << endl;
    }

    // Task 4: update model
    void updateModel() {
        string newModel; // local variable
        cout << "Enter new model: ";
        cin >> newModel;
        model = newModel;
    }

    virtual string getInfoString() {
        return brand + " " + model;
    }
};

int Vehicle::count = 0;

//Task 2
// Derived Class Car
class Car : public Vehicle {
    int seats;
public:
    Car(string b, string m, int s) : Vehicle(b, m) {
        if (s < 0)
            throw invalid_argument("Seats cannot be negative!");
        seats = s;
    }

    void displayInfo() override {
        cout << "[Car] Brand: " << brand << ", Model: " << model << ", Seats: " << seats << endl;
    }

    string getInfoString() override {
        return "Car " + brand + " " + model + " " + to_string(seats);
    }
};

// Derived Class Motorbike
class Motorbike : public Vehicle {
    int engineCapacity;
public:
    Motorbike(string b, string m, int cc) : Vehicle(b, m) {
        if (cc < 0)
            throw invalid_argument("Engine capacity cannot be negative!");
        engineCapacity = cc;
    }

    void displayInfo() override {
        cout << "[Motorbike] Brand: " << brand << ", Model: " << model << ", Engine: " << engineCapacity << "cc" << endl;
    }

    string getInfoString() override {
        return "Motorbike " + brand + " " + model + " " + to_string(engineCapacity);
    }
};

int main() {
    try {
        // Creating objects
        Vehicle* vehicles[4];

        vehicles[0] = new Car("Toyota", "Corolla", 5);
        vehicles[1] = new Car("Honda", "Civic", 4);
        vehicles[2] = new Motorbike("Yamaha", "MT07", 689);
        vehicles[3] = new Motorbike("Suzuki", "GSX", 750);

        cout << "Company: " << companyName << endl;
        cout << "Total Vehicles: " << Vehicle::count << "\n\n";

        //Task 3
        // Polymorphism
        cout << "Displaying Vehicle Information:\n";
        for (int i = 0; i < 4; i++) {
            vehicles[i]->displayInfo();
        }

        //Task 5
        // File handling
        ofstream outfile("vehicles.txt");
        for (int i = 0; i < 4; i++) {
            outfile << vehicles[i]->getInfoString() << endl;
        }
        outfile.close();

        cout << "\nData written to vehicles.txt\n";

        // Reading back
        ifstream infile("vehicles.txt");
        string line;
        cout << "\nReading file contents:\n";
        while (getline(infile, line)) {
            cout << line << endl;
        }
        infile.close();

    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
