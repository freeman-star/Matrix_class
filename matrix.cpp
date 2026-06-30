#pragma once
#include "matrix.h"

namespace math{

    Matrix::Matrix(const std::vector<std::vector<double>>& data) : data_(data), rows_(data.size()), cols_(data.empty() ? 0 : data[0].size()) {}// Constructor to initialize matrix with given data

    int Matrix::getRows() const {// Get the number of rows in the matrix
        return rows_;
    }

    int Matrix::getCols() const {// Get the number of columns in the matrix
        return cols_;
    }

    double Matrix::get(int row, int col) const {// Get the value at specified row and column
        if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
            throw std::out_of_range("Index out of bounds");
        }
        return data_[row][col];
    }

    void Matrix::set(int row, int col, double value) {// Set the value at specified row and column
        if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
            throw std::out_of_range("Index out of bounds");
        }
        data_[row][col] = value;
    }

    Matrix operator+(const Matrix& lhs, const Matrix& rhs) {// Overload the addition operator for matrix addition
        if (lhs.getRows() != rhs.getRows() || lhs.getCols() != rhs.getCols()) {
            throw std::invalid_argument("Matrices must have the same dimensions for addition");
        }
        std::vector<std::vector<double>> result(lhs.getRows(), std::vector<double>(lhs.getCols()));// Create a result matrix with the same dimensions
        for (int i = 0; i < lhs.getRows(); ++i) {
            for (int j = 0; j < lhs.getCols(); ++j) {
                result[i][j] = lhs.get(i, j) + rhs.get(i, j);
            }
        }
        return Matrix(result);
    }

    Matrix operator-(const Matrix& lhs, const Matrix& rhs) {// Overload the subtraction operator for matrix subtraction
        if (lhs.getRows() != rhs.getRows() || lhs.getCols() != rhs.getCols()) {
            throw std::invalid_argument("Matrices must have the same dimensions for subtraction");
        }
        std::vector<std::vector<double>> result(lhs.getRows(), std::vector<double>(lhs.getCols()));// Create a result matrix with the same dimensions
        for (int i = 0; i < lhs.getRows(); ++i) {
            for (int j = 0; j < lhs.getCols(); ++j) {
                result[i][j] = lhs.get(i, j) - rhs.get(i, j);
            }
        }
        return Matrix(result);
    }

    Matrix operator*(const Matrix& lhs, const Matrix& rhs) {// Overload the multiplication operator for matrix multiplication
        if (lhs.getCols() != rhs.getRows()) {
            throw std::invalid_argument("Number of columns of the first matrix must equal the number of rows of the second matrix for multiplication");
        }
        std::vector<std::vector<double>> result(lhs.getRows(), std::vector<double>(rhs.getCols(), 0.0));
        for (int i = 0; i < lhs.getRows(); ++i) {
            for (int j = 0; j < rhs.getCols(); ++j) {
                for (int k = 0; k < lhs.getCols(); ++k) {
                    result[i][j] += lhs.get(i, k) * rhs.get(k, j);
                }
            }
        }
        return Matrix(result);
    }
    std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {// Overload the output stream operator for printing the matrix
        for (int i = 0; i < matrix.getRows(); ++i) {
            for (int j = 0; j < matrix.getCols(); ++j) {
                os << matrix.get(i, j) << " ";
            }
            os << std::endl;
        }
        return os;
    }
    std::istream& operator>>(std::istream& is, Matrix& matrix) {// Overload the input stream operator for reading matrix data
        for (int i = 0; i < matrix.getRows(); ++i) {
            for (int j = 0; j < matrix.getCols(); ++j) {
                double value;
                is >> value;
                matrix.set(i, j, value);
            }
        }
        return is;
    }
    Matrix& Matrix::operator+=(const Matrix& rhs) { //Overload the addition assignment operator for matrix addition
        if (rows_ != rhs.getRows() || cols_ != rhs.getCols()) {
            throw std::invalid_argument("Matrices must have the same dimensions for addition");
        }
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                data_[i][j] += rhs.get(i, j); // Adds the corresponding elements of the right-hand side matrix to the current matrix
            }
        }
        return *this;
    }

    Matrix& Matrix::operator-=(const Matrix& rhs) { //Overload the subtraction assignment operator for matrix subtraction
        if (rows_ != rhs.getRows() || cols_ != rhs.getCols()) {
            throw std::invalid_argument("Matrices must have the same dimensions for subtraction");
        }
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                data_[i][j] -= rhs.get(i, j);
            }
        }
        return *this;
    }
    Matrix& Matrix::operator*=(double scalar) { //Overload the multiplication assignment operator for scalar multiplication
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                data_[i][j] *= scalar; // Multiplies every number by the scalar
            }
        }
        return *this;
    }
}
