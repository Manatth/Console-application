#include "Table.h"
#include <cstdio>

Table::Table() {};

Table::~Table() {
	if (table != nullptr) {
		for (int i = 0; i < row; ++i)
			delete[] table[i];

		delete[] table;
		table = nullptr;
	}
}


std::string** Table::getTable() {
	return table;
}

int Table::getRow() {
	return row;
}

int Table::getCol() {
	return col;
}

void Table::createArray(int& oldrow) {
	if (table != nullptr) {
		for (int i = 0; i < oldrow; ++i)
			delete[] table[i];

		delete[] table;
		table = nullptr;
	}

	table = new std::string* [row];

	for (int i = 0; i < row; ++i)
		table[i] = new std::string[col];

}

void Table::copyData(std::string** dataFile, int row, int col) {
	if (dataFile == nullptr) {
		puts("Отсутсвуют данные для копирования");
		return;
	}

	int oldrow = this->row;

	this->row = row;
	this->col = col;
	createArray(oldrow);

	for (int i = 0; i < row; ++i) {
		for (int j = 0; j < col; ++j) {
			table[i][j] = dataFile[i][j];
		}
	}

}