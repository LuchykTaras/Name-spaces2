#include <iostream>
#include <vector>
#include <stdexcept>
#include <cmath>

namespace Math {
    namespace Fractions {
        class Fraction {
        private:
            int numerator;
            int denominator;
        public:
            Fraction(int num = 0, int den = 1) {
                if (den == 0) throw std::invalid_argument("Denominator cannot be zero");
                numerator = num;
                denominator = den;
            }

            Fraction operator*(const Fraction& other) const {
                return Fraction(numerator * other.numerator,
                    denominator * other.denominator);
            }

            void print() const {
                std::cout << numerator << "/" << denominator << std::endl;
            }
        };
    }

    namespace Algebra {
        class Vector {
        private:
            std::vector<double> data;
        public:
            Vector(std::initializer_list<double> values) : data(values) {}

            double dot(const Vector& other) const {
                if (data.size() != other.data.size())
                    throw std::invalid_argument("Vectors must have the same dimension");
                double result = 0;
                for (size_t i = 0; i < data.size(); ++i)
                    result += data[i] * other.data[i];
                return result;
            }

            void print() const {
                std::cout << "[ ";
                for (double v : data) std::cout << v << " ";
                std::cout << "]" << std::endl;
            }
        };

        class Matrix {
        private:
            std::vector<std::vector<double>> data;
        public:
            Matrix(std::initializer_list<std::vector<double>> rows) : data(rows) {}

            Matrix operator+(const Matrix& other) const {
                if (data.size() != other.data.size() || data[0].size() != other.data[0].size())
                    throw std::invalid_argument("Matrices must have the same dimensions");
                Matrix result = *this;
                for (size_t i = 0; i < data.size(); ++i)
                    for (size_t j = 0; j < data[i].size(); ++j)
                        result.data[i][j] += other.data[i][j];
                return result;
            }

            void print() const {
                for (const auto& row : data) {
                    for (double v : row) std::cout << v << " ";
                    std::cout << std::endl;
                }
            }
        };
    }
}

// Тестування
int main() {
    using namespace Math::Fractions;
    using namespace Math::Algebra;

    Fraction f1(2, 3), f2(3, 4);
    Fraction product = f1 * f2;
    std::cout << "Добуток дробів: ";
    product.print();

    Vector v1{ 1, 2, 3 }, v2{ 4, 5, 6 };
    std::cout << "Скалярний добуток векторів: " << v1.dot(v2) << std::endl;

    Matrix m1{ {1, 2}, {3, 4} };
    Matrix m2{ {5, 6}, {7, 8} };
    Matrix sum = m1 + m2;
    std::cout << "Сума матриць:" << std::endl;
    sum.print();

    return 0;
}
