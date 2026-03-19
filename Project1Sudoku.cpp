//Juan C. Sanchez
//dal533248


//Libraries
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

//function prototypes
bool readPuzzle(ifstream&, bool&, int&, char*);
void checkRows(char*, int&, int&);
void checkCols(char*, int&, int&);
void checkSectors(char*, int&, int&);

int main(){

//Allows the user to enter any file name
string puzzleName;
cout << "Enter file name: "; 
cin >> puzzleName;

ifstream puzzleFile(puzzleName); 

//Checks if the name of the file is invalid
if(!(puzzleFile)){
    cout << "\nFile did not open";
    return 0;
}

//Initialization of pointer array
char* basePtr = new char[81];

//Variables hold important variables to validate puzzles
int currentID = 0;
bool spaces = false;
int errCount = 0;

//loop will tell program to check every function for every puzzle
while(readPuzzle(puzzleFile, spaces, currentID, basePtr)){

    checkRows(basePtr, currentID , errCount); 
    checkCols(basePtr, currentID, errCount); 
    checkSectors(basePtr, currentID, errCount);

    //if statements to decide puzzle validation
    if(errCount == 0 && spaces == false){
        cout << currentID << "\tsolved\n";
    }else if(errCount == 0 && spaces == true){
        cout << currentID << "\tvalid\n";
    }

    //resets variables for the next puzzle
    spaces = false;
    errCount = 0;

}

//closes the file and deletes the pointer to prevent memory leaks
puzzleFile.close();
delete[] basePtr;

return 0;
}


bool readPuzzle(ifstream& puzzleFile, bool& spaces, int& currentID, char* navPtr){
int puzzleID;

//checks if program has reached end of file
if(!(puzzleFile >> puzzleID)){
    return false;
}

//will save puzzle name
currentID = puzzleID;

//char will read and save every number and space 
char ch;
for(int i = 0; i < 81; i++){
    puzzleFile.get(ch);
    if(ch == '\n' || ch == '\r'){
         i--;
        continue;
    }

    //saves character to array index of the pointer and moves the pointer
    *navPtr = ch;
    navPtr++;

    if(ch == ' '){
        spaces = true;
    }
}

return true;
}

void checkRows(char* navPtr, int& puzzleID, int& errCount){
    //outter loop will create a boolean array used to save what numbers have been seen
    //will also move pointer to the next row
    for(int i = 0; i < 9; i++){
        bool seen[10] = {false};
        //inner loop will move pointer 1 down the row
        for(int j = 0; j < 9; j++){
            //checks if there is a number at the cell
            if((*navPtr) != ' '){
                //turns the character number to an int to save it in the array
                int digit = (*navPtr) - '0';
                //checks if there is an error and prints out the error
                if(seen[digit]){
                    cout << puzzleID << "\tinvalid";
                    cout << "\trow " << (i+1) << " has multiple " << digit << "s" << endl;
                    errCount++;
                }
                seen[digit] = true;
            }
            //will move ptr to the next cell
            navPtr++;
        }
        
    }
}


void checkCols(char* navPtr, int& puzzleID, int& errCount){
    //outter loop will create a boolean array used to save what numbers have been seen
    //will also move pointer to the next column
    //outter loop initialies a dummy pointer to traverse each column using the first index of every column from navPtr
    for(int i = 0; i < 9; i++){
        bool seen[10] = {false};
        char* runner = navPtr;
        //inner loop will move pointer 1 cell down the column
        for(int j = 0; j < 9; j++){
            if(*(runner) != ' '){
                int digit = *(runner) - '0';
                if(seen[digit]){
                    cout << puzzleID << "\tinvalid";
                    cout << "\tcolumn " << (i+1) << " has multiple " << digit << "s" << endl;
                    errCount++;
                }
                seen[digit] = true;
            }
            //moves runner pointer down the column
            runner += 9;
        }
        //moves original pointer to the next column
        navPtr += 1;
    }
}

void checkSectors(char* navPtr, int& puzzleID, int& errCount){
    //string array saves the name of each sector
    string sectorName[9] = {"upper left", "upper middle", "upper right", "left", "middle", "right",
                            "lower left", "lower middle", "lower right"};

    //outter loop will move the pointer from sector to sector
    //uses boolean array to save seen numbers, and runner pointer to traverse the sectors
    for(int i = 0; i < 9; i++){
        bool seen[10] = {false};
        //moves pointer from last sector of each row to the first sector of the next row
        if(i == 3 || i == 6){
            navPtr += 18;
        }
        char* runner = navPtr;
        //middle loop moves runner pointer from row to row within the 3x3 sectors
        for(int j = 0; j < 3; j++){
            //inner loop moves runner from cell to cell within row j in its 3x3 sector
            for(int k = 0; k < 3; k++){
                if(*(runner) != ' '){
                    int digit = *(runner) - '0';

                    if(seen[digit]){
                        cout << puzzleID << "\tinvalid";
                        cout << "\t" << (sectorName[i]) << " has multiple " << digit << "s" << endl;
                        errCount++;
                    }

                    seen[digit] = true;
                }
                runner++;
            }
            runner += 6;
        }
        navPtr += 3;
    }
}