#include <iostream>
#include <string>
#include <fstream>

void writeToFile(std::string file_name, int numbers_count) {
	try {
		std::ofstream outFile(file_name, std::ios::binary);

		for (int i = 1; i <= numbers_count; i++) {
			int temp;
			std::cout << "Enter a number: "; std::cin >> temp;

			outFile.write(reinterpret_cast<const char*>(&temp), sizeof(temp));
		}
		outFile.close();
	}
	catch (std::ios_base::failure &e){
		std::cout << "Exception: " << e.what() << std::endl;
	}
}

void processFile(std::string file_name, std::string min_max_file_name) {
	try {
		std::ifstream inFile(file_name, std::ios::binary);

		int num;
		int min;
		int max;

		//Пошук мінімального та максимального числа
		if (inFile.read(reinterpret_cast<char*>(&num), sizeof(num))) { //Перевіряємо чи не пустий файл
			min = num;
			max = num;

			while (inFile.read(reinterpret_cast<char*>(&num), sizeof(num))) {
				if (min > num) min = num;
				if (max < num) max = num;
			}
		}
		inFile.close();

		//Запис мінімального і максимального числа в файл
		

		std::ofstream outFile(min_max_file_name, std::ios::binary);

		outFile.write(reinterpret_cast<const char*>(&min), sizeof(min));
		outFile.write(reinterpret_cast<const char*>(&max), sizeof(max));

		outFile.close();
	}
	catch (std::ios_base::failure& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
	}
}

void readFile(std::string file_name) {
	try {
		std::ifstream inFile(file_name, std::ios::binary);
		int temp;

		while(inFile.read(reinterpret_cast<char*> (&temp), sizeof(temp))) {
			std::cout << temp << "  ";
		}
		std::cout << std::endl;
		inFile.close();
	}
	catch (std::ios_base::failure& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
}

int main() {
	std::string file_name;
	std::cout << "Enter file name (without '.bin'): "; std::cin >> file_name;
	file_name += ".bin";

	int nums_count;
	std::cout << "Enter count of nums: "; std::cin >> nums_count;

	writeToFile(file_name, nums_count);

	std::cout << file_name << ": ";
	readFile(file_name);

	std::string min_max_file_name;
	std::cout << "Enter a file name for min and max values: "; std::cin >> min_max_file_name;
	min_max_file_name += ".bin";

	processFile(file_name, min_max_file_name);

	std::cout << min_max_file_name << ": ";
	readFile(min_max_file_name);
	
	
	return 0;
}