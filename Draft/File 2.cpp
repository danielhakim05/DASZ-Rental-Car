#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>

using namespace std;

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
};

// Create an array of structure for cars
Car cars[35] = {
	{0, "Perodua Axia", "Hatchback", "Automatic", 5, 2, "Petrol", 130.00, 16.25}, 				// 1
	{1, "Perodua Bezza", "Sedan", "Automatic", 5, 3, "Petrol", 160.00, 20.00},					// 2
	{2, "Proton Saga", "Sedan", "Automatic", 5, 3, "Petrol", 160.00, 20.00},					// 3
	{3, "Proton Saga 1.3 Standard MT", "Sedan", "Manual", 5, 4, "Petrol", 150.00, 18.75},		// 31 1
	{4, "Perodua Myvi", "Hatchback", "Automatic", 5, 2, "Petrol", 180.00, 22.50},				// 4
	{5, "Proton Persona", "Sedan", "Automatic", 5, 3, "Petrol", 180.00, 22.50},					// 5
	{6, "Proton Iriz", "Hatchback", "Automatic", 5, 2, "Petrol", 90.00, 11.25},					// 6
	{7, "Toyota Vios", "Sedan", "Automatic", 5, 3, "Petrol", 350.00, 43.75},					// 7
	{8, "Honda City", "Sedan", "Automatic", 5, 3, "Petrol", 350.00, 43.75},						// 8
	{9, "Honda Civic", "Sedan", "Automatic", 5, 3, "Petrol", 450.00, 56.25},					// 9
	{10, "Proton S70", "Sedan", "Automatic", 5, 4, "Petrol", 450.00, 56.25},					// 10
	{11, "Toyota Camry", "Sedan", "Automatic", 5, 3, "Petrol", 600.00, 75.00},					// 11
	{12, "Nissan Almera", "Sedan", "Automatic", 5, 3, "Petrol", 200.00, 25.00},					// 12
	{13, "Honda Accord", "Sedan", "Automatic", 5, 4, "Petrol", 400.00, 50.00},					// 13
	{14, "Mercedes-Benz E-Class", "Luxury Sedan", "Automatic", 5, 4, "Petrol", 950.00, 118.75},	// 14
	{15, "Perodua Ativa", "SUV", "Automatic", 5, 2, "Petrol", 350.00, 43.75}, 					// 15
	{16, "Perodua Aruz", "SUV", "Automatic", 7, 2, "Petrol", 350.00, 43.75}, 					// 16
	{17, "Proton X50", "SUV", "Automatic", 5, 3, "Petrol", 450.00, 56.25},						// 17
	{18, "Proton X70", "SUV", "Automatic", 5, 4, "Petrol", 500.00, 62.50}, 						// 18
	{19, "Proton X90", "SUV", "Automatic", 7, 2, "Petrol", 600.00, 75.00},						// 19
	{20, "Honda CR-V", "SUV", "Automatic", 5, 4, "Petrol", 600.00, 75.00},						// 20
	{21, "Honda HR-V", "SUV", "Automatic", 5, 3, "Petrol", 450.00, 56.25},						// 21
	{22, "Toyota Corolla Cross", "SUV", "Automatic", 5, 3, "Petrol", 300.00, 37.50},			// 22
	{23, "Toyota Fortuner", "SUV", "Automatic", 7, 3, "Petrol", 700.00, 87.50},					// 23
	{24, "Toyota Hilux", "Pickup / 4WD", "Automatic", 5, 5, "Diesel", 480.00, 60.00},			// 24
	{25, "Toyota Hilux", "Pickup / 4WD", "Manual", 5, 5, "Diesel", 450.00, 56.25},				// 32 2
	{26, "Perodua Alza", "MPV", "Automatic", 7, 1, "Petrol", 220.00, 27.50},					// 25
	{27, "Toyota Innova", "MPV", "Automatic", 7, 2, "Petrol", 500.00, 62.50},					// 26
	{28, "Hyundai Starex", "MPV", "Automatic", 10, 5, "Diesel", 600.00, 75.00},					// 27
	{29, "Hyundai Staria", "MPV", "Automatic", 10, 5, "Diesel", 800.00, 100.00},				// 28
	{30, "Toyota Alphard", "Premium MPV", "Automatic", 7, 4, "Petrol", 1000.00, 125.00},		// 29
	{31, "Toyota Vellfire", "Premium MPV", "Automatic", 7, 4, "Petrol", 1000.00, 125.00},		// 30
	{32, "Kia Pregio", "Van", "Manual", 12, 2, "Diesel", 250.00, 31.25},						// 33 3
	{33, "Toyota Hiace", "Van", "Manual", 10, 3, "Diesel", 450.00, 56.25},						// 34 4
	{34, "Nissan Urvan", "Van", "Manual", 14, 2, "Diesel", 550.00, 68.75}						// 35 5
};

void displayVehicle(int rentalType, string licenseClass,
					int minSeat, int maxSeat,
					double minBudget, double maxBudget) {
	int count = 1;
	int seat;
	cout << fixed << setprecision(2);
	
	if (minSeat == maxSeat) {
		seat = minSeat;
		if (seat == 6 || seat == 9 || seat == 11 || seat == 13)
			seat++;
		else if (seat == 8)
			seat += 2;
	}
	/*
	Condition:
	1. License Class (If DA, Auto Only, D, Both Auto Manual)
	2. Seat:
		Available seat: 5, 7, 10, 12, 14: if seat == 6 -> 7, seat == 8, 9 -> 10, seat == 11 -> 12, seat == 13 -> 14
	3. 
	
	*/
	
	cout << "+----+--------------------------------+-------+---------+--------------+";
	if (rentalType == 1)
		cout << "------------------+" << endl;
	else
		cout << "-----------------+" << endl;
	
	cout << "| No | Vehicle Model                  | Seats | Luggage | Transmission |";
	if (rentalType == 1)
		cout << " Hourly Rate (RM) |" << endl;
	else
		cout << " Daily Rate (RM) |" << endl;
	
	cout << "+----+--------------------------------+-------+---------+--------------+";
	if (rentalType == 1)
		cout << "------------------+" << endl;
	else
		cout << "-----------------+" << endl;
	
	for (int i = 0; i < 35; i++) {
		cout << "| " << right << setw(2) << count << " |";
		cout << " " << left << setw(30) << cars[i].name << " |";
		cout << "   " << left << setw(2) << cars[i].passenger << "  |";
		cout << "    " << cars[i].luggage << "    |";
		cout << " " << left << setw(12) << cars[i].transmission << " |";
		if (rentalType == 1)
			cout << " " << right << setw(16) << cars[i].hourlyRate << " |" << endl;
		else
			cout << " " << right << setw(15) << cars[i].dailyRate << " |" << endl;
		count++;
	}
	
	cout << "+----+--------------------------------+-------+---------+--------------+";
	if (rentalType == 1)
		cout << "------------------+" << endl;
	else
		cout << "-----------------+" << endl;
}

int main () {
	displayVehicle(1, "DA", 5, 5, 12, 12);
	
		
	return 0;
}

