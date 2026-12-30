// The C++ programs, wrapped so the window can run them
#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <cmath>
#include <algorithm>
using namespace std;

namespace p0 {
// ============================================================================
// Name        : Asterisk Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



int run() {
    int numberOfRows;
    
    // Input from user
    
    cin >> numberOfRows;
    
    // Input Validation
    while (numberOfRows < 1) {
        cout << endl << "Invalid number entered. Please enter a positive number: ";
        cin >> numberOfRows;
    }
    cout << endl << "\t";
    
    // Print the Pattern
    for (int row = 0; row < numberOfRows; row++) {
        for (int column = 0; column <= row; column++) {         
            for (int asterisk = 0; asterisk <= column; asterisk++) {
                cout << "*";
            }
            cout << endl << "\t";
        }
        cout << endl << "\t";
    }
    cout << endl;
    
    return 0;
    return 0;
}
}

namespace p1 {
// ============================================================================
// Name        : Diamond Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================


  
int run() {
    int numberOfRows;
    
    // Input from user
    
    cin >> numberOfRows;
    
    // Input Validation
    while (numberOfRows < 1) {
        cout << endl << "Invalid number entered. Please enter a positive number: ";
        cin >> numberOfRows;
    }
    
    cout << endl;
    
    // Print the upper part of the diamond
    for (int row = 0; row < numberOfRows; row++) {
        // Print leading spaces
        for (int space = row; space < numberOfRows - 1; space++) {
            cout << " ";
        }
        
        // Print the first star
        cout << "*";
        
        // Print spaces between stars
        if (row > 0) {
            for (int space = 0; space < 2 * row - 1; space++) {
                cout << " ";
            }
            // Print the second star
            cout << "*";
        }
        
        // Move to the next line
        cout << endl;
        
        // Print the bottom part of the diamond
        if (row == numberOfRows - 2) {
            for (int i = numberOfRows; i > 0; i--) {
                cout << "* ";
            }
            break;
        }
    }   
    cout << endl << endl;
    
    return 0;
    return 0;
}
}

namespace p2 {
// ============================================================================
// Name        : Hollow Diamond Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



void printCharacters (char character, int count) {
    // Base case
    if (count <= 0)
          return;
    // Recursive case
    else {
          cout << character << " ";
          printCharacters (character, count - 1); 
    }
}

void printCharactersR (char character, int count, int num) {
    // Base case
    if (count <= 0)
          return;
    // Recursive case
    else {
          if (count == num) {
              count = count--;
              printCharacters (character, count - 1); }
          else {
              cout << character << " ";
              printCharacters (character, count - 1); }
    }
}

// Function to print upper half of the pattern
void hollowDiamondPattern (int n, int cols, int num) {
    // Base case
    if (n == 0)
          return;
    // Recursive case
    else {
          printCharacters ('*', n);
          printCharacters (' ', 2 * (cols - n) - 1);
          printCharactersR ('*', n, num);
          
          cout << endl;
          hollowDiamondPattern (n - 1, cols, num); 
    }
}

// Function to print lower half of the pattern
void hollowDiamondPatternLower (int n, int cols, int num) {
    // Base case
    if (n == 0)
          return;
     // Recursive case
    else {
          printCharacters ('*', cols - n + 1);
          printCharacters (' ', 2 * n - 3);      
          printCharactersR ('*', cols - n + 1, num);
 
          cout << endl;
          hollowDiamondPatternLower (n - 1, cols, num);
    }
}

int run() {
    int size = 0;
    // Input size of the pattern
    
    cin >> size;
    
    if (size % 2 == 0) {
        cout << "Size of pattern being an even number is incremented by one i.e." << endl
             << "It is considered to be: " << size + 1 << endl; 
    }
    
    size = size + 1;
    
    cout << endl;
    int cols = size;
    hollowDiamondPattern (size/2, cols/2, size/2);
    hollowDiamondPatternLower (size/2 - 1, cols/2, size/2);
    cout << endl;
    
    return 0;
    return 0;
}
}

namespace p3 {
// ============================================================================
// Name        : Filled Cross Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



// Helper function to print characters recursively
void printCharacters(char character, int count) {
    if (count <= 0)
        return;
    cout << character << " ";
    printCharacters(character, count - 1);
}

// Upper half, including the middle row
void printUpper(int n, int size) {
    if (n <= 0)
        return;
    int stars = size - n + 1;
    printCharacters('*', stars);
    printCharacters(' ', 2 * n - 3);
    // the middle row shares its centre star
    printCharacters('*', n == 1 ? stars - 1 : stars);
    cout << endl;
    printUpper(n - 1, size);
}

// Lower half
void printLower(int n, int size) {
    if (n <= 0)
        return;
    printCharacters('*', n);
    printCharacters(' ', 2 * (size - n) - 1);
    printCharacters('*', n);
    cout << endl;
    printLower(n - 1, size);
}

int run() {
    int size;
    cin >> size;
    printUpper(size, size);
    printLower(size - 1, size);
    return 0;
}
}

namespace p4 {
// ============================================================================
// Name        : Hollow cross pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



void PrintPattern (int count, char character, int row, int col) {
    if (row < count) {
        if (col < count) {
            if ((row == col) || (row + col == count - 1) || (col == 0) || (col == count - 1)) {
                cout << character << " ";
            } else {
                cout << "  ";
            }
            PrintPattern(count, character, row, col + 1);
        } else {
            cout << endl;
            PrintPattern(count, character, row + 1, 0);
        }
    }
}

int run() {
    int count;
    char character;

    
    
    cin >> count;

    // Ensure count is odd
    if (count % 2 == 0) {
        count++; // Make it odd
    }

    
    cin >> character;

    PrintPattern(count, character, 0, 0);

    return 0;
    return 0;
}
}

namespace p5 {
// ============================================================================
// Name        : Half Inverted Star
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



// Helper function to print characters recursively
void printCharacters(char character, int count) {
    if (count <= 0)
        return;
    cout << character << " ";
    printCharacters(character, count - 1);
}

// Recursive function to print the upper half of the pattern
void printUpper(int n, int cols) {
    if (n <= 0)
        return;

    // Print leading characters
    printCharacters('*', n);

    // Print trailing spaces
    printCharacters(' ', 2 * (cols - n) - 1);

    // Print trailing characters
    printCharacters('*', n);

    cout << endl;

    // Recursive call
    printUpper(n - 1, cols);
}

// Recursive function to print the lower half of the pattern
void printLower(int n, int cols) {
    if (n <= 0)
        return;

    // Print leading characters
    printCharacters('*', cols - n + 1);

    // Print trailing spaces
    printCharacters(' ', 2 * n - 3);

    // the full-width row shares its centre star
    printCharacters('*', n == 1 ? cols - 1 : cols - n + 1);

    cout << endl;

    // Recursive call
    printLower(n - 1, cols);
}

int run() {
    int rows;
    
    cin >> rows;

    // Calculate the number of columns
    int cols = rows;

    // Calculate the upper and lower halves
    int upperHalf = (rows + 1) / 2;
    int lowerHalf = rows - upperHalf;

    // Print upper half of the pattern
    printUpper(upperHalf, cols);

    // Print lower half of the pattern
    printLower(lowerHalf, cols);

    return 0;
    return 0;
}
}

namespace p6 {
// ============================================================================
// Name        : Inverted Triangle Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



void print_spaces (int count) {
    for (int i = 0; i < count; i++) {
        cout << " ";
    }
}

void print_stars (int count) {
    for (int i = 0; i < count; i++) {
        cout << "* ";
    }
}

void print_inverted_triangle (int rows) {
    for (int i = rows; i >= 1; i--) {
        print_spaces (rows - i); 
        print_stars (i);    
        cout << endl;     
    }
}

int run() {
    int rows = 5;
    print_inverted_triangle (rows);
    return 0;
    return 0;
}
}

namespace p7 {
// ============================================================================
// Name        : Inverted Triangle Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



void printSpaces(int count) {
    if (count <= 0)
        return;
    cout << ' ';
    printSpaces(count - 1);
}

void printStars(int count) {
    if (count <= 0)
        return;
    cout << '*';
    printStars(count - 1);
}

void printPattern(int n, int topRows, int bottomRows, int totalRows) {
    if (n <= 0)
        return;

    // printing top part
    if (n <= topRows) {
        printSpaces(topRows - n + 1);
        printStars(2 * n - 1);
        cout << endl;
    }
    // printing bottom part
    else {
        printSpaces(n - topRows);
        printStars(2 * (totalRows - n) + 1);
        cout << endl;
    }

    // recursive call for next row
    printPattern(n - 1, topRows, bottomRows, totalRows);
}

int run() {
    int count, topRows, bottomRows;
    
    cin >> count;
    
    cin >> topRows;
    
    cin >> bottomRows;

    printPattern(count, topRows, bottomRows, count);

    return 0;
    return 0;
}
}

namespace p8 {
// ============================================================================
// Name        : Triangle Alphabet Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================


  
int run() {
    int numberOfRows;
    char currentChar;
    
    // Input from user
    
    cin >> numberOfRows;
    
    // Input Validation
    while (numberOfRows < 1) {
        cout << endl << "Invalid number entered. Please enter a positive number: ";
        cin >> numberOfRows;
    }
    
    cout << endl;

    // Print the Pattern
    for (int row = 0; row < numberOfRows; row++) {
        currentChar = 'A';  // Start with character 'A' for each row
        for (int col = 0; col <= row; col++) {
            cout << currentChar; 
            currentChar++;
        }
        cout << endl;
    }
    cout << endl;
    
    return 0;
    return 0;
}
}

namespace p9 {
// ============================================================================
// Name        : Chess Board Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



// Function to print characters according to the design
void printCharacter (int startValue, int lastValue, int product, char character, char design) {
    if (product == 0)
        return;    
    else {
        if (product == 1 || product == (startValue * startValue)-2) {
            cout << character;
            printCharacter (startValue, lastValue-1, product-1, character, design); 
        }
        else {
            if (design == 'w') {
                  cout << character;
                  if (lastValue == 0) {
                      design = 'b';   
                      lastValue = startValue;
                  }       
                  printCharacter (startValue, lastValue-1, product-1, character, design);              
            } else {
                  cout << " ";
                  if (lastValue == 1) {
                      design = 'w';    
                      lastValue = startValue;
                  }         
                  printCharacter (startValue, lastValue-1, product-1, character, design);
            }
        }
    }
}

// Function to print lines among the rows
void printLine (int lastValue, char character) {
    if (lastValue == 0)
        return;
    else {
        cout << character;
        printLine (lastValue-1, character);    
    }
}

// Function to print the rows according to user entered number
void Rows (int rows, int startValue, int lastValue, char character, char design) {
    if (rows == 0)
          return;
    else {
          int product = lastValue * lastValue;   
          if (startValue == lastValue) {
                printLine (product-2, character);
                cout << endl;   
          } 
          else {      
                printCharacter (lastValue, lastValue, product - 2, character, design);
                cout << endl;
          }
          Rows (rows - 1, startValue - 1 , lastValue, character, design);
    }
}

// Function to print the pattern
void pattern (int startValue, int& lastValue, char character, char design) {
    if (startValue == 0)
        return;
    else {
        Rows (lastValue-1, lastValue, lastValue, character, design);
    }
    
    if (design == 'w')
        pattern (startValue-1, lastValue, character, 'b');
    else 
        pattern (startValue-1, lastValue, character, 'w');   
}

int run() {
    int number = 0;
    char design, character;
    // Input number to print its pattern
    
    cin >> number;
    // Input character
    
    cin >> character;
    // Input design
    
    cin >> design;
    
    // Input validation
    if (number < 6 || number % 2 == 1) {
        
        cin >> number;
    }

    if (!(design == 'w' || design == 'b')) {
        cout << "Press 'w' to start from white or 'b' to start from black: ";
        cin >> design;
    }
    // Function to print the pattern
    cout << endl;
    pattern (number, number, character, design);
        
    int product = number*number;
    printLine (product-2, character);
    cout << endl << endl; 
    
    return 0;
    return 0;
}
}

namespace p10 {
// ============================================================================
// Name        : Hexagonal pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



int run() {
    for(int i = 0; i < 9; i++) {
        // Code for upper left half
        for(int j = 0; j < 36 ; j++) {
            if(i == 0 && j == 35) {
              cout << "/1"; 
            }
            else if(i == 2 && j == 25) {
              cout << "/2";
            }
            else if(i == 4 && j == 17) {
              cout << "/3";
            }
            else if(i == 6 && j == 11) {
              cout << "/4";
            }
            else if(i == 8 && j == 4) {
              cout << "/5";
            }
            else {
              if((i == 1 || i == 3 || i == 5 || i == 7) && (j == 35)) {
              cout << "  ";
              
              }
              else {
              cout << " ";
              }
           }
        }
        // Upper right half
        for(int k = 0; k < 36; k++) {
          if(i == 0 && k == 0) {
            cout << "\\";
          }
          else if(i == 2 && k == 9) {
            cout << "2\\";
          }
          else if(i == 4 && k == 17) {
            cout << "3\\";
          }
          else if(i == 6 && k == 24) {
            cout << "4\\";
          }
          else if(i == 8 && k == 31) {
            cout << "5\\";
          }
          else {  
            cout << " ";
           }
        }
        cout << endl;
    }
    
    cout << endl;
    
    // Centre portion
    for(int i = 0; i < 9; i++) {
            if(i == 0 || i == 8) {
              cout << "|+   ";
              for(int k = 0; k < 65; k++) {
                  cout << "^";
                }
              cout << "   +|" << endl << endl;
            }
            else if(i == 1 || i == 4) {
              cout << "|+  <";
              for(int j = 0; j < 65; j++) {
                if((j > 4 && j < 24) || (j > 38 && j < 61)) {
                  cout << "+";
                }
                else {
                  if(i == 4 && j == 31) {
                      cout << "0";
                  }
                  else {
                  cout << " ";
                  }
                }
              }
               cout << ">  +|" << endl << endl;
            }
            else if(i == 2 || i == 3 || i == 5 || i == 6 || i == 7) {
               cout << "|+  <";
               for(int j = 0; j < 65; j++) {
                 if(j == 5 || j == 23 || j == 39 || j == 60 ) {
                  cout << "+";
                 }
                 else {
                  cout << " ";
                  }
               }
               cout << ">  +|" << endl << endl;
            }
            
            }
    
    cout << endl;
    for(int i = 0; i < 9; i++) {
      // Lower left and right half
      for(int k = 0; k < 73; k++) {
          if(i == 0 && k == 4) {
            cout << "\\5";
          }
          else if(i == 0 && k == 68) {
            cout << "5/";
          }
          else if(i == 2 && k == 11) {
            cout << "\\4";
          }
          else if(i == 2 && k == 60) {
            cout << "4/";
          }
          else if(i == 4 && k == 18) {
            cout << "\\3";
          }
          else if(i == 4 && k == 54) {
            cout << "3/";
          }
          else if(i == 6 && k == 26) {
            cout << "\\2";
          }
          else if(i == 6 && k == 45) {
            cout << "2/";
          }
          else if(i == 8 && k == 35) {
            cout << "\\";
          }
          else if(i == 8 && k == 36) {
            cout << "1/";
          }
          else {  
            cout << " ";
           }
        }
        cout << endl;
  
    }
    
  return 0;
    return 0;
}
}

namespace p11 {
// ============================================================================
// Name        : Fibonacci Diamond Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



int run() {
    int Number;
  
    // Input number
    
    cin >> Number;
  
    // Check if the number equals 0 or 1
    if(Number == 0 || Number == 1) {
        cout << "Number: " << Number << endl
             << Number << " is a part of the Fibonacci sequence." << endl;
    }
  
    // If the number is greater than 1
    else if(Number > 1) {
        int fibPrev = 0;
        int fibCurrent = 1;
        int fibSum;
        fibSum = fibPrev + fibCurrent;                                // fibsum = 1
  
        bool isFound = false;
        int FibNum = 0;
  
        while(fibSum < Number) {                                     // 1 < 5             1<5      2<5     3<5
            fibSum = fibPrev + fibCurrent;                           // fibsum =0+1=1     1+1=2    2+1=3   2+3=5
            fibPrev = fibCurrent;                                    // fibPrev = 1       1        2       3
            fibCurrent = fibSum;                                     // fibCurrent = 1    2        3       5
            if(fibSum < 10)                                          // 1<10              2<10     3<10    5<10
                FibNum = FibNum * 10 + fibSum;                       // FibNum=1          10+2=12  123     1235
            else
                FibNum = FibNum * 100 + fibSum;
                
            if(fibSum == Number)
                isFound = true;
        }
        
        // Print the Fibonacci number
        if(isFound) {
            cout << "Number: 01";
            cout << FibNum << endl
                 << Number << " is a part of Fibonacci sequence. " << endl;
            cout << "Pattern: " << endl;
        }
    }
    
    int fibNum = 0, nextFib = 1, temp, rowsCount = 1;
    int rows = 0, spaces, col1, col2, currentDig = 0;
    // For digit placement
    long long pattern = 0, powOf10Counter = 1;
    
    // Calculate Fibonacci numbers and count the rows
    while(fibNum <= Number) {                                 // 0<=5           1<=5         2<=5         3<=5
        ++rows;                                               // rows=1         rows=2       rows=3       rows=4
        temp = fibNum;                                        // temp=0         temp=1       temp=1       temp=2
        fibNum = nextFib;                                     // fibNum=1       fibNum=1     fibNum=2     fibNum=3
        nextFib = temp + fibNum;                              // nextFib=0+1=1  nextFib=2    nextFib=3    nextFib=5
        if(pattern < 10) {
        pattern = (pattern * 10) + temp; }                    // pattern=0      pattern=1    pattern=11   pattern=112
        else if(pattern > 10) {
        pattern = (pattern * 100) + temp; }
        ++currentDig;                                         // currentDig=1   currentDig=2 currentDig=3
    }
    
    // If number matches the Fibonacci sequence
    if(temp == Number) {
    
        // Initialize for pattern printing
        pattern = temp + 0;
        spaces = rows + 0;
        
        // Print the upper part of the pattern
        while(rowsCount < rows) {
            spaces = rows + 0;
            
            // Print leading spaces
            while(spaces > rowsCount) {
                cout << " ";
                --spaces;
            } 
            cout << pattern << endl;
            temp = fibNum - temp;
            fibNum = nextFib - fibNum;
            nextFib = fibNum + temp;
            
            // Next pattern with shifted digits
            long long tempSeq = pattern;
            long long powOf10 = 1;
            while (tempSeq > 0) {
                powOf10 *= 10;
                tempSeq /= 10;
            }     
            pattern = (temp * powOf10) + pattern;
            pattern = (pattern * 10) + temp;
            powOf10Counter += 2;
            ++rowsCount; 
        }
        
        // Center row of the pattern
        cout << "0" << pattern << endl;
        pattern = pattern / 10;
        col2 = 1;
        powOf10Counter -= 3;
        
        // Lower part of pattern
        while(col2 < rows) {
            col1 = 1;
            
            // print leading spaces
            while(col1 <= col2) {
                cout << " ";
                ++col1;
            }
            
            // Remove the digits on left of the pattern
            cout << pattern << endl;
            long long tempSeq = pattern;
            long long divisor = 1;
            int modulus = 1; 
            
            while(modulus <= powOf10Counter) {
                divisor *= 10;
                ++modulus;
            }
            pattern = (pattern % divisor);
            pattern = pattern / 10;
            powOf10Counter -= 2;
            ++col2; 
        }
    }
    
    else {
        cout << "It is not a part of the Fibonacci series";
    }

    return 0;
    return 0;
}
}

namespace p12 {
// ============================================================================
// Name        : Custom Matrix Printing Pattern
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================




int run() {
    int sizeOfRows, sizeOfCols;

    // Input size of rows and columns
    
    cin >> sizeOfRows;
    
    cin >> sizeOfCols;

    int a[sizeOfRows][sizeOfCols];

    // Input the values of the array
    
    for (int i = 0; i < sizeOfRows; i++) {
        for (int j = 0; j < sizeOfCols; j++) {
            cin >> a[i][j];
        }
    }

    // Display the matrix
    cout << endl << "The matrix you entered is: " << endl;
    for (int i = 0; i < sizeOfRows; i++) {
        for (int j = 0; j < sizeOfCols; j++) {
            cout << setw(4) << a[i][j] << " ";
        }
        cout << endl;
    }

    // Print the pattern according to instructions
    cout << endl << "For the above matrix, the output is: " << endl;

    int startRow = 0, endRow = sizeOfRows - 1;
    int startCol = 0, endCol = sizeOfCols - 1;

    while (startRow <= endRow && startCol <= endCol) {
        // Print top row
        for (int j = startCol; j <= endCol; j++) {
            cout << a[startRow][j] << " --> ";
        }
        startRow++;

        // Print right column
        for (int i = startRow; i <= endRow; i++) {
            cout << a[i][endCol] << " --> ";
        }
        endCol--;

        // Print bottom row
        if (startRow <= endRow) {
            for (int j = endCol; j >= startCol; j--) {
                cout << a[endRow][j] << " --> ";
            }
            endRow--;
        }

        // Print left column
        if (startCol <= endCol) {
            for (int i = endRow; i >= startRow; i--) {
                cout << a[i][startCol] << " --> ";
            }
            startCol++;
        }
    }

    return 0;
    return 0;
}
}

namespace p13 {
// ============================================================================
// Name        : Look and say Sequence
// Author      : Irha Azhar Kazmi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C, Ansi-style
// ============================================================================



// Function to calculate the length of array
int strLength (const char* str) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

char* nextTerm (const char* string) {
    int length = strLength (string);
    char* result = new char[length * 2 + 1];
    int count = 1;
    int j = 0;

    for (int i = 0; i < length; i++) {
        if (i + 1 < length && string[i] == string[i + 1]) {
            count++;
        } else {
            result[j++] = count + '0'; 
            result[j++] = string[i]; 
            count = 1;
        }
    }
    result[j] = '\0';
    return result;
}

// Function to generate the Look-and-Say sequence 
void LookAndSay (int start, int range) {
    char* value = new char[2];
    // convert to ASCII value
    value[0] = start + '0'; 
    value[1] = '\0';
    char** sequence = new char*[range]();
    sequence[0] = value;

    for (int i = 1; i < range; i++) {
        value = nextTerm (value);
        if (strLength (value) > 19) {
            cout << endl << "Overflow occurred at term " << i << endl;
            break;
        }
        sequence[i] = value;
    }
    
    cout << endl;
    
    // Display the Look-and-Say sequence
    for (int i = 0; i < range; i++) {
        if (sequence[i] == nullptr) {
           break;
        }
        for (int j = 0; sequence[i][j] != '\0'; j++) {
            // if ASCII value is less than 10 display it
            if (sequence[i][j] < '0' + 10) {
                cout << (char)(sequence[i][j]);
            } else {
                // if ASCII value is greater than 10 subtract it from 10 to achieve desired value
                cout << (char)(sequence[i][j] - 10);
            }
       }
       cout << endl;
       delete[] sequence[i];
    }
    
    delete[] sequence;
}


int run() {
    // Input start and range from user 
    int start = 0, range = 0;
    
    cin >> start;
    
    cin >> range;
    
    while (start <= 0 || range <= 0) {
        cout << endl << "Both starting number and number of terms must be greater than zero." << endl;
        
        cin >> start;
        
        cin >> range;
    }
    
    LookAndSay (start, range);
    cout << endl;
    
    return 0;
    return 0;
}
}

namespace p14 {





int run() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << string((n - i) * 2, ' ');
        long long v = 1;
        for (int j = 0; j <= i; j++) {
            cout << setw(4) << v;
            v = v * (i - j) / (j + 1);
        }
        cout << endl;
    }
    return 0;
    return 0;
}
}

namespace p15 {





int run() {
    int n;
    cin >> n;
    int v = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) cout << setw(4) << v++;
        cout << endl;
    }
    return 0;
    return 0;
}
}

namespace p16 {





int run() {
    int n;
    cin >> n;
    for (int i = 1 - n; i < n; i++) {
        int s = n - (i < 0 ? -i : i);
        cout << string(s, '*') << string(2 * (n - s), ' ') << string(s, '*') << endl;
    }
    return 0;
    return 0;
}
}

namespace p17 {





int run() {
    int n;
    cin >> n;
    for (int i = n / 2; i <= n; i += 2) {
        for (int j = 1; j < n - i; j += 2) cout << ' ';
        cout << string(i, '*') << string(n - i, ' ') << string(i, '*') << endl;
    }
    for (int i = n; i > 0; i--)
        cout << string(n - i, ' ') << string(2 * i - 1, '*') << endl;
    return 0;
    return 0;
}
}

namespace p18 {





int run() {
    int n;
    cin >> n;
    for (int y = n - 1; y >= 0; y--) {
        cout << string(y, ' ');
        for (int x = 0; x + y < n; x++) cout << ((x & y) ? "  " : "* ");
        cout << endl;
    }
    return 0;
    return 0;
}
}

namespace p19 {





int run() {
    int h, waves;
    cin >> h >> waves;
    int period = 2 * h - 2;
    for (int r = 0; r < h; r++) {
        for (int c = 0; c <= period * waves; c++)
            cout << (c % period == r || c % period == period - r ? '*' : ' ');
        cout << endl;
    }
    return 0;
    return 0;
}
}

namespace p20 {





int run() {
    int n;
    cin >> n;
    int g[20][20] = {0};
    int r = 0, c = 0, dr = 0, dc = 1;
    for (int v = 1; v <= n * n; v++) {
        g[r][c] = v;
        int y = r + dr, x = c + dc;
        if (y < 0 || y >= n || x < 0 || x >= n || g[y][x]) {
            int t = dr; dr = dc; dc = -t;
        }
        r += dr; c += dc;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(4) << g[i][j];
        cout << endl;
    }
    return 0;
    return 0;
}
}

namespace p21 {





int run() {
    int n;
    cin >> n;
    int size = 2 * n - 1;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int edge = min(min(i, j), min(size - 1 - i, size - 1 - j));
            cout << setw(3) << n - edge;
        }
        cout << endl;
    }
    return 0;
    return 0;
}
}

inline int (*const PROGRAMS[22])() = {p0::run, p1::run, p2::run, p3::run, p4::run, p5::run, p6::run, p7::run, p8::run, p9::run, p10::run, p11::run, p12::run, p13::run, p14::run, p15::run, p16::run, p17::run, p18::run, p19::run, p20::run, p21::run};
