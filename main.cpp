#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Matrix {
private:
    int** data;
    int size;

public:
    // Constructor
    Matrix(int n = 0) : size(n) {
        if (size > 0) {
            data = new int*[size];
            for (int i = 0; i < size; i++) {
                data[i] = new int[size];
                for (int j = 0; j < size; j++) {
                    data[i][j] = 0;
                }
            }
        } else {
            data = nullptr;
        }
    }

    // Copy constructor
    Matrix(const Matrix& other) : size(other.size) {
        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    // Destructor
    ~Matrix() {
        if (data != nullptr) {
            for (int i = 0; i < size; i++) {
                delete[] data[i];
            }
            delete[] data;
        }
    }

    // Assignment operator
    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            // Delete old data
            if (data != nullptr) {
                for (int i = 0; i < size; i++) {
                    delete[] data[i];
                }
                delete[] data;
            }

            // Copy new data
            size = other.size;
            data = new int*[size];
            for (int i = 0; i < size; i++) {
                data[i] = new int[size];
                for (int j = 0; j < size; j++) {
                    data[i][j] = other.data[i][j];
                }
            }
        }
        return *this;
    }

    // Getter for size
    int getSize() const {
        return size;
    }

    // Setter for element
    void setElement(int row, int col, int value) {
        if (row >= 0 && row < size && col >= 0 && col < size) {
            data[row][col] = value;
        }
    }

    // Getter for element
    int getElement(int row, int col) const {
        if (row >= 0 && row < size && col >= 0 && col < size) {
            return data[row][col];
        }
        return 0;
    }

    // Display matrix
    void display() const {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                cout << setw(4) << data[i][j];
            }
            cout << endl;
        }
    }

    // Operator overloading for addition
    Matrix operator+(const Matrix& other) const {
        Matrix result(size);
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                result.data[i][j] = this->data[i][j] + other.data[i][j];
            }
        }
        return result;
    }

    // Operator overloading for multiplication
    Matrix operator*(const Matrix& other) const {
        Matrix result(size);
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                result.data[i][j] = 0;
                for (int k = 0; k < size; k++) {
                    result.data[i][j] += this->data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    // Sum of diagonal elements
    int sumOfDiagonals() const {
        int sum = 0;
        // Main diagonal
        for (int i = 0; i < size; i++) {
            sum += data[i][i];
        }
        // Secondary diagonal
        for (int i = 0; i < size; i++) {
            sum += data[i][size - 1 - i];
        }
        // If matrix has odd size, middle element is counted twice
        if (size % 2 == 1) {
            sum -= data[size/2][size/2];
        }
        return sum;
    }

    // Swap rows (passed by value)
    void swapRows(int row1 = 0, int row2 = 1) {
        if (row1 >= 0 && row1 < size && row2 >= 0 && row2 < size) {
            for (int j = 0; j < size; j++) {
                int temp = data[row1][j];
                data[row1][j] = data[row2][j];
                data[row2][j] = temp;
            }
        }
    }

    // Swap columns
    void swapColumns(int col1 = 0, int col2 = 1) {
        if (col1 >= 0 && col1 < size && col2 >= 0 && col2 < size) {
            for (int i = 0; i < size; i++) {
                int temp = data[i][col1];
                data[i][col1] = data[i][col2];
                data[i][col2] = temp;
            }
        }
    }

    // Update matrix element
    void updateElement(int row = 0, int col = 0, int value = 100) {
        if (row >= 0 && row < size && col >= 0 && col < size) {
            data[row][col] = value;
        }
    }
};

// Function to read matrices from file
void readMatricesFromFile(const string& filename, Matrix& mat1, Matrix& mat2) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return;
    }

    int n;
    file >> n;

    mat1 = Matrix(n);
    mat2 = Matrix(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int value;
            file >> value;
            mat1.setElement(i, j, value);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int value;
            file >> value;
            mat2.setElement(i, j, value);
        }
    }

    file.close();
}

int main() {
    string filename;
    cout << "Enter the filename: ";
    cin >> filename;

    Matrix mat1, mat2;
    readMatricesFromFile(filename, mat1, mat2);

    // Practice 1: Display matrices
    cout << "\nMatrix 1:" << endl;
    mat1.display();
    cout << "\nMatrix 2:" << endl;
    mat2.display();

    // Practice 2: Matrix addition
    cout << "\nMatrix Addition (Matrix 1 + Matrix 2):" << endl;
    Matrix sum = mat1 + mat2;
    sum.display();

    // Practice 3: Matrix multiplication
    cout << "\nMatrix Multiplication (Matrix 1 * Matrix 2):" << endl;
    Matrix product = mat1 * mat2;
    product.display();

    // Practice 4: Sum of diagonal elements
    cout << "\nSum of diagonal elements of Matrix 1: " << mat1.sumOfDiagonals() << endl;
    cout << "Sum of diagonal elements of Matrix 2: " << mat2.sumOfDiagonals() << endl;

    // Practice 5: Swap rows (pass by value)
    cout << "\nMatrix 1 after swapping rows 0 and 1:" << endl;
    Matrix mat1Copy = mat1;  // Create copy
    mat1Copy.swapRows(0, 1);
    mat1Copy.display();

    // Practice 6: Swap columns
    cout << "\nMatrix 2 after swapping columns 0 and 1:" << endl;
    Matrix mat2Copy = mat2;  // Create copy
    mat2Copy.swapColumns(0, 1);
    mat2Copy.display();

    // Practice 7: Update matrix element
    cout << "\nMatrix 1 after updating element at (0, 0) to 100:" << endl;
    Matrix mat1Copy2 = mat1;  // Create copy
    mat1Copy2.updateElement(0, 0, 100);
    mat1Copy2.display();

    return 0;
}
