#include <iostream>
#include <vector>
#include <limits>
// #include <algorithm>
// #include <cctype>
// #include <unordered_map>
#include <string>
#include <fstream>
using namespace std;

// Tasks/Function to Declare: User Login Management, Create Request, Search Carpooling, Confirm Slot, Show All Cars
// Using struct and vectors as composite datatypes so that we are not limited to the array size
// Making use of File Handling to ensure that the data of the user login is stored

struct CarPooling{
    string name;
    string location;
    int capacity;
    int time;
    string contact;
};
char choice;
vector<CarPooling> PoolingList;

// To store car details
void StoreCarPool(){
    ofstream outFile("carpools.txt");
    for (int i =0; i < PoolingList.size();i++){
        outFile << PoolingList[i].name << "," << PoolingList[i].location << "," << PoolingList[i].capacity << "," << PoolingList[i].time << "," << PoolingList[i].contact << "\n";
    }
    outFile.close();
}

//Function to Create Request
void AddRequest(){
    CarPooling req;
    int timeInt;
    string text;
    int hours;
    int mins;
    // store person name, location, capacity, time

    cout << "Welcome to Add Request Section\n";
    cout << "Enter your name\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, req.name);
    
    cout << "Enter the location you are going to\n";
    getline(cin, text);
    transform(text.begin(), text.end(), text.begin(), ::tolower); // so that all inputs are in lower case and easily validated
    req.location = text;

    cout << "Any message/detail for the user (contact number, pickup location): ";
    getline(cin, req.contact);

    cout << "enter the time of departure (enter in 24 hours in the format 0000)\n";
    do{
    cin >> req.time; // Converting into hours and mins
    hours = req.time / 100;
    mins = req.time % 100;

    if ((hours < 0 || hours > 23) || (mins < 0 || mins > 59)){
        cout << "Invalid Time entered! Please re-enter\n";
    }
    } while (hours < 0 || hours > 23 || mins < 0 || mins > 59);

    do {
    cout << "Please enter the number of available spots in the car(only positive numbers will be accepted)\n";
    if (!(cin >> req.capacity) || req.capacity <= 0) {
        cout << "Invalid input! Must be a positive number.\n";
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // removes the invalid input of user
        req.capacity = 0; // so that the loop can restart
          }
    } while (req.capacity <= 0);
    PoolingList.push_back(req);
    StoreCarPool();

}   

// To Confirm Slot
void Confirmation(int i){
    PoolingList[i].capacity -= 1; // Decrememnt the available Spots in the car

    cout << endl;
    cout << "Your Slot has been booked!" << endl; 
    cout << endl;
    cout << "Host: " << PoolingList[i].name << endl;
    cout << "Contact Details/Message by Host: " << PoolingList[i].contact << endl;
    cout << "Remaining Spots: " << PoolingList[i].capacity<<endl;        
   
    // Removes the car the moment capcacity becomes 0
    if (PoolingList[i].capacity == 0) {
        PoolingList.erase(PoolingList.begin() + i);
        StoreCarPool(); // To reupdate everytime the count decreases and also removes it the moment its erased from the vector
        return; 
    }
    StoreCarPool(); 
}

//Function to Search for CarPool
void SearchCar(){  
    string area;
    string option;
    int prefhours;
    int prefmins;
    int preftime;

    cout << "enter the area you want to search a car for\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clearing stuff from buffer
    getline(cin, area);
    transform(area.begin(), area.end(), area.begin(), ::tolower); // to ensure that both uppercase,lowercase and mix are accomodated

    cout << "enter your preferred time of travel. A car will be looked within 1 hour of the given time (e.g 1800 will mean car will be found between 1700 and 1900)"<< endl;
    do{
        cin >> preftime; // Converting into hours and mins
        prefhours = preftime / 100;
        prefmins = preftime % 100;

        if ((prefhours < 0 || prefhours > 23) || (prefmins < 0 || prefmins > 59)){
            cout << "Invalid Time entered! Please re-enter\n";
        }
    } while (prefhours < 0 || prefhours > 23 || prefmins < 0 || prefmins > 59);
    bool found = false;
    bool confirm = false;

    for (int i=0 ; i < PoolingList.size(); i ++){
        int carHour = PoolingList[i].time /100;
        int carMins = PoolingList[i].time %100;

        if ((PoolingList[i].location == area) && (PoolingList[i].capacity != 0)){
                int carTotal = carHour * 60 + carMins;
                int prefTotal = prefhours * 60 + prefmins;
                int diff = abs(carTotal - prefTotal);

                if (diff <= 60) {
                    found = true;
                    cout << "The following car is available! Do you want to book it (Y for Yes, N for No)" << endl;
                    printf("Time: %04d\n", PoolingList[i].time);
                do {
                    cin >> option;
                }while (option != "Y" && option != "N");
                if (option == "Y"){
                    Confirmation(i);
                    return; 
                }
                }
                }
    }
        if (found == false){
            cout << "No Car Found! Would you like to create your own car request.";
            do{
                cout << "Please enter in the right format (Y for Yes , N for No)\n";
                cin >> option;
            }while((option != "Y") && (option != "N"));
            if (option == "Y"){
                AddRequest();
            } else{
                cout << "Thank you for using our service!";
                return ;
            }
        }
    
}


void ShowAllAvailable(){
        for (int i=0 ; i < PoolingList.size(); i ++){
            cout << "--- ALL AVAILABLE CARPOOLS ---"<< endl;
            cout << "Host Name: " << PoolingList[i].name << endl;
            cout << "Contact Details: " << PoolingList[i].contact << endl;
            cout << "Location: " << PoolingList[i].location << endl;
            printf("Time: %04d\n", PoolingList[i].time); //Made use of this concept so that it always stays in 0000 4 digit pattern
            cout << "Available Capacity: " << PoolingList[i].capacity << endl;
        }
}


void LoadCarPool(){
    ifstream inFile("carpools.txt");
    if (!inFile) return;

    string data;
    while (getline(inFile, data)){
        size_t c1 = data.find(','); //size_t used to ensure its large enough to store any object
        size_t c2 = data.find(',',c1 + 1);
        size_t c3 = data.find(',', c2 + 1);
        size_t c4 = data.find(',', c3 + 1);

        CarPooling car;
        car.name = data.substr(0,c1);
        car.location = data.substr(c1+1, c2-c1-1);
        car.capacity = stoi(data.substr(c2 + 1, c3 - c2 - 1)); // Using STOI because integer values and not string
        car.time = stoi(data.substr(c3 + 1, c4 - c3 - 1));
        car.contact = data.substr(c4 + 1);

        PoolingList.push_back(car);
    }
    inFile.close();
}
// USER LOGIN MANAGEMENT SYSTEM
struct User
{
    string ID;
    string email;
    string password;
};
vector<User> Users;

void SaveUsers(){
    ofstream outFile("users.txt");
    for( int i =0; i < Users.size(); i++){
        outFile << Users[i].ID << "," << Users[i].email << "," << Users[i].password << "\n";
    }
    outFile.close();
}

void registerStudent() {
    User u;
    bool validated = true;
    bool emailexists = false;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    do{
        validated = true;
        cout << "Enter ID: (Format YYYY-MM-AAAA)" << endl;
        getline(cin, u.ID);
        cout << "Enter Email ID: " << endl;
        getline(cin, u.email);
        cout << "Enter Password: " << endl;
        getline(cin, u.password);
        if ((u.ID.length() != 12)){
            cout << "ID must be of 12 characters " << endl;
            validated = false;
        }
        if (u.ID[4] != '-' || u.ID[7] != '-'){
            cout << "Invalid Formatting!" << endl;
            validated = false;
        }
        for (int i = 0; i < u.ID.length(); i++) {
            if (i !=4 && i != 7 && !isdigit(u.ID[i])) {
            cout << "Invalid Format!" << endl;
            validated = false;
            }
        }
        if (u.email.length() != 20) {
            cout << "Email must be 20 characters long" << endl;
            validated = false;
        } else {
            if (u.email[8] != '@') {
                cout << "Invalid Email Format!" << endl;
                validated = false;
            }
            if (u.email.substr(9) != "lums.edu.pk") {
                cout << "Invalid Email Domain!" << endl;
                validated = false;
            }}
    } while (validated == false);
    
    for (int i =0; i < Users.size(); i++){
        if (Users[i].email == u.email){
            emailexists = true;
            cout << "email already exists" << endl;
        } 
    }
    if (validated == true && emailexists == false){
        Users.push_back(u);
        //Add user to file
        SaveUsers();
    }
    
}

bool loginStudent() {
    string email;
    string password;
    bool found = false;
    cout << "Enter your LUMS Email to login: ";
    cin >> email;

    // check if email exists in the system
    for (int i = 0; i < Users.size(); i++) {
        if (Users[i].email == email) {
            do{
                cout << "Please enter your password" << endl;
                cin >> password;
                if (Users[i].password == password){
                    found = true;
                    cout << "Successfully logged in!"<< endl;
                    return true;
                    break;
                } else{
                    cout << "Incorrect password! Please reenter" << endl;
                }
            } while (!(Users[i].password == password));
        }
    }
    if (found == false){
        cout << "email not found" << endl;
    }
    return found;
}

void LoadUsers(){
    ifstream inFile("users.txt");
    if (!inFile){
        return;
    }
    string line;
    while (getline(inFile,line)){
        size_t FirstComma = line.find(',');
        size_t SecondComma = line.rfind(','); //rfind to go from the reverse side
        if (FirstComma != string::npos && SecondComma != string::npos && FirstComma != SecondComma) {
            User u;
            u.ID = line.substr(0, FirstComma); // Everything before first comma is ID
            u.email = line.substr(FirstComma + 1, SecondComma - FirstComma - 1); // Between commas is email
            u.password = line.substr(SecondComma + 1); // After last comma is password
            Users.push_back(u); // Add the user to the vector
        }
    }
    inFile.close();

}
// main menu
int main(){
    LoadCarPool();
    LoadUsers();
    bool found = false;
    do{
        cout << "WELCOME TO OUR CARPOOLING SERVICE" <<endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: " << endl;
        cin >> choice;
        switch (choice) {
            case '1': 
            registerStudent();
            break;

            case '2':
            found = loginStudent();
            break;

            case '3': 
            cout << "Exiting program..." << endl;
            return 0;

            default: 
            cout << "Invalid choice. Plese try again." << endl;
        }
    } while ((choice != '3')&& (found == false));

    if (found == true){
        do{
            cout << " " << endl;
            cout << "Welcome to Menu"<< endl;
            cout <<"Select an option:"<<endl;
            cout <<" 1: Search for Carpool"<<endl;    
            cout <<" 2: Add a new Carpool Request"<<endl;
            cout << " 3: Display All Available Carpools"<< endl;
            cout <<" 4: Exit the App"<<endl;
            cin >> choice;
            switch (choice)
            {
            case '1':
                SearchCar();
                break;
            case '2': 
                AddRequest();
                break;
            case '3':
                ShowAllAvailable();
                break;
            case '4':
                cout << "Thank you for using our service";
                return 0;
            default: 
                cout << "Invalid choice. Plese try again." << endl;
            }
        } while (choice != '4');
    }
}