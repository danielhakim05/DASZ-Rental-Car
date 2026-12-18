#include <iostream>
#include <string>

using namespace std;

struct Car {
	string name;
	int num;
};

int main () {
	Car cars[] = {
		{"Toyota Vios", 150},
		{"Proton Exora", 120},
		{"Produa Axia", 80},
		{"Proton Kancil", 60}
	};
	
	int size = sizeof(cars) / sizeof(cars[0]);
	
	int filter_id[size];
	int filter_size = 0;
	for (int i = 0; i < size; i++) {
		if ((cars[i].num >= 80) && (cars[i].num <= 130)) {
			filter_id[filter_size] = i;
			filter_size++;
		}
	}
	
	for (int i = 0; i < filter_size; i++) {
		cout << "Cars: " << cars[filter_id[i]].name << endl;
		cout << "Price: " << cars[filter_id[i]].num << endl;
	}
	
	return 0;
}
