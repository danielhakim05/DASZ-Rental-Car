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
	{1, "Perodua Axia", "Hatchback", "Automatic", 5, 2, "Petrol", 130.00, 16.25}, 				// 1
	{2, "Perodua Bezza", "Sedan", "Automatic", 5, 3, "Petrol", 160.00, 20.00},					// 2
	{3, "Proton Saga", "Sedan", "Automatic", 5, 3, "Petrol", 160.00, 20.00},					// 3
	{4, "Proton Saga 1.3 Standard MT", "Sedan", "Manual", 5, 4, "Petrol", 150.00, 18.75},		// 31 1
	{5, "Perodua Myvi", "Hatchback", "Automatic", 5, 2, "Petrol", 180.00, 22.50},				// 4
	{6, "Proton Persona", "Sedan", "Automatic", 5, 3, "Petrol", 180.00, 22.50},					// 5
	{7, "Proton Iriz", "Hatchback", "Automatic", 5, 2, "Petrol", 90.00, 11.25},					// 6
	{8, "Toyota Vios", "Sedan", "Automatic", 5, 3, "Petrol", 350.00, 43.75},					// 7
	{9, "Honda City", "Sedan", "Automatic", 5, 3, "Petrol", 350.00, 43.75},						// 8
	{10, "Honda Civic", "Sedan", "Automatic", 5, 3, "Petrol", 450.00, 56.25},					// 9
	{11, "Proton S70", "Sedan", "Automatic", 5, 4, "Petrol", 450.00, 56.25},					// 10
	{12, "Toyota Camry", "Sedan", "Automatic", 5, 3, "Petrol", 600.00, 75.00},					// 11
	{13, "Nissan Almera", "Sedan", "Automatic", 5, 3, "Petrol", 200.00, 25.00},					// 12
	{14, "Honda Accord", "Sedan", "Automatic", 5, 4, "Petrol", 400.00, 50.00},					// 13
	{15, "Mercedes-Benz E-Class", "Luxury Sedan", "Automatic", 5, 4, "Petrol", 950.00, 118.75},	// 14
	{16, "Perodua Ativa", "SUV", "Automatic", 5, 2, "Petrol", 350.00, 43.75}, 					// 15
	{17, "Perodua Aruz", "SUV", "Automatic", 7, 2, "Petrol", 350.00, 43.75}, 					// 16
	{18, "Proton X50", "SUV", "Automatic", 5, 3, "Petrol", 450.00, 56.25},						// 17
	{19, "Proton X70", "SUV", "Automatic", 5, 4, "Petrol", 500.00, 62.50}, 						// 18
	{20, "Proton X90", "SUV", "Automatic", 7, 2, "Petrol", 600.00, 75.00},						// 19
	{21, "Honda CR-V", "SUV", "Automatic", 5, 4, "Petrol", 600.00, 75.00},						// 20
	{22, "Honda HR-V", "SUV", "Automatic", 5, 3, "Petrol", 450.00, 56.25},						// 21
	{23, "Toyota Corolla Cross", "SUV", "Automatic", 5, 3, "Petrol", 300.00, 37.50},			// 22
	{24, "Toyota Fortuner", "SUV", "Automatic", 7, 3, "Petrol", 700.00, 87.50},					// 23
	{25, "Toyota Hilux", "Pickup / 4WD", "Automatic", 5, 5, "Diesel", 480.00, 60.00},			// 24
	{26, "Toyota Hilux", "Pickup / 4WD", "Manual", 5, 5, "Diesel", 450.00, 56.25},				// 32 2
	{27, "Perodua Alza", "MPV", "Automatic", 7, 1, "Petrol", 220.00, 27.50},					// 25
	{28, "Toyota Innova", "MPV", "Automatic", 7, 2, "Petrol", 500.00, 62.50},					// 26
	{29, "Hyundai Starex", "MPV", "Automatic", 10, 5, "Diesel", 600.00, 75.00},					// 27
	{30, "Hyundai Staria", "MPV", "Automatic", 10, 5, "Diesel", 800.00, 100.00},				// 28
	{31, "Toyota Alphard", "Premium MPV", "Automatic", 7, 4, "Petrol", 1000.00, 125.00},		// 29
	{32, "Toyota Vellfire", "Premium MPV", "Automatic", 7, 4, "Petrol", 1000.00, 125.00},		// 30
	{33, "Kia Pregio", "Van", "Manual", 12, 2, "Diesel", 250.00, 31.25},						// 33 3
	{34, "Toyota Hiace", "Van", "Manual", 10, 3, "Diesel", 450.00, 56.25},						// 34 4
	{35, "Nissan Urvan", "Van", "Manual", 14, 2, "Diesel", 550.00, 68.75}						// 35 5
};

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

void selectVehicle(int rentalType, string licenseClass, string category,
					int minSeat, int maxSeat,
					double minBudget, double maxBudget) {
	int count = 1;
	
	int filterId[35] = {};
	int filterSize = 0;
	
	cout << fixed << setprecision(2);
	
	if (minSeat == maxSeat) {
		if (minSeat == 6 || minSeat == 9 || minSeat == 11 || minSeat == 13) {
			minSeat++;
			maxSeat++;
		}
		else if (minSeat == 8) {
			minSeat += 2;
			maxSeat += 2;
		}
	}
	
	for (int i = 0; i < 35; i++) {
		if (rentalType == 1) {
			if (cars[i].passenger >= minSeat && cars[i].passenger <= maxSeat &&
				cars[i].hourlyRate >= minBudget && cars[i].hourlyRate <= maxBudget) {
				if ((licenseClass == "D" || cars[i].transmission != "Manual") &&
					 (category == cars[i].category || category == "All")) {
					filterId[filterSize] = cars[i].id;
					filterSize++;
				}
			}
		} else {
			if (cars[i].passenger >= minSeat && cars[i].passenger <= maxSeat &&
				cars[i].dailyRate >= minBudget && cars[i].dailyRate <= maxBudget) {
				if ((licenseClass == "D" || cars[i].transmission != "Manual") &&
					 (category == cars[i].category || category == "All")) {
					filterId[filterSize] = cars[i].id;
					filterSize++;
				}
			}
		}
	}
	
	sort(filterId, true, rentalType);
	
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
	
	for (int i = 0; i < filterSize; i++) {
		cout << "| " << right << setw(2) << count << " |";
		cout << " " << left << setw(30) << cars[filterId[i] - 1].name << " |";
		cout << "   " << left << setw(2) << cars[filterId[i] - 1].passenger << "  |";
		cout << "    " << cars[filterId[i] - 1].luggage << "    |";
		cout << " " << left << setw(12) << cars[filterId[i] - 1].transmission << " |";
		if (rentalType == 1)
			cout << " " << right << setw(16) << cars[filterId[i] - 1].hourlyRate << " |" << endl;
		else
			cout << " " << right << setw(15) << cars[filterId[i] - 1].dailyRate << " |" << endl;
		count++;
	}
	
	cout << "+----+--------------------------------+-------+---------+--------------+";
	if (rentalType == 1)
		cout << "------------------+" << endl;
	else
		cout << "-----------------+" << endl;
}

int main () {
	selectVehicle(2, "D", "All", 5, 5, 100, 500);
	return 0;
}
