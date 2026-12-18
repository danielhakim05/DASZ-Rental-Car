#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>


using namespace std;

#define RESET "\e[0m"

// Color code
#define RED "\e[0;31m"
#define BLUE "\e[0;34m"

// Format code
#define BOLD "\e[1m"
#define UNDERLINE "\e[4m"


// Function to clear terminal
void clear () {
	system("cls");
}

// Function to transform string all uppercase.
string toUppercase (string text) {
	for (int i = 0; i < text.length(); i++) {
		// Change character if the ascii code is between a and z.
		// Example: a = 97
		// 97 - 32 = 65
		// 65 = A
		if (text[i] >= 'a' && text[i] <= 'z') {
			text[i] = text[i] - 32;
		}
	}
	return text;
}

string toLowercase (string text) {
	for (int i = 0; i < text.length(); i++) {
		// Change character if the ascii code is between A and Z.
		// Example: A = 65
		// 65 + 32 = 97
		// 97 = a
		if (text[i] >= 'A' && text[i] <= 'Z') {
			text[i] = text[i] + 32;
		}
	}
	return text;
}

// Function to delete last line
void clearPreviousLine(int loop = 1) {
	for (int i = 0; i < loop; i++) {
		cout << "\033[1A"; // Moves the terminal cursor up one line without changing the column position.
    	cout << "\033[2K"; // Clears the entire current line in a terminal without moving the cursor.
	}
}

// Function to check whether it's a name
bool isName (string name) {
	bool hasLetter = false;
	
	if (name.length() > 100) {
		return false;
	}
	// Check every character in name
	// Only thing allowed: A-Z, blankspace, -, ', and @
	for (int i = 0; i < name.length(); i++) {
		if ((name[i] >= 'A') && (name[i] <= 'Z')) {
			hasLetter = true;
		} else if ((name[i] == ' ') || (name[i] == '-') || (name[i] == '\'') || (name[i] == '@')) {
			continue;
		} else {
			return false;
		}
	}
	return hasLetter;
}

bool isConfirmed (string confirmation, bool wantAnswer = false) {
	// Change the confirmation input into lowercase
	confirmation = toLowercase(confirmation);
	if (wantAnswer == true) {
		if ((confirmation == "yes") || (confirmation == "y")) {
			// Return true if the program want answer
			return true;
		}	
	} else {
		if ((confirmation == "yes") || (confirmation == "y" ) || (confirmation == "no") || (confirmation == "n")) {
			// Return true if confirmation is in a correct format
			return true;
		}
	}
	return false;
}

bool confirmation(string category, string input) {
	bool invalidInput = false;
	string confirm;
	int count = 0;
	do {
		if (invalidInput) {
			if (count > 1) {
				clearPreviousLine(3);
			} else {
				clearPreviousLine(2);
			}
			cout << RED "Invalid input, please insert the correct input: " BOLD "Yes/No\n" RESET;
		}
		cout << "Are you sure your " << category << " is " UNDERLINE << input << RESET "?\n";
		getline(cin, confirm);
		invalidInput = true;
		count++;
	} while (!isConfirmed(confirm));
	return isConfirmed(confirm, true);
}

int main () {
	string fullName;
	int count = 0;
	bool confirm;

	// Iteration to input full name
	do {
		cout << "Insert your full name: ";
		getline(cin, fullName);
		// Change name into upppercase
		fullName = toUppercase(fullName);
		// Delete last line
		clearPreviousLine();
		if (count > 0){
			clearPreviousLine();
		}
		// If input is not in name format, display error
		if (!isName(fullName)) {
			cout << RED "Invalid input, please insert the correct format: " BOLD "A-Z, blankspace, -, ', and @ are allowed\n" RESET;
		}
		count++;
	} while (!isName(fullName));
	
	confirm = confirmation("name", fullName);
	
	cout << endl << confirm << endl;
	
	return 0;
}

