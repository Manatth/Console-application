#include "Data.h"
#include "Table.h"
#include "View.h"

int main(int argc, char* argv[]) {

	Data file1; file1.parceCmdArgs(argc, argv); file1.readFile(); 
	Table table1; table1.copyData(file1.getTable(), file1.getRow(), file1.getCol());
	View::print(table1.getTable(), table1.getRow(), table1.getCol());

	return 0;
}