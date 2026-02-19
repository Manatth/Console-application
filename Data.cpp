#include "Data.h"
#include <stdexcept>
#include <fstream>
#include <iostream>
using ll = long long;

Data::Data()  : iFileName("") {};
Data::Data(std::string fileName) : iFileName(fileName) {};

Data::~Data() {
	if (dataFile != nullptr) {
		for (int i = 0; i < row; ++i)
			delete[] dataFile[i];

		delete[] dataFile;
		dataFile = nullptr;
	}
}


void Data::createArray() {

	dataFile = new std::string*[row];

	for (int i = 0; i < row; ++i)
		dataFile[i] = new std::string[col];

}

std::string Data::getFileName() {
	return iFileName;
}

std::string** Data::getTable() {
	return dataFile;
}

int Data::getRow() {
	return row;
}

int Data::getCol() {
	return col;
}

void Data::setFileName(std::string fileName) {
	iFileName = fileName;
}

void Data::parceCmdArgs(int argc, char* argv[]) {
	if (argc == 0) throw std::runtime_error("Lack of data");
	iFileName = argv[1];
}

void Data::readFile() {
	if (iFileName == "") throw std::runtime_error("File not found");

	if (dataFile != nullptr) {
		for (int i = 0; i < row; ++i) 
			delete[] dataFile[i];

		delete[] dataFile;
		dataFile = nullptr;
	}

	//first round
	std::ifstream file(iFileName);
	if (!file.is_open()) throw std::runtime_error("file opening error");

	std::string line;
	while (std::getline(file, line)) ++row;

	if (row == 0) {
		file.close();
		col = 0;
		return;
	}

	file.clear();
	file.seekg(0);

	ll countQMarks = 0; //check for ",,,,,"
	std::getline(file, line);

	for (const char c : line) {
		if (c == '"') ++countQMarks;

		if (c == ',' && countQMarks % 2 == 0) ++col;

	} ++col;

	//second round
	file.clear();
	file.seekg(0);

	createArray();

	for (int i = 0; i < row; ++i) {
		std::getline(file, line);
		std::string word = "";
		//std::cerr << i;
		int j = 0;
		countQMarks = 0; //check for ",,,,,"

		for (const char c : line) {

			if (c == '"') ++countQMarks;

			if (c == ',' && countQMarks % 2 == 0) {
				dataFile[i][j++] = std::move(word);
				word = "";
				continue;
			}

			word += c;
		}
		if (j < col) dataFile[i][j] = std::move(word);
	}

	file.close();
}