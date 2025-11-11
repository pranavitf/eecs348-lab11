#include "matrix.h"
#include <fstream>
#include <iomanip> // For std::setw
#include <stdexcept> // For error handling

// Default constructor
Matrix::Matrix() : size(0) {}

// Constructor to initialize matrix of size n x n with zeros
Matrix::Matrix(int n) : size(n) {
    data.resize(n, std::vector<int>(n, 0));
}

// --- Getters and Setters ---

int Matrix::getSize() const {
    return size;
}

// Bounds-checked getter
int Matrix::getElement(int r, int c) const {
    if (r < 0 || r >= size || c < 0 || c >= size) {
        throw std::out_of_range("Matrix index out of bounds");
    }
    return data[r][c];
}

// Bounds-checked setter
void Matrix::setElement(int r, int c, int val) {
    if (r < 0 || r >= size || c < 0 || c >= size) {
        throw std::out_of_range("Matrix index out of bounds");
    }
    data[r][c] = val;
}

// --- Practice 1: Read values from file ---
bool Matrix::readMatricesFromFile(const std::string& filename, Matrix& m2) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }

    // Read size N
    file >> this->size;
    m2.size = this->size;

    // Resize both matrices
    this->data.resize(this->size, std::vector<int>(this->size));
    m2.data.resize(m2.size, std::vector<int>(m2.size));

    // Read Matrix 1
    for (int i = 0; i < this->size; ++i) {
        for (int j = 0; j < this->size; ++j) {
            file >> this->data[i][j];
        }
    }

    // Read Matrix 2
    for (int i = 0; i < m2.size; ++i) {
        for (int j = 0; j < m2.size; ++j) {
            file >> m2.data[i][j];
        }
    }

    file.close();
    return true;
}

// --- Practice 1: Display matrix ---
void Matrix::display() const {
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            // Use std::setw for aligned columns
            std::cout << std::setw(5) << data[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

// --- Practice 2: Overload the + operator ---
Matrix Matrix::operator+(const Matrix& other) const {
    if (this->size != other.size) {
        throw std::invalid_argument("Matrices must be the same size to add.");
    }
    
    Matrix result(this->size);
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            result.data[i][j] = this->data[i][j] + other.data[i][j];
        }
    }
    return result;
}

// --- Practice 3: Overload the * operator ---
Matrix Matrix::operator*(const Matrix& other) const {
    if (this->size != other.size) {
        throw std::invalid_argument("Matrices must be the same size to multiply.");
    }

    Matrix result(this->size);
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            int sum = 0;
            for (int k = 0; k < size; ++k) {
                sum += this->data[i][k] * other.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }
    return result;
}

// --- Practice 4: Get diagonal sums ---
void Matrix::getDiagonalSums(int& mainSum, int& secondarySum) const {
    mainSum = 0;
    secondarySum = 0;
    for (int i = 0; i < size; ++i) {
        mainSum += data[i][i]; // Main diagonal
        secondarySum += data[i][size - 1 - i]; // Secondary diagonal
    }
}

// --- Practice 5: Swap matrix rows ---
// m is passed by value, creating a copy 
Matrix swapRows(Matrix m, int r1, int r2) {
    if (r1 < 0 || r1 >= m.getSize() || r2 < 0 || r2 >= m.getSize()) {
        std::cerr << "Error: Invalid row indices for swapping." << std::endl;
        return m; // Return the unmodified copy
    }

    for (int j = 0; j < m.getSize(); ++j) {
        int temp = m.getElement(r1, j);
        m.setElement(r1, j, m.getElement(r2, j));
        m.setElement(r2, j, temp);
    }
    return m; // Return the modified copy
}

// --- Practice 6: Swap matrix columns ---
// m is passed by value, creating a copy
Matrix swapCols(Matrix m, int c1, int c2) {
    if (c1 < 0 || c1 >= m.getSize() || c2 < 0 || c2 >= m.getSize()) {
        std::cerr << "Error: Invalid column indices for swapping." << std::endl;
        return m; // Return the unmodified copy
    }

    for (int i = 0; i < m.getSize(); ++i) {
        int temp = m.getElement(i, c1);
        m.setElement(i, c1, m.getElement(i, c2));
        m.setElement(i, c2, temp);
    }
    return m; // Return the modified copy
}

// --- Practice 7: Update matrix element ---
// m is passed by value, creating a copy
Matrix updateElement(Matrix m, int r, int c, int val) {
    if (r < 0 || r >= m.getSize() || c < 0 || c >= m.getSize()) {
        std::cerr << "Error: Invalid indices for update." << std::endl;
        return m; // Return the unmodified copy
    }
    
    m.setElement(r, c, val);
    return m; // Return the modified copy
}