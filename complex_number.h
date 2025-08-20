#ifndef BINARY_TREE_COMPLEX_NUMBER_H
#define BINARY_TREE_COMPLEX_NUMBER_H

#include <cmath>
#include <iostream>
#include <sstream>

class ComplexNumber 
{
private:
    double real;
    double imag;

public:
    ComplexNumber(double r = 0.0, double i = 0.0) : real(r), imag(i) {}

    double getReal() const { return real; }
    double getImag() const { return imag; }

    bool operator==(const ComplexNumber& other) const 
    {
        const double eps = 1e-10;
        return std::abs(real - other.real) < eps && std::abs(imag - other.imag) < eps;
    }

    bool operator!=(const ComplexNumber& other) const 
    {
        return !(*this == other);
    }

    bool operator<(const ComplexNumber& other) const 
    {
        if (real != other.real) return real < other.real;
        return imag < other.imag;
    }

    ComplexNumber operator+(const ComplexNumber& other) const 
    {
        return ComplexNumber(real + other.real, imag + other.imag);
    }

    ComplexNumber operator-(const ComplexNumber& other) const 
    {
        return ComplexNumber(real - other.real, imag - other.imag);
    }

    ComplexNumber operator*(const ComplexNumber& other) const 
    {
        return ComplexNumber(real * other.real - imag * other.imag, real * other.imag + imag * other.real);
    }

    double magnitude() const
    {
        return sqrt(real * real + imag * imag);
    }

    friend std::ostream& operator<<(std::ostream& os, const ComplexNumber& cn) 
    {
        os << cn.real;
        if (cn.imag >= 0) os << "+";
        os << cn.imag << "i";
        return os;
    }
};

#endif