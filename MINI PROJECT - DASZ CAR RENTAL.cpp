/*
=====================================================================================
    _____           _____ ______   _____             _____            _        _ 
   |  __ \   /\    / ____|___  /  / ____|           |  __ \          | |      | |
   | |  | | /  \  | (___    / /  | |     __ _ _ __  | |__) |___ _ __ | |_ __ _| |
   | |  | |/ /\ \  \___ \  / /   | |    / _` | '__| |  _  // _ \ '_ \| __/ _` | |
   | |__| / ____ \ ____) |/ /__  | |___| (_| | |    | | \ \  __/ | | | || (_| | |
   |_____/_/    \_\_____//_____|  \_____\__,_|_|    |_|  \_\___|_| |_|\__\__,_|_|
                                                                                   
=====================================================================================

PROJECT INFORMATION

Project Name	: DASZ Car Rental
Course Code		: CSC425
Course Name		: INTRODUCTION TO COMPUTER PROGRAMMING
Lecturer		: DATUK DR MOHD NOR HAJAR HASROL BIN JONO

=====================================================================================

Group Member:
1. AHMAD SYIRAAZI BIN MOHD BASRI		(2026134901)
2. AMEER FIKRI BIN ZAINAL A'SRI			(2026102031)
3. MUHAMAD ADAM HARRIS BIN MHD PIZOR	(2026136295)
4. MUHAMMAD DANIEL HAKIM BIN ZULMAIZAN	(2026136593)
5. WAN ZAWIR HARISH BIN WAN HILMI		(2026135261)

====================================================================================

Important Component
â€¢ Appropriate comments (each statement that needs explanations)  /
â€¢ Appropriate indentations /
â€¢ Appropriate Variables declarations  /
â€¢ Input/Output (cin, cout) /
â€¢ Calculation /
â€¢ I/O Manipulators (setw() or setfill() or setprecision() or etc) /
â€¢ Built-in functions (e.g. pow(x,y), sqrt(x))  /
â€¢ User-defined Functions (call by value and call by reference)  /
â€¢ Control Structure (If-else)  /
â€¢ Loops (e.g. for /while/do..while loop)  /
â€¢ Array /

*/

#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <sstream>

#ifdef _WIN32
	#include <direct.h>
#else
	#include <sys/stat.h>
	#include <sys/types.h>
#endif

using namespace std;

// ============================================================
//                    TERMINAL FORMATTING
// ============================================================

#define RESET "\e[0m"

// Color code
#define RED "\e[0;31m"
#define BLUE "\e[0;34m"

// Format code
#define BOLD "\e[1m"
#define UNDERLINE "\e[4m"

// ============================================================
//                        CARS CATEGORY
// ============================================================

#define HATCHBACK "Hatchback"
#define SEDAN "Sedan"
#define SUV "SUV"
#define MPV "MPV"
#define PREMIUM_MPV "Premium MPV"
#define PICKUP "Pickup / 4WD"
#define VAN "Van"

// ============================================================
//                    STRUCTURE DECLARATION
// ============================================================

// Car information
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

// IC Number information
struct IC {
	string icNumber;
	int year;
	int month;
	int day;
	string birthState;
	bool isMalaysian;
	string gender;
	bool valid;
};

// User information
struct User {
	string fullName;
	string phoneNumber;
	IC ic;
	string licenseClass;
	string rentalType;
	int carID;
	int vehicleID;
	int promotionID;
	int hourDuration;
	int dayDuration;
	double subtotal;
	double totalDiscount;
	double totalPrice;
};

// State code information (Used in extractICNumber() function)
struct stateCode {
	string state;
	string code[5];
};

// Structure to temporarily store user inputs in different data types
struct TEMP {
	string strInput;
	int intInput;
	double doubleInput;
};

// ============================================================
//                     FUNCTION PROTOTYPES
// ============================================================

void displayMainTitle ();				// Display the main program title
void displayRule();						// Display a horizontal divider or rule
void displayVehicleCategory ();			// Display available vehicle categories

void clear ();							// Clear the console screen
void pause ();							// Pause program execution
void clearPreviousLine(int loop = 1);	// Clear previous console line(s)

string toLowercase (string text);		// Convert string to lowercase
string toUppercase (string text);		// Convert string to uppercase

bool isInt (string input);					// Check whether input is a valid integer
bool isDouble (string input);				// Check whether input is a valid double
bool isName(string name);					// Validate a person's name
bool isPhoneNumber (string phoneNumber);	// Validate a phone number
bool isLeapYear (int year);					// Check whether a year is a leap year

IC extractICNumber (string ic);				// Extract information from an IC number

bool isConfirmed (string confirmation, bool wantAnswer = false); // Validate confirmation input
bool confirmation(string category, string input); // Confirm a selected category or input
string vehiclePick ();						// Display vehicle categories, validate selection, and return the selected category

int stringToInt (string input);				// Convert string to integer
double stringToDouble (string input);		// Convert string to double

void findMinMax (string category, string licenseClass, string &status,
				 int &minSeat, int &maxSeat,
				 double &minHourlyRate, double &maxHourlyRate,
				 double &minDailyRate, double &maxDailyRate); // Find minimum and maximum vehicle specifications and rental rates

void resetTemp (TEMP &temp);				// Reset all members of the TEMP structure
string getDate();							// Function to retrieve the current system date in DD Month YYYY format
void sort (int (&filterId)[35], bool ascending, int rentalType); // Sort filtered vehicle IDs by hourly or daily rental rate in
																 // ascending or descending order

int selectVehicle(int rentalType, string licenseClass, string category,
					int minSeat, int maxSeat,
					double minBudget, double maxBudget); // Function prototypes for vehicle selection and file management

// Function prototypes for saving and loading car model information
void saveCars();
void loadCars();

// Function prototypes for saving and loading vehicle inventory information
void saveVehicles();
void loadVehicles();

// Function prototypes for saving and loading promotions information
void savePromotions();
void loadPromotions();

// ============================================================
//               ARRAY OF STRUCTURE DECLARATION
// ============================================================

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
	// Perodua Axia (carID: 1)
    {1, 1, "BNA 1023", "Available"},
    {2, 1, "VCA 2145", "Available"},
    {3, 1, "BNB 3261", "Available"},
    {4, 1, "AQA 4389", "Available"},
    {5, 1, "BNC 5497", "Available"},
    
    // Perodua Bezza (carID: 2)
    {6, 2, "VCB 1826", "Available"},
    {7, 2, "BND 2941", "Available"},
    {8, 2, "JQA 3759", "Available"},
    {9, 2, "BNE 4862", "Available"},
    
    // Proton Saga (carID: 3)
    {10, 3, "BNF 1572", "Available"},
    {11, 3, "VCC 2638", "Available"},
    {12, 3, "BNG 3741", "Available"},
    {13, 3, "ARA 4856", "Available"},
    {14, 3, "BNH 5963", "Available"},

    // Proton Saga 1.3 Standard MT (carID: 4)
    {15, 4, "BNA 6172", "Available"},
    {16, 4, "VCD 7284", "Available"},
    {17, 4, "BNB 8391", "Available"},

    // Perodua Myvi (carID: 5)
    {18, 5, "BNC 1428", "Available"},
    {19, 5, "VCE 2539", "Available"},
    {20, 5, "BND 3641", "Available"},
    {21, 5, "ARA 4752", "Available"},
    {22, 5, "BNE 5863", "Available"},
    {23, 5, "JQB 6974", "Available"},
    {24, 5, "BNF 8195", "Available"},

    // Proton Persona (carID: 6)
    {25, 6, "BNG 9216", "Available"},
    {26, 6, "VCF 1375", "Available"},
    {27, 6, "BNH 2486", "Available"},
    {28, 6, "ARA 3597", "Available"},

    // Proton Iriz (carID: 7)
    {29, 7, "BNA 4618", "Available"},
    {30, 7, "VCG 5729", "Available"},
    {31, 7, "BNB 6831", "Available"},

    // Toyota Vios (carID: 8)
    {32, 8, "BNC 7142", "Available"},
    {33, 8, "VCH 8253", "Available"},
    {34, 8, "BND 9364", "Available"},
    {35, 8, "JQC 1476", "Available"},

    // Honda City (carID: 9)
    {36, 9, "BNE 2581", "Available"},
    {37, 9, "VCI 3692", "Available"},
    {38, 9, "BNF 4713", "Available"},
    {39, 9, "ARA 5824", "Available"},
    
    // Honda Civic (carID: 10)
    {40, 10, "BNG 1234", "Available"},
    {41, 10, "VCK 2345", "Available"},
    {42, 10, "JQD 3456", "Available"},
    
    // Proton S70 (carID: 11)
    {43, 11, "BNH 4682", "Available"},
	{44, 11, "VCL 5793", "Available"},
	{45, 11, "JQE 6814", "Available"},
	
	// Toyota Camry (carID: 12)
	{46, 12, "BNI 7258", "Available"},
	
	// Nissan Almera (carID: 13)
	{47, 13, "BNO 8361", "Available"},
	{48, 13, "VCM 9472", "Available"},
	{49, 13, "JQF 1583", "Available"},
	
	// Honda Accord (carID: 14)
	{50, 14, "BNP 2694", "Available"},
	
	// Mercedes-Benz E-Class (carID: 15)
	{51, 15, "BNQ 3715", "Available"},
	
	// Perodua Ativa (carID: 16)
	{52, 16, "BNR 4826", "Available"},
	{53, 16, "VCN 5937", "Available"},
	{54, 16, "AQA 6148", "Available"},
	{55, 16, "JQG 7259", "Available"},
	
	// Perodua Aruz (carID: 7)
	{56, 17, "BNS 8371", "Available"},
	{57, 17, "VCP 9482", "Available"},
	{58, 17, "JQH 1593", "Available"},
	
	// Proton X50 (carID: 18)
	{59, 18, "BNT 2614", "Available"},
	{60, 18, "VCQ 3725", "Available"},
	{61, 18, "ARA 4836", "Available"},
	{62, 18, "JQI 5947", "Available"},
	
	// Proton X70 (carID: 19)
	{63, 19, "BNU 6158", "Available"},
	{64, 19, "VCR 7269", "Available"},
	{65, 19, "JQJ 8371", "Available"},
	
	// Proton X90 (carID: 20)
	{66, 20, "BNV 9482", "Available"},
	
	// Honda CR-V (carID: 21)
	{67, 21, "BNW 1594", "Available"},
	{68, 21, "VCS 2615", "Available"},
	{69, 21, "JQK 3726", "Available"},
	
	// Honda HR-V (carID: 22)
	{70, 22, "BNX 4837", "Available"},
	{71, 22, "VCT 5948", "Available"},
	{72, 22, "JQL 6159", "Available"},
	
	// Toyota Corolla Cross (carID: 23)
	{73, 23, "BNY 7261", "Available"},
	{74, 23, "VCU 8372", "Available"},
	{75, 23, "JQM 9483", "Available"},
	
	// Toyota Fortuner (carID: 24)
	{76, 24, "BNZ 1596", "Available"},
	
	// Toyota Hilux Automatic (carID: 25)
	{77, 25, "BOA 2617", "Available"},
	{78, 25, "VCV 3728", "Available"},
	{79, 25, "JQN 4839", "Available"},
	
	// Toyota Hilux Manual (carID: 26)
	{80, 26, "BOB 5941", "Available"},
	{81, 26, "VCW 6152", "Available"},
	
	// Perodua Alza (carID: 27)
	{82, 27, "BOC 7263", "Available"},
	{83, 27, "VCX 8374", "Available"},
	{84, 27, "AQA 9485", "Available"},
	{85, 27, "JQO 1596", "Available"},
	
	// Toyota Innova (carID: 28)
	{86, 28, "BOD 2618", "Available"},
	{87, 28, "VCY 3729", "Available"},
	{88, 28, "JQP 4831", "Available"},
	
	// Hyundai Starex (carID: 29)
	{89, 29, "BOE 5942", "Available"},
	{90, 29, "VCZ 6153", "Available"},
	
	// Hyundai Staria (carID: 30)
	{91, 30, "BOF 7264", "Available"},
	{92, 30, "VDA 8375", "Available"},
	
	// Toyota Alphard (carID: 31)
	{93, 31, "BOH 9486", "Available"},
	
	// Toyota Vellfire (carID: 32)
	{94, 32, "BOI 1597", "Available"},
	
	// Kia Pregio (carID: 33)
	{95, 33, "BOJ 2619", "Available"},
	
	// Toyota Hiace (carID: 34)
	{96, 34, "BOK 3721", "Available"},
	{97, 34, "VDB 4832", "Available"},
	{98, 34, "JQR 5943", "Available"},
	
	// Nissan Urvan (carID: 35)
	{99, 35, "BOL 6154", "Available"},
	{100, 35, "VDC 7265", "Available"}
};

Promotion promotions[] = {
	{1, "DASZWELCOME", "Welcome Discount", 10, 100, 0, 0, "Available"},
	{2, "DAZSLONG", "Long-Term Rental Discount", 15, 0, 7, 0, "Available"},
	{3, "DASZ20", "Special Rental Discount", 20, 300, 3, 0, "Available"},
	{4, "DASZSTUDENT", "Student Discount", 5, 50, 0, 0, "Available"}
};

// ============================================================
//                         MAIN FUNCTION
// ============================================================

int main () {
	
	// Create the data folder if it does not already exist
	#ifdef _WIN32
	
		// Create the data folder on Windows
		_mkdir("data");
	
	#else
		
		// Create the data folder on macOS and Linux with appropriate permissions
		mkdir("data", 0755);
	#endif
	
	loadCars();
	loadVehicles();
	loadPromotions();
	
	// Clear the terminal screen before proceeding
	clear();
	
	// Declare and initialise variables used for user input and validation
	string hasLicense = " ";
	string question;
	bool confirm;
	int count = 0;
	bool invalidInput = false;
	int rentalType;
	string option;
	string input;
	string category;
	TEMP temp;
	
	int minSeat = 0, maxSeat = 0;
	double minHourlyRate = 0, maxHourlyRate = 0,
		   minDailyRate = 0, maxDailyRate = 0;
		   
	int filterMinSeat = 0, filterMaxSeat = 0;
	double filterMinHourlyRate = 0, filterMaxHourlyRate = 0,
		   filterMinDailyRate = 0, filterMaxDailyRate = 0;
	
	// Declare a User structure variable to store user information
	User user;
	
	// Display the main title of the program
	displayMainTitle();
	
	// Display a decorative line to separate the program sections
	displayRule();
	
	// Pause program execution until the user responds
	pause();
	
	// Clear the terminal screen before proceeding
	clear();
	
	// =====================================================================
	//                    DRIVING LICENSE ELIGIBILITY CHECK
	// =====================================================================
	
	displayMainTitle();
	
	// Repeat the prompt until the user enters a valid Yes/No response
	do {
		
		// Display an error message if the previous input was invalid
		if (invalidInput) {
			
			// Clear previous console lines to maintain a clean interface
			if (count >1)
				clearPreviousLine(4);
			else
				clearPreviousLine(3);
			cout << RED "\nInvalid input, please insert the correct input: " BOLD "Yes/No" RESET;
		}
		
		// Ask whether the customer possesses an active driving licence
		cout << "\nDo you have an active driving license? (Insert "
				BOLD "yes" RESET " if license is still valid)\n";
		
		// Read the customer's response
		getline(cin, hasLicense);
		
		// Mark the input as previously attempted and increment the attempt counter
		invalidInput = true;
		count++;
		
	} while (!isConfirmed(hasLicense));
	
	// Reset input attempt counter
	count = 0;
	
	// Reset invalid input flag for future validation
	invalidInput = false;
	
	// Check whether the customer has a valid driving licence.
	// If the customer answers No, terminate the rental process.
	if (!isConfirmed(hasLicense, true)) {
		
		// Clear the console and redisplay the main title
		clear();
		displayMainTitle();
		
		// Inform the customer that they are not eligible to rent a vehicle
		cout << RED "\nYou are " BOLD UNDERLINE "not eligible"
				RESET RED" to rent a car." RESET << endl;
		cout << "Thank you for using our service." << endl << endl;
		
		// Pause the program so the customer can read the message
		pause();
		
		// Clear the previous console output before terminating
		clearPreviousLine();
		
		// Terminate the program successfully
		return 0;
	}
	
	// =====================================================================
	//                               NAME INPUT                             
	// =====================================================================
	
	do {
		// Clear the terminal screen before displaying the registration form
		clear();
		
		// Display the main title of the program
		displayMainTitle();
		
		// Display the User Registration section heading
		cout << BLUE BOLD UNDERLINE "\nUser Registration\n" RESET;
		
		// Display the registration form fields with aligned labels
		cout << left << setw(18) << "\nName" << ": ____________________________";
		cout << left << setw(18) << "\nIC Number" << ": ____________________________";
		cout << left << setw(18) << "\nPhone Number" << ": ____________________________";
		cout << left << setw(18) << "\nLicense Class" << ": ____________________________\n\n";
		
		// Repeat the input process until a valid full name is entered
		do {
			// Prompt the user to enter their full name
			cout << "Insert your full name: ";
			getline(cin, user.fullName);
			
			// Convert the entered name into uppercase for consistent data storage
			user.fullName = toUppercase(user.fullName);
			
			// Clear the previously displayed input line
			clearPreviousLine();
			
			// Validate the entered name and display an error message if the format is incorrect
			if (count == 0) {
				cout << RED "Invalid input, please insert the correct format: "
						BOLD "A-Z, blankspace, -, ', and @ are allowed. Total Characters are 100 and below.\n" RESET;	
			}
			
			// Increment the input attempt counter
			count++;
			
		} while (!isName(user.fullName));
		
		// Clear the previously displayed input line
		clearPreviousLine(2);
		
		// Ask the user to confirm the entered full name
		confirm = confirmation("name", user.fullName);
		
		// Reset the invalid input flag before proceeding to the next registration field
		invalidInput = false;
		
		// Reset the input attempt counter for the next registration field
		count = 0;
		
	} while (!confirm);
	
	// Initialise the confirmation flag to false
	confirm = false;
	
	// =====================================================================
	//                               IC NUMBER                             
	// =====================================================================
	
	// Repeat the IC number registration process until the user confirms the details
	do {
		// Clear the terminal and redisplay the registration form
		clear();
		displayMainTitle();
		
		// Display the User Registration section heading
		cout << BLUE BOLD UNDERLINE "\nUser Registration\n" RESET;
		
		// Display the previously confirmed full name
		cout << left << setw(18) << "\nName" << ": " UNDERLINE << user.fullName << RESET;
		
		// Display placeholders for the remaining registration details
		cout << left << setw(18) << "\nIC Number" << ": ____________________________";
		cout << left << setw(18) << "\nPhone Number" << ": ____________________________";
		cout << left << setw(18) << "\nLicense Class" << ": ____________________________\n\n";
		
		// Repeat the input process until a valid IC number is entered
		do {
			// Prompt the user to enter their IC number
			cout << "Insert your IC Number: ";
			getline(cin, user.ic.icNumber);
			
			// Clear the previously displayed input line
			clearPreviousLine();
			
			// Clear the previous error message if an earlier attempt was made
			if (count > 0)
				clearPreviousLine();
			
			// Validate the IC number and display an error message if the format is incorrect
			if (!extractICNumber(user.ic.icNumber).valid) {
				cout << RED "Invalid input, please insert the correct format: "
						BOLD "YYMMDDPB###G\n" RESET;
			}
			
			// Increment the input attempt counter
			count++;
			
		} while (!extractICNumber(user.ic.icNumber).valid);
		
		// Ask the user to confirm the entered IC number
		confirm = confirmation("ic number", user.ic.icNumber);
		
		// Reset the invalid input flag and attempt counter
		invalidInput = false;
		count = 0;
	} while (!confirm);
	
	// Extract and store the validated IC information in the User structure
	user.ic = extractICNumber(user.ic.icNumber);
	
	// Check whether the user is identified as a Malaysian citizen
	if (!user.ic.isMalaysian) {
		
		 // Clear the terminal and display the main title
		clear();
		displayMainTitle();
		
		// Display an ineligibility message for non-Malaysian users
		cout << RED "\nYou are " BOLD UNDERLINE "not eligible" RESET RED " to rent a car." RESET << endl;
		cout << RED "We apologize for the inconvenience. Currently, our rental service is exclusively available to Malaysian citizens." RESET << endl;
		cout << "Thank you for your understanding and for considering DASZ Rental Car." << endl << endl;
		
		// Pause program execution to allow the user to read the message
		pause();
		
		// Clear the previous terminal line
		clearPreviousLine();
		
		// Terminate the registration process
		return 0;
		
	// Check whether the user's age is below the minimum rental age of 18
	} else if (2026 - user.ic.year < 18) {
		// Clear the terminal and display the main title
		clear ();
		displayMainTitle();
		
		// Display an ineligibility message for users below 18 years old
		cout << RED "\nYou are " BOLD UNDERLINE "not eligible" RESET RED" to rent a car." RESET << endl;
		cout << "Our company requires all customers to be at least " BOLD "18 years old" RESET " to rent a vehicle." << endl;
		cout << "We apologies for the inconvenience. Thank you for your understanding." << endl << endl;
		
		// Pause program execution to allow the user to read the message
		pause();
		
		// Clear the previous terminal line
		clearPreviousLine();
		
		// Terminate the registration process
		return 0;
	}
	
	// Initialise the confirmation flag to false
	confirm = false;
	
	// =====================================================================
	//                              PHONE NUMBER                            
	// =====================================================================
	
	// Repeat the phone number registration process until the user confirms the details
	do {
		// Clear the terminal and redisplay the registration form
		clear();
		displayMainTitle();
		
		// Display the User Registration section heading
		cout << BLUE BOLD UNDERLINE "\nUser Registration\n" RESET;
		
		// Display previously entered and confirmed registration details
		cout << left << setw(18) << "\nName" << ": " UNDERLINE << user.fullName << RESET;
		cout << left << setw(18) << "\nIC Number" << ": " UNDERLINE << user.ic.icNumber << RESET;
		
		// Display placeholders for the remaining registration details
		cout << left << setw(18) << "\nPhone Number" << ": ____________________________";
		cout << left << setw(18) << "\nLicense Class" << ": ____________________________\n\n";
		
		// Repeat the input process until a valid phone number is entered
		do {
			// Prompt the user to enter the remaining digits of their phone number
			cout << "Insert phone number (Example: 01XXXXXXXX): 01";
			getline(cin, user.phoneNumber);
			
			// Clear the previously displayed input line
			clearPreviousLine();
			
			// Clear the previous error message if an earlier attempt was made
			if (count > 0)
				clearPreviousLine();
			
			// Append the Malaysian mobile prefix '01' to the entered digits
			user.phoneNumber = "01" + user.phoneNumber;
			
			// Validate the completed phone number and display an error if the format is incorrect
			if (!isPhoneNumber(user.phoneNumber)){
				cout << RED "Invalid input, please insert the correct format: "
						BOLD "01XXXXXXXX\n" RESET;
			}
			
			// Increment the input attempt counter
			count++;
			
		} while (!isPhoneNumber(user.phoneNumber));
		
		// Ask the user to confirm the entered phone number
		confirm = confirmation("phone number", user.phoneNumber);
		
		// Reset the invalid input flag and attempt counter
		invalidInput = false;
		count = 0;
		
	} while (!confirm);
	
	// Initialise the confirmation flag to false
	confirm = false;
	
	// =====================================================================
	//                             LICENSE CLASS                           
	// =====================================================================
	
	// Repeat the licence class selection until the user confirms the details
	do {
		// Clear the terminal and redisplay the registration form
		clear();
		displayMainTitle();
		
		// Display the User Registration section heading
		cout << BLUE BOLD UNDERLINE "\nUser Registration\n" RESET;
		
		// Display previously entered registration details
		cout << left << setw(18) << "\nName" << ": " UNDERLINE << user.fullName << RESET;
		cout << left << setw(18) << "\nIC Number" << ": " UNDERLINE << user.ic.icNumber << RESET;
		cout << left << setw(18) << "\nPhone Number" << ": " UNDERLINE << user.phoneNumber << RESET;
		
		// Display the placeholder for the driving licence class
		cout << left << setw(18) << "\nLicense Class" << ": ____________________________\n\n";
		
		// Display the available driving licence classes and their descriptions
		cout << " Available Driving License Classes" << endl;
		cout << "-----------------------------------" << endl;
		cout << " [1] Class D  - Manual / Automatic" << endl;
		cout << " [2] Class DA - Automatic Only" << endl;
		cout << "-----------------------------------" << endl << endl;
		
		// Repeat the selection process until a valid option is entered
		do {
			// Prompt the user to select a driving licence class
			cout << "Select your license class (1-2): ";
			getline(cin, option);
			
			// Clear the previously displayed input line
			clearPreviousLine();
			
			// Clear the previous error message if an earlier attempt was made
			if (count > 0)
				clearPreviousLine();
			
			// Validate the selected option (only 1 or 2 is accepted)
			if ((option != "1") && (option != "2")) {
				cout << RED "Invalid input, please insert the correct format: "
						BOLD "1 or 2 only\n" RESET;
			}
			
			// Increment the input attempt counter
			count++;
				
		} while ((option != "1") && (option != "2"));
		
		// Assign the corresponding driving licence class based on the selected option
		switch (stringToInt(option)) {
			case 1:
				user.licenseClass = "D";
				break;
			case 2:
				user.licenseClass = "DA";
				break;
		}
		
		// Ask the user to confirm the selected driving licence class
		confirm = confirmation("license class", user.licenseClass);
		
		// Reset the invalid input flag and attempt counter
		invalidInput = false;
		count = 0;
		
	} while (!confirm);
	
	// Initialise the confirmation flag to false
	confirm = false;
	
	
	// =====================================================================
	//                            VEHICLE CATEGORY                          
	// =====================================================================
	
	// Initialise category as an empty string
	category = "";
	string vehicleStatus;
	
	do {
		// Check whether the user needs to select a vehicle category
		if (category == "") {
			
			do {
				// Ask the user to select a vehicle category
				category = vehiclePick();
				
				// Find minimum and maximum specifications and rental rates
            	// based on the selected category and user's licence class
				findMinMax(category, user.licenseClass, vehicleStatus,
						   minSeat, maxSeat,
						   minHourlyRate, maxHourlyRate,
						   minDailyRate, maxDailyRate);
				
				// Check whether any eligible vehicles are available
				if (minSeat == 0 || vehicleStatus == "Unavailable") {
					// Clear the console and display the main title
					clear();
					displayMainTitle();
					
					// Inform the user that no eligible vehicles are available
					cout << RED BOLD "\nThere is no available vehicle.\n" RESET;
					
					// Pause before displaying the category menu again
					pause();
				}
				
			} while (minSeat == 0 || vehicleStatus == "Unavailable");
		}
		
		// Clear the console and redisplay the main title
		clear();
		displayMainTitle();
		
		// Display the selected vehicle category in the requirements heading
		cout << endl << BLUE BOLD UNDERLINE "Vehicle Requirements - "<< category << "\n" RESET;
		
		// Explain the purpose of the requirements section
		cout << "\nPlease specify your preferred vehicle requirements.\n";
		
		// Display the passenger capacity section
		cout << "\n1. PASSENGER CAPACITY" << endl;
		cout << "--------------------------------------------------------------------------------\n";
		
		// Check whether all available vehicles have the same passenger capacity
		if (minSeat == maxSeat) {
			
			// Store the fixed passenger capacity as the filtering range
		    filterMinSeat = minSeat;
		    filterMaxSeat = maxSeat;
			
			// Display the fixed passenger capacity without requesting input
			cout << "   Capacity		 : "
				 << right << setw(2) << minSeat << " passengers\n";
				 
		} else {
			
			// Display the minimum and maximum available passenger capacities
			cout << "   Minimum Capacity : "
				 << right << setw(2) << minSeat << " passengers\n";
			
			cout << "   Maximum Capacity : "
				 << right << setw(2) << maxSeat << " passengers\n";	
			
			// Ask the user to specify the preferred number of passengers
			cout << "\n   How many passengers will be travelling?\n\n";
			
			// Reset the input validation flag before collecting requirements
			invalidInput = false;
			
			// Get the minimum passenger requirement
			do {
				// Clear the previous input line if the previous input was invalid
				if (invalidInput) {
					clearPreviousLine();
				}
				
				// Prompt the user to enter the minimum number of passengers
				cout << "   Minimum number of passengers : ";
				getline(cin, temp.strInput);
				
				// Check whether the input is a valid integer
				if (!isInt(temp.strInput)) {
					invalidInput = true;
				} else {
					// Convert the input string into an integer
					temp.intInput = stringToInt(temp.strInput);
					
					// Ensure the minimum passenger requirement is within the available range
					if (temp.intInput < minSeat || temp.intInput > maxSeat) {
						invalidInput = true;
					} else {
						invalidInput = false;
					}
				}
				
			} while (invalidInput);
			
			// Store the user's minimum passenger requirement
			filterMinSeat = temp.intInput;
			
			// Reset temporary input variables for the next input
			resetTemp(temp);
			
			// Reset the input validation flag
			invalidInput = false;
			
			// Clear the previous input line
			clearPreviousLine();
			
			// Check whether the selected minimum capacity is equal to the maximum available capacity
			if (filterMinSeat == maxSeat) {
				
				// Display a single passenger capacity value
				cout << "   Number of passengers : "
					 << right << setw(2) << filterMinSeat << " passengers\n";
			
			} else {
				
				// Display the selected minimum passenger requirement
				cout << "   Minimum number of passengers : "
					 << right << setw(2) << filterMinSeat << " passengers\n";
					 
				// Get the maximum passenger requirement
				do {
					// Clear the previous input line if the previous input was invalid
					if (invalidInput) {
						clearPreviousLine();
					}
					
					// Prompt the user to enter the maximum number of passengers
					cout << "   Maximum number of passengers : ";
					getline(cin, temp.strInput);
					
					// Check whether the input is a valid integer
					if (!isInt(temp.strInput)) {
						invalidInput = true;
					} else {
						// Convert the input string into an integer
						temp.intInput = stringToInt(temp.strInput);
						
						// Ensure the maximum is not below the selected minimum
                    	// and does not exceed the available passenger capacity
						if (temp.intInput < filterMinSeat || temp.intInput > maxSeat) {
							invalidInput = true;
						} else {
							invalidInput = false;
						}
					}
					
				} while (invalidInput);
				
				// Store the user's maximum passenger requirement
				filterMaxSeat = temp.intInput;
				
				// Check whether the minimum and maximum passenger requirements are identical
				if (filterMaxSeat == filterMinSeat) {
					
					// Clear the previous two lines and display a single capacity value
					clearPreviousLine(2);
					
					cout << "   Number of passengers : "
						 << right << setw(2) << filterMinSeat << " passengers\n";
					
				} else {
					
					 // Display the selected maximum passenger requirement
					clearPreviousLine();
					cout << "   Maximum number of passengers : "
						 << right << setw(2) << filterMaxSeat << " passengers\n";
				}
			}
		}
		
		// Reset temporary input variables before collecting rental duration
		resetTemp(temp);
		
		// Display the rental duration section
		cout << "\n\n2. RENTAL DURATION" << endl;
		cout << "--------------------------------------------------------------------------------\n";
		
		// Ask the user to select their preferred rental duration
		cout << "   How would you like to rent the vehicle?" << endl << endl;
		
		// Display the available rental options
		cout << "   [1] Hourly Rental" << endl;
		cout << "   [2] Daily Rental" << endl << endl;
		
		// Reset the input validation flag before collecting requirements
		invalidInput = false;
		
		// Get and validate the user's rental type selection
		do {
			// Clear the previous input line if the previous input was invalid
			if (invalidInput) {
				clearPreviousLine();
			}
			
			// Prompt the user to select a rental type
			cout << "   Please select your rental type: ";
			getline(cin, temp.strInput);
			
			// Check whether the input is a valid integer
			if (!isInt(temp.strInput)) {
				invalidInput = true;
			} else {
				// Convert the input string into an integer
				temp.intInput = stringToInt(temp.strInput);
				
				// Ensure the selected rental type is either hourly or daily
				if (temp.intInput == 1 || temp.intInput == 2) {
					invalidInput = false;
				} else {
					invalidInput = true;
				}
			}
			
		} while (invalidInput);
		
		// Store the selected rental type
        // 1 represents hourly rental, while 2 represents daily rental
		rentalType = temp.intInput;
		
		// Reset temporary input variables before collecting the rental budget
		resetTemp(temp);
		
		// Display the rental budget section
		cout << "\n\n3. RENTAL BUDGET" << endl;
		cout << "--------------------------------------------------------------------------------\n";
		
		// Inform the user to refer to the rental rates before specifying a budget
		cout << "   Please refer to the rental rates below before specifying your budget."
			 << endl << endl;
		
		// Set monetary values to display two decimal places
		cout << fixed << setprecision(2);
		
		// Display the hourly and daily rental rate ranges for the selected category
		cout << "   +----------------------+-------------------------+" << endl;
		cout << "   | Rental Type          | Price Range (RM)        |" << endl;
		cout << "   +----------------------+-------------------------+" << endl;
		
		// Display the minimum and maximum hourly rental rates
		cout << "   | Hourly Rental        | RM " << right << setw(7) << minHourlyRate <<
									     " - RM " << right << setw(7) << maxHourlyRate << " |" << endl;
		
		// Display the minimum and maximum daily rental rates
		cout << "   | Daily Rental         | RM " << right << setw(7) << minDailyRate <<
									     " - RM " << right << setw(7) << maxDailyRate << " |" << endl;
		
		cout << "   +----------------------+-------------------------+" << endl << endl;
		
		// Inform the user that entering 'X' means they have no specific budget preference
		cout << "   Specify your rental budget (Enter 'X' if you do not have a specific budget)"
			 << endl << endl;
		
		// Reset the input validation flag before collecting the minimum budget
		invalidInput = false;
		
		// Get and validate the user's minimum rental budget
		do {
			// Clear the previous input line if the previous input was invalid
			if (invalidInput) {
				clearPreviousLine();
			}
			
			// Display the appropriate budget prompt based on the selected rental type
			if (rentalType == 1)
				cout << "   Minimum Hourly Budget (RM): ";
			else if (rentalType == 2)
				cout << "   Minimum Daily Budget (RM): ";
			
			// Get the user's minimum budget
			getline(cin, temp.strInput);
			
			// Check whether the user has entered 'X' to indicate no specific budget
			if (toUppercase(temp.strInput) != "X") {
				
				// Check whether the input is a valid decimal number
				if (!isDouble(temp.strInput)) {
					invalidInput = true;
				} else {
					// Convert the input string into a double value
					temp.doubleInput = stringToDouble(temp.strInput);
					
					// Validate the minimum budget against the selected rental type's rate range
					if (rentalType == 1) {
						// Check whether the hourly budget is within the available hourly rate range
						invalidInput = (temp.doubleInput < minHourlyRate ||
									    temp.doubleInput > maxHourlyRate);
						
					} else if (rentalType == 2) {
						// Check whether the daily budget is within the available daily rate range
						invalidInput = (temp.doubleInput < minDailyRate ||
										temp.doubleInput > maxDailyRate);
					
					}
				}
				
			} else {
				// Accept 'X' to indicate that the user has no specific budget preference
				invalidInput = false;
				
			}
			
		} while (invalidInput);
		
		if (toUppercase (temp.strInput) != "X") {
			// Store the minimum budget according to the selected rental type
			if (rentalType == 1)
				filterMinHourlyRate = temp.doubleInput;
			else
				filterMinDailyRate = temp.doubleInput;
		} else {
			clearPreviousLine();
			// Store the minimum budget according to the selected rental type
			if (rentalType == 1) {
				filterMinHourlyRate = minHourlyRate;
				cout << "   Minimum Hourly Budget (RM): " << filterMinHourlyRate << endl;
			}
			else {
				filterMinDailyRate = minDailyRate;
				cout << "   Minimum Daily Budget (RM): " << filterMinDailyRate << endl;
			}
		}
		
		// Reset temporary input variables before collecting the maximum budget
		resetTemp(temp);
		
		// Reset the input validation flag
		invalidInput = false;
		
		// Get and validate the user's maximum rental budget
		do {
			// Clear the previous input line if the previous input was invalid
			if (invalidInput) {
				clearPreviousLine();
			}
			
			// Display the appropriate maximum budget prompt based on the rental type
			if (rentalType == 1)
				cout << "   Maximum Hourly Budget (RM): ";
			else
				cout << "   Maximum Daily Budget (RM): ";
			
			// Get the user's maximum budget
			getline(cin, temp.strInput);
			
			// Check whether the user has entered 'X' to indicate no specific maximum budget
			if (toUppercase(temp.strInput) != "X") {
				
				// Check whether the input is a valid decimal number
				if (!isDouble(temp.strInput)) {
					invalidInput = true;
				} else {
					// Convert the input string into a double value
					temp.doubleInput = stringToDouble(temp.strInput);
					
					// Validate the maximum budget against the selected rental type's rate range
					if (rentalType == 1) {
						// Ensure the maximum hourly budget is not below the minimum
               			// and does not exceed the highest available hourly rate
						invalidInput = (temp.doubleInput < filterMinHourlyRate ||
										temp.doubleInput > maxHourlyRate);
						
					} else if (rentalType == 2) {
						// Ensure the maximum daily budget is not below the minimum
                		// and does not exceed the highest available daily rate
						invalidInput = (temp.doubleInput < filterMinDailyRate ||
										temp.doubleInput > maxDailyRate);
					
					}
				}
				
			} else {
				// Accept 'X' to indicate that the user has no specific maximum budget
				invalidInput = false;
			}
		
		} while (invalidInput);
		
		// Assign the maximum budget based on the user's input
		if (toUppercase(temp.strInput) == "X") {
			
			// Use the highest available rate when no maximum budget is specified
			if (rentalType == 1)
				filterMaxHourlyRate = maxHourlyRate;
			else
				filterMaxDailyRate = maxDailyRate;
			
		} else {
			
			// Store the specified maximum budget according to the rental type
			if (rentalType == 1)
				filterMaxHourlyRate = temp.doubleInput;
			else
				filterMaxDailyRate = temp.doubleInput;
		
		}
		
		// Check whether the minimum and maximum hourly budgets are identical
		if ((filterMaxHourlyRate == filterMinHourlyRate) && rentalType == 1) {
			
			// Clear the previous two lines and display a single hourly budget value
			clearPreviousLine(2);
			cout << "   Maximum Hourly Budget (RM): "
				 << filterMaxHourlyRate << endl;
		
		// Check whether the minimum and maximum daily budgets are identical
		} else if (filterMaxDailyRate == filterMinDailyRate && rentalType == 2) {
			
			// Clear the previous two lines and display a single daily budget value
			clearPreviousLine(2);
			cout << "   Maximum Daily Budget (RM): "
				 << filterMaxDailyRate << endl;
		
		// Check whether the user entered 'X' for the maximum budget
		} else if (toUppercase(temp.strInput) == "X") {
			
			// Display the maximum budget using the highest available rate
			if (rentalType == 1) {
				clearPreviousLine();
				cout << "   Maximum Hourly Budget (RM): "
					 << filterMaxHourlyRate << endl;
			} else {
				clearPreviousLine();
				cout << "   Maximum Daily Budget (RM): "
					 << filterMaxDailyRate << endl;
			}
		}
		
		// Display a divider before the requirements menu
		cout << "\n\n--------------------------------------------------------------------------------\n";
		
		// Display the available actions for the user's requirements
		cout << "[1] Confirm Requirements" << endl;
		cout << "[2] Modify Requirements" << endl;
		cout << "[0] Back to Vehicle Categories" << endl << endl;
		
		// Reset temporary input variables and clear the input validation flag
		resetTemp(temp);
		invalidInput = false;
		
		// Get and validate the user's menu selection
		do {
			// Clear the previous input line if the previous input was invalid
			if (invalidInput)
				clearPreviousLine();
			
			// Prompt the user to select an option
			cout << "Select your option: ";
			getline(cin, temp.strInput);
			
			// Check whether the input is a valid integer
			if (!isInt(temp.strInput)) {
				invalidInput = true;
			
			// Ensure that the input is not empty
			} else if (temp.strInput.length() == 0) {
				invalidInput = true;
			
			} else {
				// Convert the input string into an integer
				temp.intInput = stringToInt(temp.strInput);
				
				// Ensure the selected option is within the permitted range (0-2)
				if (temp.intInput < 0 || temp.intInput > 2) {
					invalidInput = true;
				} else {
					invalidInput = false;
				}
			}
			
		} while (invalidInput);
		
		// Check whether the user wants to return to the vehicle category menu
		if (temp.intInput == 0)
			category = "";
			
		// Repeat the requirements process if the user wants to return to categories
		// or modify the existing requirements	
	} while (category == "" || temp.intInput == 2);
	
	// Clear the console and display the main program title
	clear();
	displayMainTitle();
	
	cout << endl;
	
	// Allow the user to select a vehicle based on the rental type and selected filters
	// For hourly rentals, filter vehicles using the hourly rate
	// For daily rentals, filter vehicles using the daily rate
	if (rentalType == 1)
		user.carID = selectVehicle(rentalType, user.licenseClass, category,
									   filterMinSeat, filterMaxSeat,
									   filterMinHourlyRate, filterMaxHourlyRate);
	else
		user.carID = selectVehicle(rentalType, user.licenseClass, category,
									   filterMinSeat, filterMaxSeat,
									   filterMinDailyRate, filterMaxDailyRate);
	
	// Initialize variables to track the selected vehicle and remaining available units
	bool picked = false;
	int carAvailable = 0;
	
	// Search through the vehicle inventory to find an available unit of the selected car model
	for (int i = 0; i < 100; i++) {
		
		// Check whether the current vehicle belongs to the selected car model
		if (vehicles[i].carId == user.carID) {
			
			// Assign the first available vehicle to the user
			if (vehicles[i].status == "Available" && !picked) {
				user.vehicleID = vehicles[i].id;
				
				// Update the vehicle status to prevent it from being selected by another user
				vehicles[i].status = "Not Available";
				picked = true;
			
			// Count the remaining available units of the same car model
			} else if (vehicles[i].status == "Available") {
				carAvailable++;
			}
		
		// Stop searching once the selected car model has been passed
		} else if (picked) {
			break;
		}
	}
	
	// If no other units of the selected car model are available,
	// update the overall car model status to "Not Available"
	if (carAvailable == 0) {
		cars[user.carID - 1].status = "Not Available";
	}
	
	// Save the updated vehicle and car inventory information
	saveCars();
	saveVehicles();
	
	// Clear the console and redisplay the main program title
	clear();
	displayMainTitle();
	
	// Display the selected vehicle's information
	cout << endl << "============================================================";
	cout << endl << "                    VEHICLE DETAILS";
	cout << endl << "============================================================" << endl;
	
	// Retrieve and display the selected vehicle's details
	cout << "\n  Plate Number : " << vehicles[user.vehicleID - 1].plateNumber;
	cout << "\n  Model        : " << cars[user.carID - 1].name;
	cout << "\n  Hatchback    : " << cars[user.carID - 1].category;
	cout << "\n  Transmission : " << cars[user.carID - 1].transmission;
	cout << "\n  Fuel Type    : " << cars[user.carID - 1].fuel;
	cout << "\n  Passengers   : " << cars[user.carID - 1].passenger;
	cout << "\n  Luggage      : " << cars[user.carID - 1].luggage << endl;
	
	// Display the rental type heading
	cout << endl << "============================================================";
	
	if (rentalType == 1)
		cout << endl << "                     HOURLY RENTAL";
	else 
		cout << endl << "                      DAILY RENTAL";
	cout << endl << "============================================================" << endl << endl;
	
	// Reset input validation status and temporary input variables
	invalidInput = false;
	resetTemp(temp);
	
	// Handle hourly rental duration selection
	if (rentalType == 1) {
		
		// Display the hourly rental rate and duration limits
		cout << "  Hourly Rate : RM" << cars[user.carID - 1].hourlyRate << endl << endl;
		cout << "  Rental Duration" << endl;
		cout << "  ----------------------------------------------------------" << endl;
		cout << "  Minimum : 1 Hour" << endl;
		cout << "  Maximum : 23 Hours" << endl << endl;
		
		// Prompt the user to enter the desired rental duration
		cout << "How many hours would you like to rent?" << endl;
		
		// Validate the input until a valid duration is entered
		do {
			
			// Clear the previous input line if the previous input was invalid
			if (invalidInput)
				clearPreviousLine();
			
			cout << "Enter Duration (1-23): ";
			getline(cin, temp.strInput);
			
			// Check whether the input contains a valid integer
			if (isInt(temp.strInput)) {
				temp.intInput = stringToInt(temp.strInput);
				
				// Ensure the rental duration is within the permitted range
				if (temp.intInput >= 1 && temp.intInput <= 23) {
					invalidInput = false;
				} else {
					invalidInput = true;
				}
				
			} else {
				invalidInput = true;
			}
			
		} while (invalidInput);
		
		// Store the validated rental duration in the user's record
		user.hourDuration = temp.intInput;
		user.dayDuration = 0;
		
	} else {
		
		// Display the daily rental rate and duration limits
		cout << "  Daily Rate : RM" << cars[user.carID - 1].dailyRate << endl << endl;
		cout << "  Rental Duration" << endl;
		cout << "  ----------------------------------------------------------" << endl;
		cout << "  Minimum : 1 Day" << endl;
		cout << "  Maximum : 30 Days" << endl << endl;
		
		// Prompt the user to enter the desired rental duration
		cout << "How many days would you like to rent?" << endl;
		
		// Validate the input until a valid duration is entered
		do {
			
			// Clear the previous input line if the previous input was invalid
			if (invalidInput)
				clearPreviousLine();
			
			cout << "Enter Duration (1-30): ";
			getline(cin, temp.strInput);
			
			// Check whether the input contains a valid integer
			if (isInt(temp.strInput)) {
				temp.intInput = stringToInt(temp.strInput);
				
				// Ensure the rental duration is within the permitted range
				if (temp.intInput >= 1 && temp.intInput <= 30) {
					invalidInput = false;
				} else {
					invalidInput = true;
				}
				
			} else {
				invalidInput = true;
			}
			
		} while (invalidInput);
		
		// Store the validated rental duration in the user's record
		user.dayDuration = temp.intInput;
		user.hourDuration = user.dayDuration * 24;
	}
	
	// Reset temporary input variables after completing the duration selection
	resetTemp(temp);
	
	if (rentalType == 1) {
		user.rentalType = "Hourly";
	} else {
		user.rentalType = "Daily";
	}
	
	clear();
	displayMainTitle();
	
	cout << "\n============================================================\n";
	cout << "                     PROMOTION / VOUCHER\n";
	cout << "============================================================\n\n";
	
	cout << "  " BLUE BOLD UNDERLINE "Rental Information\n" RESET;
	cout << "  ----------------------------------------------------------\n";
	cout << "  Vehicle          : " << cars[user.carID - 1].name << endl;
	cout << "  Plate Number     : " << vehicles[user.vehicleID - 1].plateNumber << endl;
	cout << "  Rental Type      : " << user.rentalType << endl;
	if (rentalType == 1) {
		cout << "  Rental Duration  : " << user.hourDuration << " Hours\n";
		cout << "  Hourly Rate      : RM" << right << setw(7) << cars[user.carID - 1].hourlyRate << endl;
		user.subtotal = cars[user.carID - 1].hourlyRate * user.hourDuration;
	} else {
		cout << "  Rental Duration  : " << user.dayDuration << " Days\n";
		cout << "  Daily Rate       : RM" << right << setw(7) << cars[user.carID - 1].dailyRate << endl;
		user.subtotal = cars[user.carID - 1].dailyRate * user.dayDuration;
	}
	cout << "  Subtotal         : RM" << right << setw(7) << user.subtotal << endl;
	cout << "  ----------------------------------------------------------\n\n";
	
	cout << "  Do you have a promotion code?\n\n";
	
	bool found = false;
	invalidInput = false;
	count = 0;
	
	do {
		if (invalidInput && count > 0)
			clearPreviousLine(2);
		else if (invalidInput)
			clearPreviousLine();
		
		if (invalidInput)
			cout << RED "  [!] Invalid or expired promotion code.\n" RESET;
		
		cout << "Enter Promotion Code (0 to skip): ";
		getline(cin, temp.strInput);
				
		if (temp.strInput != "0"){
			temp.strInput = toUppercase(temp.strInput);
			
			for (int i = 0; i < 4; i++) {
				if (temp.strInput == promotions[i].code) {
					if (promotions[i].minSpending <= user.subtotal &&
						promotions[i].minRentalDays <= user.dayDuration &&
						promotions[i].status == "Available") {
							temp.intInput = promotions[i].id;
							invalidInput = false;
							found = true;
							break;
					} else {
						invalidInput = true;
					}
				}
			}
			
			if (!found)
				invalidInput = true;
			
		} else {
			invalidInput = false;
		}
		count++;
	} while (invalidInput);
	
	if (temp.strInput != "0") {
		user.promotionID = temp.intInput;
		user.totalDiscount = user.subtotal * static_cast<double>(promotions[user.promotionID - 1].discountRate / 100.00);
		if (promotions[user.promotionID - 1].maxDiscount != 0) {
			if (user.totalDiscount > promotions[user.promotionID - 1].maxDiscount)
				user.totalDiscount = promotions[user.promotionID - 1].maxDiscount;
		}
	} else
		user.totalDiscount = 0.00;
		
	if (promotions[user.promotionID - 1].code != "DASZSTUDENT" && temp.strInput != "0") {
		promotions[user.promotionID - 1].status = "Not Available";
		savePromotions();
	}
	
	user.totalPrice = user.subtotal - user.totalDiscount;
	
	clear();
	displayMainTitle();
	
	if (temp.strInput != "0") {
		cout << "\n============================================================\n";
		cout << "                     PROMOTION APPLIED\n";
		cout << "============================================================\n\n";
		
		cout << "  Promotion Code  : " << promotions[user.promotionID - 1].code << endl;
		cout << "  Description     : " << promotions[user.promotionID - 1].description << endl;
		cout << "  Discount Rate   : " << promotions[user.promotionID - 1].discountRate << "%\n\n";
		
		cout << "  Rental Subtotal :  RM" << right << setw(7) << user.subtotal << endl;
		cout << "  Discount        : -RM" << right << setw(7) << user.totalDiscount << endl << endl;
		
		cout << "  ----------------------------------------------------------\n";
		cout << "  Subtotal        : RM" << right << setw(7) << user.subtotal << endl;
		cout << "  Total Discount  : RM" << right << setw(7) << user.totalDiscount << endl;
		cout << "  Final Price     : RM" << right << setw(7) << user.totalPrice << endl << endl;
	} else {
		cout << "\n============================================================\n";
		cout << "                    RENTAL PRICE SUMMARY\n";
		cout << "============================================================\n\n";
		
		cout << "  Promotion       : None\n";
		cout << "  Discount        : RM0.00\n\n";
		
		cout << "  ----------------------------------------------------------\n";
		cout << "  Rental Subtotal : RM" << right << setw(7) << user.subtotal << endl;
		cout << "  Total Discount  : RM   0.00\n\n";
		
		cout << "  ----------------------------------------------------------\n";
		cout << "  Final Price     : RM" << right << setw(7) << user.totalPrice << endl << endl;
	}
	cout << "============================================================\n";
	pause();
	
	clear();
	displayMainTitle();
	cout << "\t\t                                RENTAL INVOICE\n";
	cout << "\t\t==============================================================================\n\n";
	
	cout << "\t\t  Invoice Date  : " << getDate() << endl << endl;
	
	cout << "\t\t  CUSTOMER INFORMATION\n";
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  Customer Name : " << user.fullName << endl;
	cout << "\t\t  IC Number     : " << user.ic.icNumber << endl;
	cout << "\t\t  Phone Number  : " << user.phoneNumber << endl << endl;
	
	cout << "\t\t  VEHICLE INFORMATION\n";
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  Vehicle       : " << cars[user.carID - 1].name<< endl;
	cout << "\t\t  Plate Number  : " << vehicles[user.vehicleID - 1].plateNumber << endl;
	cout << "\t\t  Category      : " << cars[user.carID - 1].category << endl;
	cout << "\t\t  Transmission  : " << cars[user.carID - 1].transmission << endl << endl;
	
	cout << "\t\t  RENTAL INFORMATION\n";
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  Rental Type   : " << user.rentalType << endl;
	cout << "\t\t  Duration      : ";
	if (rentalType == 1) {
		cout << user.hourDuration << " Hours\n";
		cout << "\t\t  Hourly Rate   : RM" << cars[user.carID - 1].hourlyRate << endl << endl;
	} else {
		cout << user.dayDuration << " Days\n";
		cout << "\t\t  Daily Rate    : RM" << cars[user.carID - 1].dailyRate << endl << endl;
	}
	
	cout << "\t\t  PRICE BREAKDOWN\n";
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  Rental Charges                                                 RM" << right << setw(9) << user.subtotal << endl;
	
	if (user.totalDiscount != 0) {
		stringstream promotionDetails;
		promotionDetails << "Promotion (" << promotions[user.promotionID - 1].code
						 << " - " << promotions[user.promotionID - 1].discountRate
						 << "%)";
		cout << "\t\t  " << left << setw(62) << promotionDetails.str() << "-RM" << right << setw(9) << user.totalDiscount << endl;
	} else {
		cout << "\t\t  Promotion                                                     -RM     0.00\n";
	}
	cout << "\t\t  --------------------------------------------------------------------------\n";
	cout << "\t\t  TOTAL AMOUNT DUE                                               RM" << right << setw(9) << user.totalPrice << endl << endl;
	
	cout << "\t\t==============================================================================\n";
	cout << "\t\t                           STATUS: PENDING PAYMENT\n";
	cout << "\t\t==============================================================================\n\n";
	
	cout << "\t\t                   Thank you foe choosing DASZ Rental Car!\n";
	cout << "\t\t==============================================================================\n";
	
	return 0;
}

// ============================================================
//                    USER-DEFINED FUNCTIONS
// ============================================================

// ===================== DISPLAY FUNCTION =====================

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

// Function to display rule and regulation
void displayRule () {
	cout << BOLD UNDERLINE "\nRental Rules & Regulations" RESET<< endl;
	cout << "Please read and understand the following rules before proceeding with your car rental." << endl;
	
	cout << "\n1. Customer Eligibility" << endl;
	cout << "   - Rental services are exclusively available to Malaysian citizens." << endl;
	cout << "   - Customers must provide a valid Malaysian Identity Card (MyKad) for verification." << endl;
	cout << "   - Foreign identification documents, including foreign identity cards and passports, are not accepted." << endl;
	cout << "   - Customers must possess a valid Malaysian driving license." << endl;
	cout << "   - All personal information provided must be accurate and verifiable." << endl;
	
	cout << "\n2. Booking & Payment" << endl;
	cout << "   - Customers must provide accurate personal information when making a booking." << endl;
	cout << "   - Rental bookings are subject to vehicle availability." << endl;
	cout << "   - Payment and security deposit requirements must be fulfilled before vehicle collection." << endl;
	
	cout << "\n3. Vehicle Collection" << endl;
	cout << "   - Customers must inspect the vehicle before accepting it." << endl;
	cout << "   - Any existing damage must be reported before driving away." << endl;
	cout << "   - Customers must collect the vehicle at the agreed date, time and location." << endl;
	
	cout << "\n4. During the Rental Period" << endl;
	cout << "   - Only authorised drivers may operate the rented vehicle." << endl;
	cout << "   - Late returns may incur additional charges." << endl;
	cout << "   - Vehicles must be returned in acceptable condition." << endl;
	cout << "   - Any accidents, damage or mechanical problems must be reported immediately." << endl;
	
	cout << "\n5. Vehicle Return" << endl;
	cout << "   - Vehicles must be returned on the agreed date, time and location." << endl;
	cout << "   - Late returns may incur additional charges." << endl;
	cout << "   - Vehicles must be returned in acceptable condition." << endl;
	
	cout << "\n6. Damage & Responsibility" << endl;
	cout << "   - Customers are responsible for damage caused by negligence or misuse, subject to the rental agreement." << endl;
	cout << "   - Customers must immediately inform the company if the vehicle is involved in an accident." << endl;
	cout << "   - Customers must not attempt unauthorised repairs." << endl;
	
	cout << "\n7. Cancellation & Refund" << endl;
	cout << "   - Cancellation and refund requests are subject to the company's cancellation policy." << endl;
	cout << "   - Any applicable charges will be communicated to the customer." << endl;
	
	cout << BOLD "\nBy proceeding with a booking, customers acknowledge that they have read and agreed to the rental rules and regulations." RESET << endl;
}

void displayVehicleCategory () {
	cout << BOLD "\n\t\t                               " UNDERLINE "Vehicle Category" RESET << endl;
	cout << "Please select your preferred vehicle category." << endl;
	cout << "\n[1] HATCHBACK";
	cout << "\n    Compact and economical vehicles, ideal for city driving,";
	cout << "\n    small families and easy parking." << endl;
	
	cout << "\n[2] SEDAN";
	cout << "\n    Comfortable vehicles with separate boot space, suitable";
	cout << "\n    for daily commuting and longer journeys." << endl;
	
	cout << "\n[3] SUV";
	cout << "\n    Spacious vehicles with higher driving positions, suitable";
	cout << "\n    for families and road trips." << endl;
	
	cout << "\n[4] MPV";
	cout << "\n    Multi-purpose vehicles offering additional seating and";
	cout << "\n    flexible cabin space for larger families." << endl;
	
	cout << "\n[5] PREMIUM MPV";
	cout << "\n    Luxury vehicles featuring enhanced comfort and spacious";
	cout << "\n    interiors, ideal for executive and family travel." << endl;
	
	cout << "\n[6] PICKUP / 4WD";
	cout << "\n    Practical vehicles designed for transporting goods,";
	cout << "\n    outdoor activities and challenging terrain." << endl;
	
	cout << "\n[7] VAN";
	cout << "\n    High-capacity vehicles designed for group transportation";
	cout << "\n    and larger luggage requirements." << endl;
	
	cout << "\n[0] View All Categories" << endl;
}

// ============================================================
//                      PROCESSING FUNCTION 
// ============================================================

// Function to clear all displayed content from the terminal
void clear () {
	
	// Execute the Windows command to clear the console screen
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");
	#endif
}

// Function to pause program execution until the user responds
void pause () {
	
	// Execute the system pause command to wait for user input
	cout << "Press Enter to Continue...";
	cin.get();
}

// Function to clear the previous lines displayed in the console
void clearPreviousLine(int loop) {
	
	// Repeat the clearing process based on the specified number of lines
	for (int i = 0; i < loop; i++) {
		
		// Move the terminal cursor up by one line without changing its column position
		cout << "\033[1A";
		
		// Clear the entire current line without moving the cursor
    	cout << "\033[2K";
	}
}

// Loop through each character in the input string
string toLowercase (string text) {
	
	// Check whether the character is an uppercase alphabet (A-Z)
	for (int i = 0; i < text.length(); i++) {
		
		// Convert the uppercase character to lowercase using ASCII values
        // The ASCII value of a lowercase letter is 32 greater than its uppercase equivalent
        // Example: 'A' (65) + 32 = 'a' (97)
		if (text[i] >= 'A' && text[i] <= 'Z') {
			text[i] = text[i] + 32;
		}
	}
	
	// Return the converted string
	return text;
}

// Function to convert all lowercase letters in a string to uppercase
string toUppercase (string text) {
	
	// Loop through each character in the input string
	for (int i = 0; i < text.length(); i++) {
		
		// Check whether the character is a lowercase alphabet (a-z)
		if (text[i] >= 'a' && text[i] <= 'z') {
			
			// Convert the lowercase character to uppercase using ASCII values
            // The ASCII value of a lowercase letter is 32 greater than its uppercase equivalent
            // Example: 'a' (97) - 32 = 'A' (65)
			text[i] = text[i] - 32;
		}
	}
	
	// Return the converted string
	return text;
}

// Function to validate whether a string contains only integer digits
bool isInt (string input) {
	
	// Get the total number of characters in the input string
	int length = input.length();
	
	// Check each character in the input string
	for (int i = 0; i < length; i++) {
		
		// Reject the input if the character is not a numeric digit (0-9)
		if (input[i] < '0' || input[i] > '9') {
			return false;
		}
	}
	
	// Return true if all characters are numeric digits
	return true;
}

// Function to validate whether a string contains a valid decimal number format
bool isDouble (string input) {
	
	// Get the total number of characters in the input string
	int length = input.length();
	
	// Initialise a counter to track the number of decimal points
	int countPoint = 0;
	
	// Check each character in the input string
	for (int i = 0; i < length; i++) {
		
		// Check whether the current character is not a numeric digit (0-9)
		if (input[i] < '0' || input[i] > '9') {
			
			// Count the decimal point if the character is a dot
			if (input[i] == '.') {
				countPoint++;
			} else {
				// Reject the input if it contains an unsupported character
				return false;
			}
		}
	}
	
	// Reject input containing only a decimal point
	if (countPoint == 1 && length == 1) {
	    return false;
	}
	
	// Reject the input if more than one decimal point is present
	if (countPoint > 1) {
		return false;
	} else {
		// Accept the input if it contains only digits and at most one decimal point
		return true;
	}
}

// Function to validate whether the input contains an acceptable name format
bool isName (string name) {
	
	// Initialise the flag to indicate whether at least one letter is present
	bool hasLetter = false;

	// Reject the name if it exceeds the maximum allowed length of 100 characters
	if (name.length() > 100) {
		return false;
	}
	// Check each character in the name
    // Allowed characters: A-Z, blank spaces, hyphens (-), apostrophes ('), and @
	for (int i = 0; i < name.length(); i++) {
		
		// Check whether the character is an uppercase alphabet letter
		if ((name[i] >= 'A') && (name[i] <= 'Z')) {
			hasLetter = true;
			
		// Allow blank spaces, hyphens, apostrophes, and the @ symbol
		} else if ((name[i] == ' ') || (name[i] == '-') || (name[i] == '\'') || (name[i] == '@')) {
			continue;
		
		// Reject the name if it contains an unsupported character
		} else {
			return false;
		}
	}
	
	// Return true only if at least one uppercase letter is present
	return hasLetter;
}

// Function to validate the format of a Malaysian phone number
bool isPhoneNumber (string phoneNumber) {
	
	// Get the total number of characters in the phone number
	int length = phoneNumber.length();
	
	// Validate the phone number length (must contain 10 or 11 digits)
	if ((length >= 10) && (length <= 11)) {
		
		// Check each character after the first two digits
        // Return false if any character is not a numeric digit
		for (int i = 2; i < length; i++) {
			if (phoneNumber[i] >= '0' && phoneNumber[i] <= '9') {
				continue;
			} else {
				return false;
			}
		}
		
		// Check the required length based on the third digit
        // Numbers starting with 011 or 015 must contain 11 digits
		if (phoneNumber[2] == '1' || phoneNumber[2] == '5') {
			if (length != 11) {
				return false;
			}
		} else {
			// Other supported prefixes must contain 10 digits
			if (length != 10) {
				return false;
			}
		}
	} else {
		// Reject the phone number if its length is outside the accepted range
		return false;
	}
	
	// Return true if all format checks are passed
	return true;
}

// Function to determine whether a given year is a leap year
bool isLeapYear (int year) {
	
	// Check whether the year is divisible by 4
	if (year % 4 == 0) {
		
		// Check whether the year is a century year (divisible by 100)
		if (year % 100 == 0) {
			
			// A century year is a leap year only if it is divisible by 400
			if (year % 400 == 0) {
				return true;
			} else {
				// Return false if the century year is not divisible by 400
				return false;
			}
		} else {
			// A non-century year divisible by 4 is a leap year
			return true;
		}
	} else {
		// A year not divisible by 4 is not a leap year
		return false;
	}
}

// Function to extract and process personal information from Malaysian IC number
IC extractICNumber (string ic) {
	
	IC data;
	
	// Store the original IC number
	data.icNumber = ic;
	
	// Determine whether the extracted birth year is a leap year
	bool leapYear;
	
	// Validate IC number length (must contain exactly 12 digits)
	if (ic.length() != 12) {
		
		// Mark the IC number as invalid and return the result immediately
		data.valid = false;
		return data;
	}
	
	// Validate that all characters in the IC number are numeric digits (0â€“9)
	for (int i = 0; i < ic.length(); i++) {
		
		// Reject the IC number if any character is not a digit
		if ((ic[i] < '0') || (ic[i] > '9')) {
			
			// Mark the IC number as invalid and terminate the function
			data.valid = false;
			return data;
		}
	}
	
	// Extract the first two digits of the IC number as the birth year (YY)
	int year = ((ic[0] - 48) * 10) + (ic[1] - 48);
	
	// Determine the century of birth based on the first digit of the IC number
	if ((ic[0] == '0') || (ic[0] == '1')) {
		
		// Assign the 2000s century to the extracted birth year
		year += 2000;
		
	} else {
		
		// Assign the 1900s century to the extracted birth year
		year += 1900;
	}
	
	// Store the extracted birth year in the IC structure
	data.year = year;
	
	// Extract the birth month from the 3rd and 4th digits of the IC number
	int month = ((ic[2] - 48) * 10) + (ic[3] - 48);
	
	// Validate the birth month (must be between 1 and 12)
	if ((month < 1) || (month > 12)) {
		
		// Mark the IC number as invalid and terminate the function
		data.valid = false;
		return data;
	}
	
	// Store the validated birth month in the IC structure
	data.month = month;
	
	// Store the number of days in each month for leap and non-leap years
	// Row 0 represents a non-leap year; Row 1 represents a leap year
	int monthDay[2][12] = {
		// Days in each month for a non-leap year
		{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
		
		// Days in each month for a leap year
		{31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
	};
	
	// Extract the birth day from the 5th and 6th digits of the IC number
	int day = ((ic[4] - 48) * 10) + (ic[5] - 48);
	
	// Determine whether the extracted birth year is a leap year
	leapYear = isLeapYear(year);
	
	// Validate the birth day based on the number of days in the selected month
	if ((day < 1) || (day > monthDay[leapYear][month - 1])) {
		
		// Mark the IC number as invalid and terminate the function
		data.valid = false;
		return data;
	}
	
	// Store the validated birth day in the IC structure
	data.day = day;
	
	// Extract the birthplace code from the 7th and 8th digits of the IC number
	string codeState = ic.substr(6, 2);
	
	// Declare variables for state and country code identification
	string state;
	
	// Store the number of entries in the respective code lists
	int size;
	int stateListSize;
	int countryListSize;
	
	// Initialise the search flag to indicate that no matching code has been found
	bool found = false;
	
	// State Code Lookup Table
	// Stores Malaysian states and their corresponding IC birthplace codes
	stateCode code[] = {
		{"Johor", {"01", "21", "22", "23", "24"}},
		{"Kedah", {"02", "25", "26", "27"}},
		{"Kelantan", {"03", "28", "29"}},
		{"Melaka", {"04", "30"}},
		{"Negeri Sembilan", {"05", "31", "59"}},
		{"Pahang", {"06", "32", "33"}},
		{"Pulau Pinang", {"07", "34", "35"}},
		{"Perak", {"08", "36", "37", "38", "39"}},
		{"Perlis", {"09", "40"}},
		{"Selangor", {"10", "41", "42", "43", "44"}},
		{"Terengganu", {"11", "45", "46"}},
		{"Sabah", {"12", "47", "48", "49"}},
		{"Sarawak", {"13", "50", "51", "52", "53"}},
		{"Wilayah Persekutuan (Kuala Lumpur)", {"14", "54", "55", "56", "57"}},
		{"Wilayah Persekutuan (Labuan)", {"15", "58"}},
		{"Wilayah Persekutuan (Putrajaya)", {"16"}}
	};
	
	// One-Dimensional Array Declaration for Country Codes
	// Stores IC codes associated with countries outside Malaysia
	string countryCode[] = {
		"60", "61", "62", "63", "64", "65", "66", "67", "68",
		"71", "72", "74", "75", "76", "77", "78", "79",
		"82", "83", "84", "85", "86", "87", "88", "89",
		"90", "91", "92", "93", "98", "99"
	};
	
	// Calculate the total number of state entries in the state code array
	stateListSize = sizeof(code) / sizeof(code[0]);
	
	// Loop through the state code list until a matching code is found
	for (int i = 0; i < stateListSize && !found; i++) {
		
		// Calculate the number of birthplace codes available for the current state
		size = sizeof(code[i].code) / sizeof(code[i].code[0]);
		
		// Compare the extracted IC birthplace code with the current state's codes
		for (int j = 0; j < size; j++) {
			
			// Check whether the extracted code matches a code in the current state
			if (codeState == code[i].code[j]) {
				
				// Store the matched state name
				state = code[i].state;
				
				// Identify the IC holder as Malaysian
				data.isMalaysian = true;
				
				// Set the flag to indicate that a matching state code has been found
				found = true;
				
				// Exit the inner loop because a match has already been found
				break;
			}
		}
	}
	
	// Calculate the total number of entries in the country code array
	countryListSize = sizeof(countryCode) / sizeof (countryCode[0]);
	
	// If no matching state code is found, check whether the code belongs to a foreign country
	// Country code reference based on data from the Jabatan Pendaftaran Negara (JPN)
	for (int i = 0; i < countryListSize && !found; i++) {
		
		// Compare the extracted IC birthplace code with each country code
		if (codeState == countryCode[i]) {
			
			// Identify the birthplace as a foreign country
			state = "Foreign Country";
			
			// Identify the IC holder as non-Malaysian
			data.isMalaysian = false;
			
			// Set the flag to indicate that a matching country code has been found
			found = true;
			
			// Exit the loop because a matching code has been found
			break;
		}
	}
	
	// Store the identified state or birthplace if a matching code is found
	if (found) {
		data.birthState = state;
	} else {
		// Mark the IC number as invalid if no matching state or country code is found
		data.valid = false;
		
		// Terminate the function and return the invalid IC data
		return data;
	}
	
	// Extract the gender code from the last digit of the IC number
	// Convert the character digit into its corresponding integer value
	int genderCode = ic[11] - 48;
	
	// Determine the gender based on the last digit of the IC number
	// An even last digit represents female, while an odd last digit represents male
	if (genderCode % 2 == 0) {
		data.gender = "Female";
	} else {
		data.gender = "Male";
	}
	
	// Mark the IC number as valid after all validation checks are completed
	data.valid = true;
	
	// Return the extracted and validated IC information
	return data;
}

// Function to validate Yes/No confirmation input
// Accepts: "yes", "no", "y", or "n" (case-insensitive)
// wantAnswer = true  : Check whether the user answered Yes
// wantAnswer = false : Check whether the input is in a valid Yes/No format
bool isConfirmed (string confirmation, bool wantAnswer) {
	
	// Convert the user's input into lowercase for case-insensitive comparison
	confirmation = toLowercase(confirmation);
	
	// Check whether the input is a valid Yes response
	if ((confirmation == "yes") || (confirmation == "y"))
		return true;
	
	// If only a Yes response is required, reject all other inputs
	if (wantAnswer)
		return false;
	
	// Accept No responses when checking the general Yes/No format
	if ((confirmation == "no") || (confirmation == "n"))
		return true;
	
	// Return false if the input does not match any accepted response
	return false;
}

// Function to confirm user input and validate Yes/No response
bool confirmation(string category, string input) {
	bool invalidInput = false;
	string confirm;
	int count = 0;
	do {
		// Display an error message if the previous input was invalid
		if (invalidInput) {
			
			// Clear previous output to keep the console interface organised
			if (count > 1) {
				clearPreviousLine(3);
			} else {
				clearPreviousLine(2);
			}
			cout << RED "Invalid input, please insert the correct input: " BOLD "Yes/No\n" RESET;
		}
		
		// Display the information that requires user confirmation
		cout << "Are you sure your " << category << " is " UNDERLINE << input << RESET "?\n";
		
		// Get confirmation response from the user
		getline(cin, confirm);
		
		invalidInput = true;
		count++;
		
		// Repeat until the user enters a recognised Yes/No response
	} while (!isConfirmed(confirm));
	
	// Return the confirmation result (true for Yes, false for No)
	return isConfirmed(confirm, true);
}

// Function to display the vehicle category menu, validate the user's selection,
// and return the selected vehicle category.
string vehiclePick () {
	// Declare local variables
	int count = 0;
	bool invalidInput = false;
	string category;
	TEMP temp;
	
	// Clear the console and display the vehicle category menu
	clear();
	displayMainTitle();
	displayVehicleCategory();
	
	cout << "\n\n--------------------------------------------------------------------------------\n\n";
	
	// Repeat input process until the user enters a valid option (0-7)
	do {
		// Clear the previous input line when retrying
		if (count > 0) {
			clearPreviousLine();
		}
		
		 // Display an error message after the first invalid attempt
		if (count == 1) {
			cout << RED "Invalid input, please insert the correct format: "
					BOLD "0 - 7 only\n" RESET;
		}
		
		// Prompt the user to select a vehicle category
		cout << "Select vehicle category (0-7): ";
		getline(cin, temp.strInput);
		
		// Check whether the input contains a valid integer
		invalidInput = !isInt(temp.strInput);
		
		// Convert the input string into an integer if it is valid
		if (isInt(temp.strInput)) {
			temp.intInput = stringToInt(temp.strInput);
			
			// Check whether the selected option is within the permitted range
			if (temp.intInput < 0 || temp.intInput > 7) {
				invalidInput = true;
			}
		}
		
		// Increment the counter to track the number of input attempts
		count++;
		
	} while (invalidInput);
	
	// Assign the corresponding vehicle category based on the selected option
	switch (temp.intInput) {
		case 1:
			category = HATCHBACK;
			break;
			
		case 2:
			category = SEDAN;
			break;
			
		case 3:
			category = SUV;
			break;
			
		case 4:
			category = MPV;
			break;
			
		case 5:
			category = PREMIUM_MPV;
			break;
			
		case 6:
			category = PICKUP;
			break;
			
		case 7:
			category = VAN;
			break;
			
		default:
			// Option 0 represents all available vehicle categories
			category = "All";
			break;
	}
	
	// Return the selected vehicle category
	return category;
}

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

// Function to determine the minimum and maximum seat capacity and rental rates
// based on the selected vehicle category and driving licence class
void findMinMax (string category, string licenseClass, string &status,
				 int &minSeat, int &maxSeat,
				 double &minHourlyRate, double &maxHourlyRate,
				 double &minDailyRate, double &maxDailyRate) {
	
	int statusAvailable = 0;
	
	// Reset all minimum and maximum values before calculating new limits
    minSeat = 0;
    maxSeat = 0;

    minHourlyRate = 0;
    maxHourlyRate = 0;

    minDailyRate = 0;
    maxDailyRate = 0;

    // Set the default vehicle availability status
    status = "Unavailable";
	
	// Search through all available car models
	for (int i = 0; i < 35; i++) {
		
		// Check whether the current car belongs to the selected category
		if (cars[i].category == category || category == "All") {
			
			// Skip manual transmission vehicles if the user holds a Class DA driving licence
			if (licenseClass == "DA" && cars[i].transmission == "Manual") {
				continue;
			} else {
				// Determine the minimum passenger capacity
				if ((minSeat > cars[i].passenger) || (minSeat == 0)) {
					minSeat = cars[i].passenger;
				}
				
				// Determine the maximum passenger capacity
				if (maxSeat < cars[i].passenger) {
					maxSeat = cars[i].passenger;
				}
				
				// Determine the minimum hourly and corresponding daily rental rates
				if ((minHourlyRate > cars[i].hourlyRate) || (minHourlyRate == 0)) {
					minHourlyRate = cars[i].hourlyRate;
					minDailyRate = cars[i].dailyRate;
				}
				
				// Determine the maximum hourly and corresponding daily rental rates
				if (maxHourlyRate < cars[i].hourlyRate) {
					maxHourlyRate = cars[i].hourlyRate;
					maxDailyRate = cars[i].dailyRate;
				}
				
				// Count the number of available car models
				if (cars[i].status == "Available")
					statusAvailable++;
			}
		}
	}
	
	// Update the vehicle status if at least one matching car model is available
	if (statusAvailable > 0) {
		status = "Available";
	}
}

// Function to reset all members of the TEMP structure to their default values
void resetTemp (TEMP &temp) {
	temp.strInput = "";			// Reset string input to empty
	temp.intInput = 0;			// Reset integer input to 0
	temp.doubleInput = 0.0;		// Reset double input to 0.0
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

// Function to sort the filtered car model IDs based on their rental rates.
// Sorting can be performed in ascending or descending order.
// rentalType determines which rate is used:
// 1 = Hourly rate, 2 = Daily rate.
// The function sorts the IDs stored in filterId without changing the original cars array.
void sort (int (&filterId)[35], bool ascending, int rentalType) {
	int temp;
	bool swapped = false;
	int count = 0;
	
	// Count the number of valid vehicle IDs in the filtered array
    // Stop counting when an empty element (0) is encountered
	for (int i = 0; i < 35; i++) {
		if (filterId[i] != 0) {
			count++;
		} else {
			break;
		}
	}
	
	// Create a temporary array to store the valid filtered vehicle IDs
	int tempList[count];
	
	// Copy the valid vehicle IDs into the temporary array
	for (int i = 0; i < count; i++) {
		tempList[i] = filterId[i];
	}
	
	// Determine the number of elements in the temporary array
	int listLength = sizeof(tempList) / sizeof(tempList[0]);
	
	// Sort the vehicle IDs using the Bubble Sort algorithm
	for (int i = 0; i < count - 1; i++) {
		// Reset the swap indicator at the beginning of each pass
		swapped = false;
		
		// Compare adjacent vehicle IDs and move them into the correct order
		for (int j = 0; j < count - i - 1; j++) {
			
			// Check whether the sorting order is ascending
			if (ascending) {
				
				// Sort according to hourly rental rates
				if (rentalType == 1) {
					
					// Swap vehicle IDs if the current hourly rate is higher
					if (cars[tempList[j] - 1].hourlyRate >
						cars[tempList[j + 1] - 1].hourlyRate) {
						
						temp = tempList[j];
						tempList[j] = tempList[j + 1];
						tempList[j + 1] = temp;
						
						// Indicate that a swap has occurred
						swapped = true;
					}
				
				// Sort according to daily rental rates
				} else {
					
					// Swap vehicle IDs if the current daily rate is higher
					if (cars[tempList[j] - 1].dailyRate >
						cars[tempList[j + 1] - 1].dailyRate) {
						
						temp = tempList[j];
						tempList[j] = tempList[j + 1];
						tempList[j + 1] = temp;
						
						// Indicate that a swap has occurred
						swapped = true;
					}
				}
			
			// Perform sorting in descending order
			} else {
				
				// Sort according to hourly rental rates
				if (rentalType == 1) {
					
					// Swap vehicle IDs if the current hourly rate is lower
					if (cars[tempList[j] - 1].hourlyRate <
						cars[tempList[j + 1] - 1].hourlyRate) {
						
						temp = tempList[j];
						tempList[j] = tempList[j + 1];
						tempList[j + 1] = temp;
						
						// Indicate that a swap has occurred
						swapped = true;
					}
				
				// Sort according to daily rental rates
				} else {
					if (cars[tempList[j] - 1].dailyRate <
						cars[tempList[j + 1] - 1].dailyRate) {
						
						temp = tempList[j];
						tempList[j] = tempList[j + 1];
						tempList[j + 1] = temp;
						
						// Indicate that a swap has occurred
						swapped = true;
					}
				}
			}
		}
		
		// Stop sorting early if no swaps occurred during the current pass
		if (!swapped) {
			break;
		}
	}
	
	// Copy the sorted vehicle IDs back into the original filtered array
	for (int i = 0; i < count; i++) {
		filterId[i] = tempList[i];
	}
}

// Function to display available vehicles based on rental requirements and return the selected car ID
int selectVehicle(int rentalType, string licenseClass, string category,
					int minSeat, int maxSeat,
					double minBudget, double maxBudget) {
	
	// Declare and initialise variables for vehicle selection and input validation
	int count = 1;
	TEMP temp;
	bool invalidInput = false;
	bool carUnavailable = false;
	bool changedBudget = false;
	int repeat = 0;
	
	// Declare an array to store the IDs of vehicles that match the selected filters
	int filterId[35] = {};
	int filterSize = 0;
	
	// Set the output format to display rental rates with two decimal places
	cout << fixed << setprecision(2);
	
	// Adjust the minimum passenger capacity for specific vehicle configurations
	if (minSeat == 6 || minSeat == 9 || minSeat == 11 || minSeat == 13) {
		minSeat++;
	} else if (minSeat == 8) {
		minSeat += 2;
	}
	
	// Adjust the maximum passenger capacity for specific vehicle configurations
	if (maxSeat == 6 || maxSeat == 9 || maxSeat == 11 || maxSeat == 13) {
		maxSeat++;
	} else if (maxSeat == 8) {
		minSeat += 2;
	}
	
	// Repeat the filtering process until at least one matching car model is found
	do {
		filterSize = 0;
		
		// Expand the minimum and maximum budget by RM10 if no matching vehicles were found previously
		if (repeat > 0) {
			minBudget -= 2;
			maxBudget += 2;
			changedBudget = true;
		}
		
		// Search through all available car models and filter them based on rental requirements
		for (int i = 0; i < 35; i++) {
			
			// Check the vehicle's passenger capacity and hourly rental rate for hourly rentals
			if (rentalType == 1) {
				if (cars[i].passenger >= minSeat && cars[i].passenger <= maxSeat &&
					cars[i].hourlyRate >= minBudget && cars[i].hourlyRate <= maxBudget) {
						
					// Check driving licence eligibility and selected vehicle category
					if ((licenseClass == "D" || cars[i].transmission != "Manual") &&
						 (toLowercase(category) == toLowercase(cars[i].category) || category == "All")) {
						
						// Store the ID of the vehicle that meets all selected requirements
						filterId[filterSize] = cars[i].id;
						filterSize++;
					}
				}
			
			// Check the vehicle's passenger capacity and daily rental rate for daily rentals
			} else {
				if (cars[i].passenger >= minSeat && cars[i].passenger <= maxSeat &&
					cars[i].dailyRate >= minBudget && cars[i].dailyRate <= maxBudget) {
					
					// Check driving licence eligibility and selected vehicle category
					if ((licenseClass == "D" || cars[i].transmission != "Manual") &&
						 (toLowercase(category) == toLowercase(cars[i].category) || category == "All")) {
						
						// Store the ID of the vehicle that meets all selected requirements
						filterId[filterSize] = cars[i].id;
						filterSize++;
					}
				}
			}
		}
		
		// Increment the retry counter before expanding the budget in the next iteration
		repeat++;
		
	} while (filterSize == 0);
	
	// Sort the filtered vehicle IDs according to the selected rental rate
	sort(filterId, true, rentalType);
	
	// Display the top border of the vehicle selection table
	cout << "+----+--------------------------------+-------+---------+--------------+";
	if (rentalType == 1)
		cout << "------------------+";
	else
		cout << "-----------------+";
	cout << "---------------+" << endl;
	
	// Display the vehicle table headings
	cout << "| No | Vehicle Model                  | Seats | Luggage | Transmission |";
	if (rentalType == 1)
		cout << " Hourly Rate (RM) |";
	else
		cout << " Daily Rate (RM) |";
	cout << " Status        |" << endl;
	
	// Display the separator below the table headings
	cout << "+----+--------------------------------+-------+---------+--------------+";
	if (rentalType == 1)
		cout << "------------------+";
	else
		cout << "-----------------+";
	cout << "---------------+" << endl;
	
	// Display all filtered vehicles with their specifications and rental rates
	for (int i = 0; i < filterSize; i++) {
		
		// Display the vehicle's selection number
		cout << "| " << right << setw(2) << count << " |";
		
		// Display the vehicle model name
		cout << " " << left << setw(30) << cars[filterId[i] - 1].name << " |";
		
		// Display the passenger capacity
		cout << "   " << left << setw(2) << cars[filterId[i] - 1].passenger << "  |";
		
		// Display the luggage capacity
		cout << "    " << cars[filterId[i] - 1].luggage << "    |";
		
		// Display the vehicle transmission type
		cout << " " << left << setw(12) << cars[filterId[i] - 1].transmission << " |";
		
		// Display the corresponding hourly or daily rental rate
		if (rentalType == 1)
			cout << " " << right << setw(16) << cars[filterId[i] - 1].hourlyRate << " |";
		else
			cout << " " << right << setw(15) << cars[filterId[i] - 1].dailyRate << " |";
		
		// Display the vehicle's current availability status
		cout << " " << left << setw(13) <<cars[filterId[i] - 1].status << " |" << endl;
		
		// Increment the vehicle selection number
		count++;
	}
	
	// Display the bottom border of the vehicle selection table
	cout << "+----+--------------------------------+-------+---------+--------------+";
	if (rentalType == 1)
		cout << "------------------+";
	else
		cout << "-----------------+";
	cout << "---------------+" << endl;

	repeat = 0;
	
	// Repeat the input process until a valid vehicle number is entered
	do {
		
		// Clear the previous input or error message when necessary
		if (invalidInput && repeat > 1)
			clearPreviousLine(2);
		else if (invalidInput)
			clearPreviousLine();
		
		// Display an error message if the previous input was invalid
		if (invalidInput && carUnavailable) {
			cout << RED "Invalid input, vehicle are not available" RESET;
		} else if (invalidInput) {
			cout << RED "Invalid input, please insert the correct format: 1 - "
				 << count - 1 << RESET;
		} else if (changedBudget) {
			cout << "\nNo matching vehicles found. Adjusting budget limit.";
		}
		
		// Prompt the user to select a vehicle from the displayed table
		cout << endl << "Enter your vehicle number (1 - " << count - 1 << "): ";
		getline(cin, temp.strInput);
		
		// Validate the input to ensure it contains only integer digits
		if (isInt(temp.strInput)) {
			
			// Convert the entered vehicle number from string to integer
			temp.intInput = stringToInt(temp.strInput);
			
			// Check whether the selected number is within the available selection range
			if (temp.intInput < 1 || temp.intInput > count - 1) {
				invalidInput = true;
			} else {
				if (cars[filterId[temp.intInput - 1] - 1].status == "Available") {
					invalidInput = false;
					carUnavailable = false;
				}
				else {
					invalidInput = true;
					carUnavailable = true;
				}
			}
			
		} else {
			// Reject the input if it contains non-numeric characters
			invalidInput = true;
		}
		
		// Increment the input attempt counter
		repeat++;
	} while (invalidInput);
	
	// Return the original car ID corresponding to the selected vehicle number
	return filterId[temp.intInput - 1];
}

// Function to save all car information from the cars array into the cars.txt file
void saveCars() {
    
    // Open the car information file for writing
	ofstream file("data/cars.txt");
	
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
	ifstream file ("data/cars.txt");
	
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
			getline(ss, status)) {
				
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
	ofstream file("data/vehicles.txt");
	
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
	ifstream file ("data/vehicles.txt");
	
	// Check whether the file exists and can be opened
	if (!file.is_open()) {
		saveVehicles();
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
			getline(ss, status)) {
				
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

// Function to save all promotion records from
// the promotions array into the promotions.txt file
void savePromotions() {
	ofstream file("data/promotions.txt");
	
	// Check whether the file can be opened for writing
	if (!file.is_open()) {
		cout << "Unable to save promotion information";
		return;
	}
	
	// Set discount rates and minimum spending amounts to display two decimal places
	file << fixed << setprecision(2);
	
	// Write all 4 promotion records into the file
	for (int i = 0; i < 4; i++) {
		
		// Save each promotion's information using the '|' delimiter
		file << promotions[i].id << "|"
			 << promotions[i].code << "|"
			 << promotions[i].description << "|"
			 << promotions[i].discountRate << "|"
			 << promotions[i].minSpending << "|"
			 << promotions[i].minRentalDays << "|"
			 << promotions[i].maxDiscount << "|"
			 << promotions[i].status << endl;
	}
	
	// Close the file after saving all promotion records
	file.close();
}

// Function to load promotion records from
// the promotions.txt file into the promotions array
void loadPromotions() {
	ifstream file ("data/promotions.txt");
	
	// Check whether the file exists and can be opened
	if (!file.is_open()) {
		savePromotions();
		return;
	}
	
	string line;
	int i = 0;
	
	// Read the file line by line until all 4 promotion records have been loaded
	while(getline(file, line) && i < 100) {
		
		// Create a stringstream to separate the promotion information
		stringstream ss(line);
		
		// Declare temporary strings to store the promotion information
		string id;
		string code;
		string description;
		string discountRate;
		string minSpending;
		string minRentalDays;
		string maxDiscount;
		string status;
		
		// Extract each field from the line using the '|' delimiter
		if (getline(ss, id, '|') &&
			getline(ss, code, '|') &&
			getline(ss, description, '|') &&
			getline(ss, discountRate, '|') &&
			getline(ss, minSpending, '|') &&
			getline(ss, minRentalDays, '|') &&
			getline(ss, maxDiscount, '|') &&
			getline(ss, status)) {
				
				// Convert and assign the extracted information to the promotions array
				promotions[i].id = stringToInt(id);
				promotions[i].code = code;
				promotions[i].description = description;
				promotions[i].discountRate = stringToDouble(discountRate);
				promotions[i].minSpending = stringToDouble(minSpending);
				promotions[i].minRentalDays = stringToInt(minRentalDays);
				promotions[i].maxDiscount = stringToInt(maxDiscount);
				promotions[i].status = status;
				
				// Move to the next promotion record
				i++;
			}
	}
	
	// Close the promotion information file after loading is completed
	file.close();
}
