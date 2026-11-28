#ifndef MSOFA_MAT_H
#define MSOFA_MAT_H

#include <Sofa/Vec.h>

#include <algorithm>
#include <cmath>
#include <ostream>
#include <type_traits>

namespace sofa {
namespace defaulttype {

template <int Rows, int Columns, typename RealT> class Mat;

template <int Size, typename Real>
Real invertMatrix(Mat<Size, Size, Real>& inverse,
                  const Mat<Size, Size, Real>& matrix);

template <int Rows, int Columns, typename RealT = double>
class Mat {
public:
    typedef RealT Real;
    typedef Vec<Columns, Real> Line;
    typedef VecNoInit<Columns, Real> LineNoInit;
    typedef Vec<Rows, Real> Col;
    enum { N = Rows * Columns };

    Mat() { clear(); }
    explicit Mat(NoInit) {}
    explicit Mat(Real value) { fill(value); }

    template <typename... Lines,
              typename std::enable_if<sizeof...(Lines) == Rows, int>::type = 0>
    explicit Mat(const Lines&... lines) {
        const Line values[Rows] = {Line(lines)...};
        for (int row = 0; row < Rows; ++row) elems[row] = values[row];
    }

    template <typename Other>
    Mat(const Mat<Rows, Columns, Other>& other) {
        for (int row = 0; row < Rows; ++row) elems[row] = other[row];
    }

    LineNoInit& operator[](int row) { return elems[row]; }
    const LineNoInit& operator[](int row) const { return elems[row]; }
    Real& operator()(int row, int column) { return elems[row][column]; }
    const Real& operator()(int row, int column) const {
        return elems[row][column];
    }

    void clear() { fill(Real(0)); }
    void fill(Real value) {
        for (int row = 0; row < Rows; ++row) elems[row].fill(value);
    }

    void identity() {
        static_assert(Rows == Columns, "identity() requires a square matrix");
        clear();
        for (int i = 0; i < Rows; ++i) elems[i][i] = Real(1);
    }

    Mat<Columns, Rows, Real> transpose() const {
        Mat<Columns, Rows, Real> result(NOINIT);
        for (int row = 0; row < Rows; ++row)
            for (int column = 0; column < Columns; ++column)
                result[column][row] = elems[row][column];
        return result;
    }

    template <int ResultColumns>
    Mat<Rows, ResultColumns, Real>
    operator*(const Mat<Columns, ResultColumns, Real>& other) const {
        Mat<Rows, ResultColumns, Real> result;
        for (int row = 0; row < Rows; ++row)
            for (int column = 0; column < ResultColumns; ++column)
                for (int k = 0; k < Columns; ++k)
                    result[row][column] += elems[row][k] * other[k][column];
        return result;
    }

    Col operator*(const Line& vector) const {
        Col result;
        for (int row = 0; row < Rows; ++row)
            result[row] = elems[row].dot(vector);
        return result;
    }

    Line multTranspose(const Col& vector) const {
        Line result;
        for (int row = 0; row < Rows; ++row)
            for (int column = 0; column < Columns; ++column)
                result[column] += elems[row][column] * vector[row];
        return result;
    }

    template <int ResultColumns>
    Mat<Columns, ResultColumns, Real>
    multTranspose(const Mat<Rows, ResultColumns, Real>& other) const {
        return transpose() * other;
    }

    Mat operator+(const Mat& other) const {
        Mat result(NOINIT);
        for (int row = 0; row < Rows; ++row)
            result[row] = elems[row] + other[row];
        return result;
    }

    Mat operator-(const Mat& other) const {
        Mat result(NOINIT);
        for (int row = 0; row < Rows; ++row)
            result[row] = elems[row] - other[row];
        return result;
    }

    Mat operator*(Real factor) const {
        Mat result(NOINIT);
        for (int row = 0; row < Rows; ++row) result[row] = elems[row] * factor;
        return result;
    }

    Mat operator/(Real factor) const {
        Mat result(NOINIT);
        for (int row = 0; row < Rows; ++row) result[row] = elems[row] / factor;
        return result;
    }

    Mat& operator+=(const Mat& other) {
        for (int row = 0; row < Rows; ++row) elems[row] += other[row];
        return *this;
    }

    Mat& operator-=(const Mat& other) {
        for (int row = 0; row < Rows; ++row) elems[row] -= other[row];
        return *this;
    }

    Mat& operator*=(Real factor) {
        for (int row = 0; row < Rows; ++row) elems[row] *= factor;
        return *this;
    }

    Mat& operator/=(Real factor) {
        for (int row = 0; row < Rows; ++row) elems[row] /= factor;
        return *this;
    }

    Real invert(Mat& inverse) const {
        static_assert(Rows == Columns, "invert() requires a square matrix");
        return invertMatrix(inverse, *this);
    }

private:
    // Rows are contiguous and contain no metadata. This preserves the layout
    // used by the provided binary implementation library.
    LineNoInit elems[Rows];
};

template <int Rows, int Columns, typename Real>
Mat<Rows, Columns, Real> operator*(Real factor,
                                  const Mat<Rows, Columns, Real>& matrix) {
    return matrix * factor;
}

// A single readable Gauss-Jordan implementation replaces several long,
// duplicated special cases from the historical SOFA header.
template <int Size, typename Real>
Real invertMatrix(Mat<Size, Size, Real>& inverse,
                  const Mat<Size, Size, Real>& matrix) {
    Mat<Size, Size, Real> work(matrix);
    inverse.identity();
    Real determinant = Real(1);

    for (int column = 0; column < Size; ++column) {
        int pivotRow = column;
        for (int row = column + 1; row < Size; ++row)
            if (std::abs(work[row][column]) > std::abs(work[pivotRow][column]))
                pivotRow = row;

        const Real pivot = work[pivotRow][column];
        if (std::abs(pivot) <= Real(1e-12)) {
            inverse.clear();
            return Real(0);
        }

        if (pivotRow != column) {
            std::swap(work[pivotRow], work[column]);
            std::swap(inverse[pivotRow], inverse[column]);
            determinant = -determinant;
        }

        determinant *= pivot;
        work[column] /= pivot;
        inverse[column] /= pivot;

        for (int row = 0; row < Size; ++row) {
            if (row == column) continue;
            const Real factor = work[row][column];
            work[row] -= work[column] * factor;
            inverse[row] -= inverse[column] * factor;
        }
    }
    return determinant;
}

template <int Rows, int Columns, typename Real>
std::ostream& operator<<(std::ostream& output,
                         const Mat<Rows, Columns, Real>& matrix) {
    for (int row = 0; row < Rows; ++row) {
        if (row != 0) output << '\n';
        output << matrix[row];
    }
    return output;
}

} // namespace defaulttype
} // namespace sofa

#endif
