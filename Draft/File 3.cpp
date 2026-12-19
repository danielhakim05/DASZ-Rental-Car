#include <iostream>
#include <iomanip>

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

int main () {
	//int id[35] = {6, 11, 9, 1, 5, 3, 7};
	int id[35] = {6, 7, 8, 9, 10, 11};
	sort(id, true, 1);
	int count = 0;
	for (int i = 0; i < 35; i++) {
		if (id[i] != 0) {
			count++;
		} else {
			break;
		}
	}
	
	cout << fixed << setprecision(2);
	for (int i = 0; i < count; i++) {
		cout << "ID: " << id[i] - 1
             << " | Model: " << cars[id[i] - 1].name
             << " | Hourly Rate: \tRM "
             << cars[id[i] - 1].hourlyRate << endl;
	}
	return 0;
}

