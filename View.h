#pragma once
#include <string>
#include <vector>
#include <map>

using WordList = std::vector<std::string>;
using Row = std::vector<WordList>;
using Array = std::vector<Row>;
using Col = int;

class View {
private:
	static const int MAXCOLS = 10;
	static const int MAXLENCOL = 20;
	
	static void fill(Array& ansArr, std::string** arr, int& row, int& col);

	static void printBorder(int& col);
	
	static void printWord(std::string& word, int& len);

	static void fillCeilMax(int currentLen);

	static void canBeEmpty(std::map <Col, WordList>& myMap);

public:
	static void print(std::string** arr, int row, int col);
};

