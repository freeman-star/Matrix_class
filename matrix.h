#pragma once
#include <vector>
#include <iostream>
namespace math{
    
    class Matrix{// Represents a mathematical matrix
    private:// Internal storage for matrix data
        std::vector<std::vector<double>> data_;// 2D vector to store matrix elements
        int rows_;
        int cols_;
    public:
        
        Matrix(const std::vector<std::vector<double>>& data);// Constructor to initialize matrix with given data
        int getRows() const;
        int getCols() const;
        double get(int row, int col) const;// Get the value at specified row and column
        void set(int row, int col, double value);
        friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix);// Overload the output stream operator for printing the matrix
        friend std::istream& operator>>(std::istream& is, Matrix& matrix);// Overload the input stream operator for reading matrix data
        Matrix& operator+=(const Matrix& rhs);// Overload the addition assignment operator for matrix addition
        Matrix& operator-=(const Matrix& rhs);// Overload the subtraction assignment operator for matrix subtraction
        Matrix& operator*=(double scalar);// Overload the multiplication assignment operator for scalar multiplication
    
    };
    Matrix operator+(const Matrix& lhs, const Matrix& rhs);// Overload the addition operator for matrix addition
    Matrix operator-(const Matrix& lhs, const Matrix& rhs);// Overload the subtraction operator for matrix subtraction
    Matrix operator*(const Matrix& lhs, const Matrix& rhs);// Overload the multiplication operator for matrix multiplication
}