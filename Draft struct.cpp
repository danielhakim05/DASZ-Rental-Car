#include <iostream>
#include <string>

using namespace std;

struct Car {
	string carName;
	int passengers;
	int luggage;
};

int main () {
	Car cars[] = {
		{"Proton Saga", 5, 2},
		{"Proton Axia", 5, 1}
	};
	
	cout << cars[1].carName;
	return 0;
}
