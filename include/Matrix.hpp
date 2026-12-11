#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <cmath>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

// forward declaration
template<size_t N, size_t M, typename T>
class Matrix;

// Vector
template<size_t N, typename T = int>
using Vector = Matrix<N, 1, T>;

// Matrix
template<size_t COLUMNS, size_t ROWS = COLUMNS, typename TYPE = int>
class Matrix
{
  private:
    const size_t c = COLUMNS;
    const size_t r = ROWS;
    TYPE         e[COLUMNS * ROWS];

  public:
    Matrix() { std::memset(this->e, 0, COLUMNS * ROWS * sizeof(TYPE)); };

    Matrix(TYPE vals[COLUMNS * ROWS])
    { std::memcpy(this->e, vals, COLUMNS * ROWS * sizeof(TYPE)); };

    Matrix(Matrix&& m);

    Matrix& operator =(const Matrix& r)
    {
        if (this == &r) return *this;
        std::memcpy(this->e, r.e, COLUMNS * ROWS * sizeof(TYPE));
        return *this;
    };

    Matrix& operator =(Matrix&& r)
    {
        if (this == &r) return *this;
        std::memcpy(this->e, r.e, COLUMNS * ROWS * sizeof(TYPE));
        return *this;
    };

    Matrix(const Matrix& r) { std::memcpy(this->e, r.e, COLUMNS * ROWS * sizeof(TYPE)); };

    ~Matrix() {};

    /* accumulator */
    // bool square() const;

    // Matrix& add(const Matrix& o) const;
    // Matrix& sub(const Matrix& o) const;
    // Matrix& scl(const Matrix& o) const;

    /* pure */

    // helper

    /*
     * Return the Matrix len (number of element).
     */
    friend size_t len(const Matrix& m) { return m.r * m.c; };

    /**
     * Matrix shapes.
     */
    typedef enum
    {
        LINE,
        COLUMN,
        SQUARE,
        COMMON,
    } SHAPE;

    /**
     * Return the matrix's shape.
     */
    friend SHAPE shape(const Matrix& m)
    {
        if (m.r == m.c) { return SQUARE; }
        if (m.r == 1) { return LINE; }
        if (m.c == 1) { return COLUMN; }
        return COMMON;
    };

    /**
     * Return true is the Matrix is square.
     */
    friend bool square(const Matrix& m)
    {
        if (m.r == m.c) return true;
        else return false;
    };

    // TODO:
    // friend std::string string(const Matrix& m);

    /**
     * Print the matrice element.
     */
    friend std::ostream& operator <<(std::ostream& out, const Matrix& v)
    {
        for (size_t i = 0; i < v.r; ++i)
        {
            for (size_t j = 0; j < v.c; ++j) { out << v.e[i + j] << " "; }
            out << std::endl;
        }
        return out;
    };

    // 00
    /**
     * Matrix addition.
     */
    friend Matrix add(const Matrix& a, const Matrix& b)
    {
        Matrix c;

        for (size_t i = 0; i < COLUMNS * ROWS; ++i) { c.e[i] = a.e[i] + b.e[i]; }

        return c;
    };

    /**
     * Matrix substraction.
     */
    friend Matrix sub(const Matrix& a, const Matrix& b)
    {
        Matrix c;

        for (size_t i = 0; i < COLUMNS * ROWS; ++i) { c.e[i] = a.e[i] - b.e[i]; }

        return c;
    };

    /**
     * Multiplication by a scalar.
     */
    friend Matrix scl(const Matrix& m, const TYPE s)
    {
        Matrix c;

        for (size_t i = 0; i < COLUMNS * ROWS; ++i) { c.e[i] = m.e[i] * s; }

        return c;
    };

    // 01
    friend Vector<COLUMNS, TYPE>
    linear_combination(std::vector<Vector<COLUMNS, TYPE>>& u, std::vector<TYPE>& coefs)
    {
        Vector<COLUMNS, TYPE> res;

        for (size_t i = 0; i < u.size() && i < coefs.size(); ++i)
        {
            res = add(res, scl(u[i], coefs[i]));
        }

        return res;
    };

    // 02
    friend Vector<COLUMNS, TYPE>
    lerp(const Vector<COLUMNS, TYPE>& u, const Vector<COLUMNS, TYPE>& v, float t)
    { return add(scl(u, 1 - t), scl(v, t)); };

    // 03
    friend TYPE dot(const Vector<COLUMNS, TYPE>& u, const Vector<COLUMNS, TYPE>& v)
    {
        TYPE r = 0;

        for (size_t i = 0; i < COLUMNS; ++i) { r += u.e[i] * v.e[i]; }

        return r;
    };

    // 04
    friend float norm_1(const Vector<COLUMNS, TYPE>& v)
    {
        float r = 0;

        for (size_t i = 0; i < COLUMNS; ++i) { r += std::abs(v.e[i]); }

        return r;
    };

    friend float norm(const Vector<COLUMNS, TYPE>& v)
    {
        float r = 0;

        for (size_t i = 0; i < COLUMNS; ++i) { r += std::pow(v.e[i], 2); }

        return std::pow(r, 0.5);
    };

    friend float norm_inf(const Vector<COLUMNS, TYPE>& v)
    {
        TYPE max = v.e[0];

        for (size_t i = 0; i < COLUMNS; ++i) { max = std::max(max, std::abs(v.e[i])); }

        return static_cast<float>(max);
    };

    // 05
    friend float angle_cos(const Vector<COLUMNS, TYPE>& u, const Vector<COLUMNS, TYPE>& v)
    {
        float d  = dot(u, v);
        float nu = norm(u);
        float nv = norm(v);

        return d / (nu * nv);
    };

    // 06
    friend Vector<3, TYPE> cross(const Vector<3, TYPE>& u, const Vector<3, TYPE>& v);

    // 07
    friend Vector<COLUMNS, TYPE>
    mul_vec(const Matrix<COLUMNS, ROWS, TYPE>& a, const Vector<ROWS, TYPE>& b);

    template<size_t P>
    friend Matrix<COLUMNS, ROWS, TYPE>
    mul_mat(const Matrix<COLUMNS, ROWS, TYPE>& a, const Matrix<ROWS, P, TYPE>& b);

    // 08
    friend Matrix<COLUMNS, COLUMNS, TYPE> trace(const Matrix<COLUMNS, COLUMNS, TYPE>& m);

    // 09
    friend Matrix<ROWS, COLUMNS, TYPE> transpose(const Matrix<COLUMNS, ROWS, TYPE>& m);

    // 10
    friend Matrix row_echelon(const Matrix& m);

    // 11
    friend TYPE determinant(const Matrix& m);

    // 12
    friend Matrix<COLUMNS, COLUMNS, TYPE>* inverse(const Matrix<COLUMNS, COLUMNS, TYPE>& m);

    // 13
    friend size_t rank(const Matrix& m);

    // 14
    // friend Matrix<4, 4, TYPE> projection(float fov, float ratio, float near, float far);
};

#endif
