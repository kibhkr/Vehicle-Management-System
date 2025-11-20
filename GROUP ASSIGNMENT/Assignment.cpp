// This vehicle management system demonstrates the applicattion of object-oriented programming principes in C++. It employs inheritance, polymorphism, exception handling and file processing to model and manage different types of vehicles.

#include <iostream> // standard c++ library
#include <fstream>
#include <string>
using namespace std;

string companyName = "AutoTech Industries"; // Global variable

class Vehicle { // Base class
    protected:
    string brand;
    string model;

    public:
    static int count; // variable to track total vehicles

    // Constructor
    Vehicle(string b, string m) {
        brand = b;
        model = m;
        count++; // update count
    }

    // virtual method for polymorphism
    virtual void displayInfo(){
        cout << "Brand: " << brand << ", Model: " << model << endl;
    }

    // metthod to update model 
    void updateModel() {
        string newModel;          // local temporary variable
        cout << "Enter new model for " << brand << ": "; // prompt useer to enter new model
        cin >> newModel;             // grab the input and store it in variable newModel.
        model = newModel;            //update instance variable.
    }

    // for file writing
    virtual string toString() {
        return brand + "  " + model;
    }
};


// initialize static count
int Vehicle::count = 0;

//derived class car
class Car: public Vehicle {
    private:
    int seats;

    public:
    // constructor
    Car(string b, string m, int s): Vehicle(b, m) {
        brand = b;
        model = m;
        count ++;

        if (s < 0){ // conditional statement.
            throw invalid_argument("Invalid number of seats!"); // throw error if no of seats < 0
        }

            seats = s;
    }
        //  override displayInfo()
        void displayInfo() override{ 
            cout << "[Car] Brand: " << brand << ", Model: " << model << ", Seats: " << seats << endl;
        }

        // convert to string for file writing
        string toString() override {
            return "Car " + brand + " " + model + " " + to_string(seats);
        } 
    };

    // derived class motorbike
    class Motorbike: public Vehicle {
        private:
        int engineCapacity;

        public:
        // constructor
        Motorbike(string b, string m, int ec) : Vehicle(b, m) {
            brand = b;
            model = m;
            count ++;

            if(ec < 0){ // condition to check engine capacity
                throw invalid_argument("Invalid engine capacity!"); // throw an error if ec is less than 0
            }

            engineCapacity = ec; // reassigning the variable(engine capacity) to ec
        }

        // override displayInfo()
        void displayInfo() override {
            cout << "[Motorbike] Brand: " << brand << ", Model: " << model << ", Engine Capacity: " << engineCapacity << "cc" << endl;
        }

        // convert to string for file writing
        string toString() override {
            return "Motorbike " + brand + " " + model + " " + to_string(engineCapacity);
        }
    };

    // MAIN PROGRAM 
    int main(){
        cout << companyName << "Vehicle Management System" << endl;

        // array of vehicle pointers
        Vehicle* vehicles[4];

        try {
            // creating two cars and two motorbike objects
            vehicles[0] = new Car("Toyota", "Corolla", 5);
            vehicles[1] = new Car("Honda", "Civic", 4);

            vehicles[2] = new Motorbike("Yamaha", "R1", 1000);
            vehicles[3] = new Motorbike("Kawasaki", "ZX10", 750);
        }

        catch (exception& e) {
            // exception handling
            cout << "Error: " << e.what() << endl;
            return 1;
        }

        // display number of vehicles 
        cout << "Total Vehicles Created: " << Vehicle::count << endl;

        // polymorphism loop
        cout << "Vehicle Details" << endl;
        for(int i = 0; i < 4; i++){
            vehicles[i] -> displayInfo();
        }

        // write to file
        ofstream fout("vehicles.txt");
        if (fout.is_open()) {
            for (int i = 0; i < 4; i++){
             fout << vehicles[i] ->toString() << endl;
            }
            fout.close();
        }

        // Read from file
        cout << "Reading back from file";
        ifstream fin("vehicles.txt");
        string line;

        while (getline(fin, line)) {
            cout << line << endl;
        }
        fin.close();

        // cleanup
        for (int i = 0; i < 4; i++){
            delete vehicles[i];
        }

        cout << "Program Completed successfully" << endl;

        return 0;
    }
