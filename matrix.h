#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>
#include <string>

class Matrix {
private:
    int size; // Stores the size N for the N x N matrix
    std::vector<std::vector<int>> data; // 2D vector to store matrix elements

public:
    // Default constructor
    Matrix();

    // Constructor to initialize with a specific size
    Matrix(int n);

    // --- Practice 1: Read values from file ---
    // Reads N, this matrix (m1), and a second matrix (m2) from a file
    bool readMatricesFromFile(const std::string& filename, Matrix& m2);

    // --- Practice 1: Display matrix ---
    // Displays the matrix with aligned formatting
    void display() const;

    // --- Operator Overloading ---
    // Practice 2: Overload the + operator 
    Matrix operator+(const Matrix& other) const;

    // Practice 3: Overload the * operator
    Matrix operator*(const Matrix& other) const;

    // --- Practice 4: Get diagonal sums ---
    void getDiagonalSums(int& mainSum, int& secondarySum) const;

    // --- Helper functions for non-member functions ---
    // These allow the non-member functions to interact with the private data
    // while following good OOP (getters/setters)
    int getSize() const;
    int getElement(int r, int c) const;
    void setElement(int r, int c, int val);
};

// --- Non-Member Functions (Practices 5, 6, 7) ---
// These functions take the matrix by value, as specified, so the original is not modified.
// They use default arguments as per the Nov 4 lecture slides .

/**
 * @brief Practice 5: Swaps two rows of a matrix.
 * @param m The matrix to operate on (passed by value).
 * @param r1 The first row index (default: 0).
 * @param r2 The second row index (default: 1).
 * @return A new Matrix object with the rows swapped.
 */
Matrix swapRows(Matrix m, int r1 = 0, int r2 = 1);

/**
 * @brief Practice 6: Swaps two columns of a matrix.
 * @param m The matrix to operate on (passed by value).
 * @param c1 The first column index (default: 0).
 * @param c2 The second column index (default: 1).
 * @return A new Matrix object with the columns swapped.
 */
Matrix swapCols(Matrix m, int c1 = 0, int c2 = 1);

/**
 * @brief Practice 7: Updates a single element in the matrix.
 * @param m The matrix to operate on (passed by value).
 * @param r The row index (default: 0).
 * @param c The column index (default: 0).
 * @param val The new value (default: 100).
 * @return A new Matrix object with the element updated.
 */
Matrix updateElement(Matrix m, int r = 0, int c = 0, int val = 100);

#endif // MATRIX_H