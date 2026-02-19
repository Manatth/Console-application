#pragma once
#include <string>

class Data {
private:
	std::string iFileName;
	std::string** dataFile = nullptr;
	int row = 0, col = 0;

	void createArray();

public:
	Data();
	Data(std::string fileName);

	~Data();

	void parceCmdArgs(int argc, char* argv[]);

	void setFileName(std::string fileName);

	std::string getFileName();

	std::string** getTable();

	int getRow();

	int getCol();

	void readFile();
};