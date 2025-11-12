#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// CLASS: Matrix -- Represents NxN matrix supporting addition, multiplication, displaying, etc
class Matrix {
private:
    int size;     // Size of the matrix
    int** data;   // Array to store matrix elements

public:
    

    // Constructor -- Initilizes the matrix with given size and memory
    Matrix(int n = 0) : size(n) {
        if (n > 0) {
            data = new int*[n];             // Allocates memory for rows
            for (int i = 0; i < n; i++)
                data[i] = new int[n];       // Allocates memory for each column
        } else {
            data = nullptr;                 // If size is zero, no data allocated
        }
    }

    // Destructor -- Releases memory to prevent leaks
    ~Matrix() {
        if (data) {
            for (int i = 0; i < size; i++)
                delete[] data[i];           // Free each row
            delete[] data;                  // Free the row pointer array
        }
    }

    // Copy Constructor -- Create copy of another matrix object
    Matrix(const Matrix& other) {
        size = other.size;
        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++)
                data[i][j] = other.data[i][j];  // Copy element by element
        }
    }

    // Assignment Operator (=) -- Ensures propoer copy when assigning matrix to another
    Matrix& operator=(const Matrix& other) {
        if (this != &other) { 
            // Release old memory
            for (int i = 0; i < size; i++) delete[] data[i];
            delete[] data;

            // Reallocate memory and copy data
            size = other.size;
            data = new int*[size];
            for (int i = 0; i < size; i++) {
                data[i] = new int[size];
                for (int j = 0; j < size; j++)
                    data[i][j] = other.data[i][j];
            }
        }
        return *this;
    }

    // Returns matrix size
    int getSize() const { return size; }

    // readFromFile -- Reads matrix elements from a file 
    void readFromFile(ifstream& fin) {
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                fin >> data[i][j]; // Read each element in order
    }

    // display -- Displays matrix neatly formatted
    void display() const {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++)
                cout << setw(4) << data[i][j];  // Print each element with width
            cout << endl;
        }
    }

    // Addition Operator Overloading
    Matrix operator+(const Matrix& other) const {
        Matrix result(size);
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                result.data[i][j] = data[i][j] + other.data[i][j]; // element-wise addition
        return result;
    }

    // Multiplication Operator Overloading
    Matrix operator*(const Matrix& other) const {
        Matrix result(size);
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++) {
                result.data[i][j] = 0;  // Initialize result cell
                for (int k = 0; k < size; k++)
                    result.data[i][j] += data[i][k] * other.data[k][j];
            }
        return result;
    }

    // Function: sumOfDiagonals -- Adds and displays the sum of main and secondary diagonals 
    int sumOfDiagonals() const {
        int sum = 0;

        // Sum main and secondary diagonals
        for (int i = 0; i < size; i++) {
            sum += data[i][i];             // Main diagonal
            sum += data[i][size - i - 1];  // Secondary diagonal
        }

        // If matrix size is odd, subtract the middle element once
        if (size % 2 == 1)
            sum -= data[size / 2][size / 2];

        // Display both diagonals and total sum
        cout << "\nMain diagonal elements: ";
        for (int i = 0; i < size; i++)
            cout << data[i][i] << " ";
        cout << "\nSecondary diagonal elements: ";
        for (int i = 0; i < size; i++)
            cout << data[i][size - i - 1] << " ";
        cout << "\nSum of diagonals in this matrix: " << sum << endl;

        return sum;
    }

    // Friend Function: swapRows -- Swaps two rows in matrix
    friend Matrix swapRows(Matrix m, int r1 = 0, int r2 = 1) {
        int n = m.size;
        if (r1 < 0 || r2 < 0 || r1 >= n || r2 >= n) {
            cout << "Invalid row indices!" << endl;
            return m;  // No changes if indices are invalid
        }

        for (int j = 0; j < n; j++)
            swap(m.data[r1][j], m.data[r2][j]);  // Swap each element in the row
        return m;
    }

    // Friend Function: swapColumns -- Swaps two columns in matrix
    friend Matrix swapColumns(Matrix m, int c1 = 0, int c2 = 1) {
        int n = m.size;
        if (c1 < 0 || c2 < 0 || c1 >= n || c2 >= n) {
            cout << "Invalid column indices!" << endl;
            return m;  // No changes if indices are invalid
        }

        for (int i = 0; i < n; i++)
            swap(m.data[i][c1], m.data[i][c2]);  // Swap each element in the column
        return m;
    }

    // Friend Function: updateValue -- Updates element (row, col) in matrix (0,0) --> 100
    friend Matrix updateValue(Matrix m, int row = 0, int col = 0, int val = 100) {
        if (row < 0 || col < 0 || row >= m.size || col >= m.size) {
            cout << "Invalid indices!" << endl;
            return m;
        }

        m.data[row][col] = val; // Update the specific element
        return m;
    }
};

// MAIN PROGRAM -- Gets input from user and performs matrix operations and methods inside matrix class
int main() {
    string filename;

    // Asks user for file name
    cout << "Enter file name: ";
    cin >> filename;

    // Opens the file, or fails and prints error
    ifstream fin(filename);
    if (!fin) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    int n;
    fin >> n; // Reads first integer (size of the matrix)

    // Initialize both matrices
    Matrix A(n), B(n);
    A.readFromFile(fin);  // Matrix A
    B.readFromFile(fin);  // Matrix B
    fin.close();          // Close file

    // Display original matrices
    cout << "\nMatrix A:\n";
    A.display();

    cout << "\nMatrix B:\n";
    B.display();

    // Add Matrices: (A + B)
    cout << "\nA + B:\n";
    (A + B).display();

    // Mulitply Matrices: (A * B)
    cout << "\nA * B:\n";
    (A * B).display();

    // Compute and display sum of the diagonals for matrix A
    cout << "\n--- Diagonal Sums for Matrix A ---";
    A.sumOfDiagonals();

    // Swap rows 0 and 1 and display new matrix
    cout << "\nAfter swapping rows 0 and 1:\n";
    Matrix swappedRows = swapRows(A, 0, 1);
    swappedRows.display();

    // Swap columns 0 and 1 and display new matrix
    cout << "\nAfter swapping columns 0 and 1:\n";
    Matrix swappedCols = swapColumns(A, 0, 1);
    swappedCols.display();

    // Update a specific element: (0,0) --> 100
    cout << "\nAfter updating element (0,0) to 100:\n";
    Matrix updated = updateValue(A, 0, 0, 100);
    updated.display();

    return 0;
}
