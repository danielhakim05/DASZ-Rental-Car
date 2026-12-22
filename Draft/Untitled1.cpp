#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <cmath>
#include <ctime>

using namespace std;

struct Car {
	int id;
	string name;
	string category;
	string transmission;
	int passenger;
	int luggage;
	string fuel;
	double dailyRate;
	double hourlyRate;
	string status;
};

// Vehicle information
struct Vehicle {
	int id;
	int carId;
	string plateNumber;
	string status;
};

// Promotion information
struct Promotion {
	int id;
	string code;
	string description;
	int discountRate;
	double minSpending;
	int minRentalDays;
	int maxDiscount;
	string status;
};

#define HATCHBACK "Hatchback"
#define SEDAN "Sedan"
#define SUV "SUV"
#define MPV "MPV"
#define PREMIUM_MPV "Premium MPV"
#define PICKUP "Pickup / 4WD"
#define VAN "Van"

#define RESET "\e[0m"

// Color code
#define RED "\e[0;31m"
#define BLUE "\e[0;34m"

// Format code
#define BOLD "\e[1m"
#define UNDERLINE "\e[4m"

// Create an array of structure for cars
Car cars[35] = {
	{1, "Perodua Axia", HATCHBACK, "Automatic", 5, 2, "Petrol", 130.00, 16.25, "Available"},
	{2, "Perodua Bezza", SEDAN, "Automatic", 5, 3, "Petrol", 160.00, 20.00, "Available"},
	{3, "Proton Saga", SEDAN, "Automatic", 5, 3, "Petrol", 160.00, 20.00, "Available"},
	{4, "Proton Saga 1.3 Standard MT", SEDAN, "Manual", 5, 4, "Petrol", 150.00, 18.75, "Available"},
	{5, "Perodua Myvi", HATCHBACK, "Automatic", 5, 2, "Petrol", 180.00, 22.50, "Available"},
	{6, "Proton Persona", SEDAN, "Automatic", 5, 3, "Petrol", 180.00, 22.50, "Available"},
	{7, "Proton Iriz", HATCHBACK, "Automatic", 5, 2, "Petrol", 90.00, 11.25, "Available"},
	{8, "Toyota Vios", SEDAN, "Automatic", 5, 3, "Petrol", 350.00, 43.75, "Available"},
	{9, "Honda City", SEDAN, "Automatic", 5, 3, "Petrol", 350.00, 43.75, "Available"},
	{10, "Honda Civic", SEDAN, "Automatic", 5, 3, "Petrol", 450.00, 56.25, "Available"},
	{11, "Proton S70", SEDAN, "Automatic", 5, 4, "Petrol", 450.00, 56.25, "Available"},
	{12, "Toyota Camry", SEDAN, "Automatic", 5, 3, "Petrol", 600.00, 75.00, "Available"},
	{13, "Nissan Almera", SEDAN, "Automatic", 5, 3, "Petrol", 200.00, 25.00, "Available"},
	{14, "Honda Accord", SEDAN, "Automatic", 5, 4, "Petrol", 400.00, 50.00, "Available"},
	{15, "Mercedes-Benz E-Class", "Luxury Sedan", "Automatic", 5, 4, "Petrol", 950.00, 118.75, "Available"},
	{16, "Perodua Ativa", SUV, "Automatic", 5, 2, "Petrol", 350.00, 43.75, "Available"},
	{17, "Perodua Aruz", SUV, "Automatic", 7, 2, "Petrol", 350.00, 43.75, "Available"},
	{18, "Proton X50", SUV, "Automatic", 5, 3, "Petrol", 450.00, 56.25, "Available"},
	{19, "Proton X70", SUV, "Automatic", 5, 4, "Petrol", 500.00, 62.50, "Available"},
	{20, "Proton X90", SUV, "Automatic", 7, 2, "Petrol", 600.00, 75.00, "Available"},
	{21, "Honda CR-V", SUV, "Automatic", 5, 4, "Petrol", 600.00, 75.00, "Available"},
	{22, "Honda HR-V", SUV, "Automatic", 5, 3, "Petrol", 450.00, 56.25, "Available"},
	{23, "Toyota Corolla Cross", SUV, "Automatic", 5, 3, "Petrol", 300.00, 37.50, "Available"},
	{24, "Toyota Fortuner", SUV, "Automatic", 7, 3, "Petrol", 700.00, 87.50, "Available"},
	{25, "Toyota Hilux", PICKUP, "Automatic", 5, 5, "Diesel", 480.00, 60.00, "Available"},
	{26, "Toyota Hilux", PICKUP, "Manual", 5, 5, "Diesel", 450.00, 56.25, "Available"},
	{27, "Perodua Alza", MPV, "Automatic", 7, 1, "Petrol", 220.00, 27.50, "Available"},
	{28, "Toyota Innova", MPV, "Automatic", 7, 2, "Petrol", 500.00, 62.50, "Available"},
	{29, "Hyundai Starex", MPV, "Automatic", 10, 5, "Diesel", 600.00, 75.00, "Available"},
	{30, "Hyundai Staria", MPV, "Automatic", 10, 5, "Diesel", 800.00, 100.00, "Available"},
	{31, "Toyota Alphard", PREMIUM_MPV, "Automatic", 7, 4, "Petrol", 1000.00, 125.00, "Available"},
	{32, "Toyota Vellfire", PREMIUM_MPV, "Automatic", 7, 4, "Petrol", 1000.00, 125.00, "Available"},
	{33, "Kia Pregio", VAN, "Manual", 12, 2, "Diesel", 250.00, 31.25, "Available"},
	{34, "Toyota Hiace", VAN, "Manual", 10, 3, "Diesel", 450.00, 56.25, "Available"},
	{35, "Nissan Urvan", VAN, "Manual", 14, 2, "Diesel", 550.00, 68.75, "Available"}
};

// Create an array of structure for vehicles
Vehicle vehicles[100] = {
	// Perodua Axia (carID: 0)
    {1, 0, "BNA 1023", "Available"},
    {2, 0, "VCA 2145", "Available"},
    {3, 0, "BNB 3261", "Available"},
    {4, 0, "AQA 4389", "Available"},
    {5, 0, "BNC 5497", "Available"},
    
    // Perodua Bezza (carID: 1)
    {6, 1, "VCB 1826", "Available"},
    {7, 1, "BND 2941", "Available"},
    {8, 1, "JQA 3759", "Available"},
    {9, 1, "BNE 4862", "Available"},
    
    // Proton Saga (carID: 2)
    {10, 2, "BNF 1572", "Available"},
    {11, 2, "VCC 2638", "Available"},
    {12, 2, "BNG 3741", "Available"},
    {13, 2, "ARA 4856", "Available"},
    {14, 2, "BNH 5963", "Available"},

    // Proton Saga 1.3 Standard MT (carID: 3)
    {15, 3, "BNA 6172", "Available"},
    {16, 3, "VCD 7284", "Available"},
    {17, 3, "BNB 8391", "Available"},

    // Perodua Myvi (carID: 4)
    {18, 4, "BNC 1428", "Available"},
    {19, 4, "VCE 2539", "Available"},
    {20, 4, "BND 3641", "Available"},
    {21, 4, "ARA 4752", "Available"},
    {22, 4, "BNE 5863", "Available"},
    {23, 4, "JQB 6974", "Available"},
    {24, 4, "BNF 8195", "Available"},

    // Proton Persona (carID: 5)
    {25, 5, "BNG 9216", "Available"},
    {26, 5, "VCF 1375", "Available"},
    {27, 5, "BNH 2486", "Available"},
    {28, 5, "ARA 3597", "Available"},

    // Proton Iriz (carID: 6)
    {29, 6, "BNA 4618", "Available"},
    {30, 6, "VCG 5729", "Available"},
    {31, 6, "BNB 6831", "Available"},

    // Toyota Vios (carID: 7)
    {32, 7, "BNC 7142", "Available"},
    {33, 7, "VCH 8253", "Available"},
    {34, 7, "BND 9364", "Available"},
    {35, 7, "JQC 1476", "Available"},

    // Honda City (carID: 8)
    {36, 8, "BNE 2581", "Available"},
    {37, 8, "VCI 3692", "Available"},
    {38, 8, "BNF 4713", "Available"},
    {39, 8, "ARA 5824", "Available"},
    
    // Honda Civic (carID: 9)
    {40, 9, "BNG 1234", "Available"},
    {41, 9, "VCK 2345", "Available"},
    {42, 9, "JQD 3456", "Available"},
    
    // Proton S70 (carID: 10)
    {43, 10, "BNH 4682", "Available"},
	{44, 10, "VCL 5793", "Available"},
	{45, 10, "JQE 6814", "Available"},
	
	// Toyota Camry (carID: 11)
	{46, 11, "BNI 7258", "Available"},
	
	// Nissan Almera (carID: 12)
	{47, 12, "BNO 8361", "Available"},
	{48, 12, "VCM 9472", "Available"},
	{49, 12, "JQF 1583", "Available"},
	
	// Honda Accord (carID: 13)
	{50, 13, "BNP 2694", "Available"},
	
	// Mercedes-Benz E-Class (carID: 14)
	{51, 14, "BNQ 3715", "Available"},
	
	// Perodua Ativa (carID: 15)
	{52, 15, "BNR 4826", "Available"},
	{53, 15, "VCN 5937", "Available"},
	{54, 15, "AQA 6148", "Available"},
	{55, 15, "JQG 7259", "Available"},
	
	// Perodua Aruz (carID: 16)
	{56, 16, "BNS 8371", "Available"},
	{57, 16, "VCP 9482", "Available"},
	{58, 16, "JQH 1593", "Available"},
	
	// Proton X50 (carID: 17)
	{59, 17, "BNT 2614", "Available"},
	{60, 17, "VCQ 3725", "Available"},
	{61, 17, "ARA 4836", "Available"},
	{62, 17, "JQI 5947", "Available"},
	
	// Proton X70 (carID: 18)
	{63, 18, "BNU 6158", "Available"},
	{64, 18, "VCR 7269", "Available"},
	{65, 18, "JQJ 8371", "Available"},
	
	// Proton X90 (carID: 19)
	{66, 19, "BNV 9482", "Available"},
	
	// Honda CR-V (carID: 20)
	{67, 20, "BNW 1594", "Available"},
	{68, 20, "VCS 2615", "Available"},
	{69, 20, "JQK 3726", "Available"},
	
	// Honda HR-V (carID: 21)
	{70, 21, "BNX 4837", "Available"},
	{71, 21, "VCT 5948", "Available"},
	{72, 21, "JQL 6159", "Available"},
	
	// Toyota Corolla Cross (carID: 22)
	{73, 22, "BNY 7261", "Available"},
	{74, 22, "VCU 8372", "Available"},
	{75, 22, "JQM 9483", "Available"},
	
	// Toyota Fortuner (carID: 23)
	{76, 23, "BNZ 1596", "Available"},
	
	// Toyota Hilux Automatic (carID: 24)
	{77, 24, "BOA 2617", "Available"},
	{78, 24, "VCV 3728", "Available"},
	{79, 24, "JQN 4839", "Available"},
	
	// Toyota Hilux Manual (carID: 25)
	{80, 25, "BOB 5941", "Available"},
	{81, 25, "VCW 6152", "Available"},
	
	// Perodua Alza (carID: 26)
	{82, 26, "BOC 7263", "Available"},
	{83, 26, "VCX 8374", "Available"},
	{84, 26, "AQA 9485", "Available"},
	{85, 26, "JQO 1596", "Available"},
	
	// Toyota Innova (carID: 27)
	{86, 27, "BOD 2618", "Available"},
	{87, 27, "VCY 3729", "Available"},
	{88, 27, "JQP 4831", "Available"},
	
	// Hyundai Starex (carID: 28)
	{89, 28, "BOE 5942", "Available"},
	{90, 28, "VCZ 6153", "Available"},
	
	// Hyundai Staria (carID: 29)
	{91, 29, "BOF 7264", "Available"},
	{92, 29, "VDA 8375", "Available"},
	
	// Toyota Alphard (carID: 30)
	{93, 30, "BOH 9486", "Available"},
	
	// Toyota Vellfire (carID: 31)
	{94, 31, "BOI 1597", "Available"},
	
	// Kia Pregio (carID: 32)
	{95, 32, "BOJ 2619", "Available"},
	
	// Toyota Hiace (carID: 33)
	{96, 33, "BOK 3721", "Available"},
	{97, 33, "VDB 4832", "Available"},
	{98, 33, "JQR 5943", "Available"},
	
	// Nissan Urvan (carID: 34)
	{99, 34, "BOL 6154", "Available"},
	{100, 34, "VDC 7265", "Available"}
};

Promotion promotions[] = {
	{1, "DASZWELCOME", "Welcome Discount", 10, 100, 0, 0, "Available"},
	{2, "DAZSLONG", "Long-Term Rental Discount", 15, 0, 7, 0, "Available"},
	{3, "DASZ20", "Special Rental Discount", 20, 300, 3, 0, "Available"},
	{4, "DASZSTUDENT", "Student Discount", 5, 50, 0, 0, "Available"}
};

// Function to convert a string into an integer value
int stringToInt (string input) {
	
	// Get the total number of characters in the input string
	int length = input.length();
	
	// Initialise the variable to store the converted integer value
	int result = 0;
	
	// Convert each character into its corresponding integer value
	for (int i = 0; i < length; i++) {
		
		// Convert the digit character into an integer and multiply it by its positional value
		result += (input[i] - 48) * (pow(10, length - i - 1));
	}
	
	// Return the converted integer value
	return result;
}

// Function to convert a string into a double value
double stringToDouble (string input) {
	
	// Get the total number of characters in the input string
	int length = input.length();
	
	// Initialise the variable to store the converted double value
	double result = 0;
	
	// Declare a variable to store the position of the decimal point
	int pointId;
	
	// Initialise the decimal position counter
	int count = 1;
	
	// Initialise the flag to indicate whether a decimal point is found
	bool found = false;
	
	// Search for the decimal point in the input string
	for (int i = 0; i < length; i++) {
		if (input[i] == '.') {
			
			// Store the position of the decimal point
			pointId = i;
			
			// Set the flag to indicate that the decimal point is found
			found = true;
			break;
		}
	}
	
	// If no decimal point is found, treat the entire string as an integer
	if (!found) {
		pointId = length;
	}
	
	// Convert the integer part of the string into a numerical value
	for (int i = 0; i < pointId; i++) {
		
		// Convert each digit and multiply it by its positional value
		result += (input[i] - 48) * (pow(10, pointId - i - 1));
	}
	
	// Convert the decimal part of the string into a numerical value
	for (int i = pointId + 1; i < length; i++) {
		
		// Convert each digit and multiply it by its corresponding decimal place value
		result += (input[i] - 48) * (1/(pow(10, count)));
		
		// Move to the next decimal place
		count++;
	}
	
	// Return the converted double value
	return result;
}

// Function to save all car information from the cars array into the cars.txt file
void saveCars() {
	ofstream file("cars.txt");
	
	// Check whether the file can be opened for writing
	if (!file.is_open()) {
		cout << "Unable to save cars information";
		return;
	}
	
	// Set rental rates to display two decimal places
	file << fixed << setprecision(2);
	
	// Write all 35 car records into the file
	for (int i = 0; i < 35; i++) {
		
		// Save each car's information using the '|' delimiter
		file << cars[i].id << "|"
			 << cars[i].name << "|"
			 << cars[i].category << "|"
			 << cars[i].transmission << "|"
			 << cars[i].passenger << "|"
			 << cars[i].luggage << "|"
			 << cars[i].fuel << "|"
			 << cars[i].dailyRate << "|"
			 << cars[i].hourlyRate << "|"
			 << cars[i].status << endl;
	}
	
	// Close the file after saving all car records
	file.close();
}

// Function to load car information from the cars.txt file into the cars array
void loadCars() {
	ifstream file ("cars.txt");
	
	// Check whether the file exists and can be opened
	if (!file.is_open()) {
		saveCars();
		return;
	}
	
	string line;
	int i = 0;
	
	// Read the file line by line until all 35 car records have been loaded
	while(getline(file, line) && i < 35) {
		
		// Create a stringstream to separate the car information
		stringstream ss(line);
		
		// Declare temporary strings to store the car information
		string id;
		string name;
		string category;
		string transmission;
		string passanger;
		string luggage;
		string fuel;
		string dailyRate;
		string hourlyRate;
		string status;
		
		// Extract each field from the line using the '|' delimiter
		if (getline(ss, id, '|') &&
			getline(ss, name, '|') &&
			getline(ss, category, '|') &&
			getline(ss, transmission, '|') &&
			getline(ss, passanger, '|') &&
			getline(ss, luggage, '|') &&
			getline(ss, fuel, '|') &&
			getline(ss, dailyRate, '|') &&
			getline(ss, hourlyRate, '|') &&
			getline(ss, status, '|')) {
				
				// Convert and assign the extracted information to the car array
				cars[i].id = stringToInt(id);
				cars[i].name = name;
				cars[i].category = category;
				cars[i].transmission = transmission;
				cars[i].passenger = stringToInt(passanger);
				cars[i].luggage = stringToInt(luggage);
				cars[i].fuel = fuel;
				cars[i].dailyRate = stringToDouble(dailyRate);
				cars[i].hourlyRate = stringToDouble(hourlyRate);
				cars[i].status = status;
				
				// Move to the next car record
				i++;
			}
	}
	
	// Close the car information file after loading is completed
	file.close();
}

// Function to save all vehicle inventory records from
// the vehicles array into the vehicles.txt file
void saveVehicles() {
	ofstream file("vehicles.txt");
	
	// Check whether the file can be opened for writing
	if (!file.is_open()) {
		cout << "Unable to save vehicles information";
		return;
	}
	
	// Write all 100 vehicle records into the file
	for (int i = 0; i < 100; i++) {
		
		// Save each vehicle's information using the '|' delimiter
		file << vehicles[i].id << "|"
			 << vehicles[i].carId << "|"
			 << vehicles[i].plateNumber << "|"
			 << vehicles[i].status << endl;
	}
	
	// Close the file after saving all vehicle records
	file.close();
}

// Function to load vehicles information from
// the vehicles.txt file into the vehicles array
void loadVehicles() {
	ifstream file ("vehicles.txt");
	
	// Check whether the file exists and can be opened
	if (!file.is_open()) {
		saveCars();
		return;
	}
	
	string line;
	int i = 0;
	
	// Read the file line by line until all 100 car records have been loaded
	while(getline(file, line) && i < 100) {
		
		// Create a stringstream to separate the vehicles information
		stringstream ss(line);
		
		// Declare temporary strings to store the vehicle information
		string id;
		string carId;
		string plateNumber;
		string status;
		
		// Extract each field from the line using the '|' delimiter
		if (getline(ss, id, '|') &&
			getline(ss, carId, '|') &&
			getline(ss, plateNumber, '|') &&
			getline(ss, status, '|')) {
				
				// Convert and assign the extracted information to the vehicle array
				vehicles[i].id = stringToInt(id);
				vehicles[i].carId = stringToInt(carId);
				vehicles[i].plateNumber = plateNumber;
				vehicles[i].status = status;
				
				// Move to the next vehicle record
				i++;
			}
	}
	
	// Close the vehicle information file after loading is completed
	file.close();
}

// Function to retrieve the current system date in DD Month YYYY format
string getDate() {
	// Get the current system time
	time_t now = time(0);
	
	// Convert the system time into local date and time
	tm *localTime = localtime(&now);
	
	// Declare a character array to store the full month name
	char month[20];
	
	// Convert the numerical month into its full name (e.g. January, February)
	strftime(month, sizeof(month), "%B", localTime);
	
	// Create a stringstream to format the date
	stringstream date;
	
	// Combine the day, month name and full year into the desired date format
	date << localTime->tm_mday << " "
		 << month << " "
		 << localTime->tm_year + 1900;
	
	// Return the formatted date as a string
	return date.str();
}

// Function to display title
void displayMainTitle () {
	cout << "\t\t==============================================================================" << endl;
	cout << "\t\t _____           _____ ______   _____             _____            _        _ " << endl;
	cout << "\t\t|  __ \\   /\\    / ____|___  /  / ____|           |  __ \\          | |      | |" << endl;
	cout << "\t\t| |  | | /  \\  | (___    / /  | |     __ _ _ __  | |__) |___ _ __ | |_ __ _| |" << endl;
	cout << "\t\t| |  | |/ /\\ \\  \\___ \\  / /   | |    / _` | '__| |  _  // _ \\ '_ \\| __/ _` | |" << endl;
	cout << "\t\t| |__| / ____ \\ ____) |/ /__  | |___| (_| | |    | | \\ \\  __/ | | | || (_| | |" << endl;
	cout << "\t\t|_____/_/    \\_\\_____//_____|  \\_____\\__,_|_|    |_|  \\_\\___|_| |_|\\__\\__,_|_|" << endl;
	cout << "\n\t\t==============================================================================" << endl;
}

int main () {
	displayMainTitle();
	cout << "\t\t                                RENTAL INVOICE\n";
	cout << "\t\t==============================================================================\n\n";
	
	cout << "\t\t  Invoice Date  : " << getDate() << endl << endl;
	
	cout << "\t\t  CUSTOMER INFORMATION\n";
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  Customer Name : " << endl;
	cout << "\t\t  IC Number     : " << endl;
	cout << "\t\t  Phone Number  : " << endl << endl;
	
	cout << "\t\t  VEHICLE INFORMATION\n";
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  Vehicle       : " << endl;
	cout << "\t\t  Plate Number  : " << endl;
	cout << "\t\t  Category      : " << endl;
	cout << "\t\t  Transmission  : " << endl << endl;
	
	cout << "\t\t  RENTAL INFORMATION\n";
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  Rental Type   : " << endl;
	cout << "\t\t  Duration      : " << endl;
	cout << "\t\t  Daily Rate    : " << endl << endl;
	
	cout << "\t\t  PRICE BREAKDOWN\n";
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  Rental Charges                                                 RM 30000.00" << endl;
	cout << "\t\t  Promotion (DASZLONG - 15%)                                    -RM   189.00" << endl;
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  TOTAL AMOUNT DUE                                               RM   189.00" << endl << endl;
	
	cout << "\t\t==============================================================================\n";
	cout << "\t\t                           STATUS: PENDING PAYMENT\n";
	cout << "\t\t==============================================================================\n\n";
	
	cout << "\t\t                   Thank you foe choosing DASZ Rental Car!\n";
	cout << "\t\t==============================================================================\n";
	
	
	/*
	saveCars();
	
	loadCars();
	cout << cars[21].dailyRate << endl;
	cars[21].dailyRate = 451.00;
	cars[21].status = "Not Available";
	saveCars();
	*/
	return 0;
}
