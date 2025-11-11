#include <iostream>
#include <string>
#include <limits> // Used to clear bad input
#include "matrix.h"

// Helper function to safely get an integer from the user
int getIntInput(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            // Valid integer
            break;
        } else {
            // Bad input (e.g., user typed 'a')
            std::cerr << "Invalid input. Please enter a number." << std::endl;
            std::cin.clear(); // Clear the error flag
            // Discard the rest of the bad input line
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    return value;
}

int main() {
    std::string filename;
    std::cout << "Enter the input file name: ";
    std::cin >> filename;

    try {
        // --- Practice 1: Read and Display ---
        std::cout << "--- Practice 1: Read and Display ---" << std::endl;
        Matrix m1, m2;
        if (!m1.readMatricesFromFile(filename, m2)) {
            return 1; // Exit if file reading failed
        }

        std::cout << "Matrix 1:" << std::endl;
        m1.display();
        std::cout << "\nMatrix 2:" << std::endl;
        m2.display();

        // --- Practice 2: Add Matrices ---
        std::cout << "\n--- Practice 2: Matrix Addition (m1 + m2) ---" << std::endl;
        Matrix m_add = m1 + m2;
        m_add.display();

        // --- Practice 3: Multiply Matrices ---
        std::cout << "\n--- Practice 3: Matrix Multiplication (m1 * m2) ---" << std::endl;
        Matrix m_mult = m1 * m2;
        m_mult.display();

        // --- Practice 4: Diagonal Sums ---
        std::cout << "\n--- Practice 4: Diagonal Sums (Matrix 1) ---" << std::endl;
        int mainSum, secSum;
        m1.getDiagonalSums(mainSum, secSum);
        std::cout << "Main diagonal sum: " << mainSum << std::endl;
        std::cout << "Secondary diagonal sum: " << secSum << std::endl;

        // --- Practice 5: Swap Rows ---
        std::cout << "\n--- Practice 5: Swap Rows (Matrix 1) ---" << std::endl;
        std::cout << "First, testing with default values (rows 0 and 1):" << std::endl;
        Matrix m_swap_rows_default = swapRows(m1);
        m_swap_rows_default.display();
        
        std::cout << "\nNow, enter your own row indices to swap:" << std::endl;
        int r1 = getIntInput("Enter first row index: ");
        int r2 = getIntInput("Enter second row index: ");
        Matrix m_swap_rows_user = swapRows(m1, r1, r2);
        m_swap_rows_user.display();

        // --- Practice 6: Swap Columns ---
        std::cout << "\n--- Practice 6: Swap Columns (Matrix 1) ---" << std::endl;
        std::cout << "First, testing with default values (cols 0 and 1):" << std::endl;
        Matrix m_swap_cols_default = swapCols(m1);
        m_swap_cols_default.display();

        std::cout << "\nNow, enter your own column indices to swap:" << std::endl;
        int c1 = getIntInput("Enter first column index: ");
        int c2 = getIntInput("Enter second column index: ");
        Matrix m_swap_cols_user = swapCols(m1, c1, c2);
        m_swap_cols_user.display();

        // --- Practice 7: Update Element ---
        std::cout << "\n--- Practice 7: Update Element (Matrix 1) ---" << std::endl;
        std::cout << "First, testing with default values (row 0, col 0, value 100):" << std::endl;
        Matrix m_update_default = updateElement(m1);
        m_update_default.display();

        std::cout << "\nNow, enter your own indices and value:" << std::endl;
        int r = getIntInput("Enter row index: ");
        int c = getIntInput("Enter column index: ");
        int val = getIntInput("Enter new value: ");
        Matrix m_update_user = updateElement(m1, r, c, val);
        m_update_user.display();

        // Proof that pass-by-value worked and m1 is unchanged
        std::cout << "\nOriginal Matrix 1 (unchanged):" << std::endl;
        m1.display();

    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}