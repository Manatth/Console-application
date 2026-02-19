#include "View.h"
#include <sstream>
#include <cstdio>
#include <iostream>

void View::printBorder(int& col) {
	for (int i = 0; i < col * MAXLENCOL + col + 1; ++i)
		printf("-");

	puts("");

}

void View::printWord(std::string& word, int& len) {
	len += word.size();
	printf("%s", word.c_str());

	if (len + 1 <= MAXLENCOL) {
		printf(" ");
		++len;
	}
}

void View::fillCeilMax(int currentLen) {
	while (currentLen < MAXLENCOL) {
		printf(" ");
		++currentLen;
	}
}

void View::fill(Array& ansArr, std::string** arr, int& row, int& col) {

	for (int i = 0; i < row; ++i) {
		for (int j = 0; j < col; ++j) {
			std::istringstream stream(arr[i][j]);
			std::string word;

			while (stream >> word)
				ansArr[i][j].push_back(word);

		}
	}
}

void View::canBeEmpty(std::map <Col, WordList>& myMap) {
	bool fl = true;

	for (auto& pairKV : myMap) {
		if (pairKV.second.size() != 0)  fl = false;
	}

	if (fl) myMap.clear();
}


void View::print(std::string** arr, int row, int col) {
	puts("");
	Array preparedArr(row, Row(col)); // triple vector

	fill(preparedArr, arr, row, col);

	if (col > MAXCOLS) {
		printf("Слишком много столбцов\n");
		return;
	}

	bool flBorder = true;

	int i = 0;

	std::map <Col, WordList> defferedWords; // for multi-line output

	while (i < row) {

		if (flBorder) {
			printBorder(col);
			flBorder = false;
			continue;
		}

		printf("|");

		int j = 0;

		if (defferedWords.size() == 0) {

			while (j < col) {

				int currentLenCol = 0;
				std::string word;

				for (int numWord = 0; numWord < preparedArr[i][j].size(); ++numWord) {

					word = preparedArr[i][j][numWord];

					if (currentLenCol + word.size() > MAXLENCOL) {
						fillCeilMax(currentLenCol);
						currentLenCol += word.size();
						defferedWords[j].push_back(word);
						continue;
					}

					printWord(word, currentLenCol);

				}

				fillCeilMax(currentLenCol);
				printf("|");
				++j;
			}

			canBeEmpty(defferedWords);

			for (int missingKey = 0; missingKey < col; ++missingKey) {
				if (defferedWords[missingKey].size() == 0) {
					defferedWords[missingKey].clear();
				}
			}

		} else { // gradually display words in cells on new lines

			for (auto& pairKV: defferedWords) {
				int currentLenCol = 0;
				std::string word;

				int key = pairKV.first;
				WordList& defferedList = defferedWords[key];

				auto it = defferedList.begin(); int numWord = 0;

				while (it < defferedList.end()) {
					word = *it;

					if (currentLenCol + word.size() > MAXLENCOL) {
						fillCeilMax(currentLenCol);
						currentLenCol += word.size() + 1;
						++it;
						continue;
					}

					printWord(word, currentLenCol);

					defferedList.erase(defferedList.begin());
					it = defferedList.begin();

				}

				fillCeilMax(currentLenCol);
				printf("|");
			}

			canBeEmpty(defferedWords);
		}

		canBeEmpty(defferedWords);

		if (defferedWords.size() != 0) {
			flBorder = false;
		} else {
			flBorder = true;
			++i;
		}

		puts("");
	}
	printBorder(col);
}