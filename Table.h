#pragma once
#include <string>

class Table {
private:
	std::string** table = nullptr;
	int row = 0, col = 0;

	void createArray(int& oldrow);

public:
	Table();

	~Table();

	std::string** getTable();

	int getRow();

	int getCol();

	void copyData(std::string** datafile, int row, int col);

};