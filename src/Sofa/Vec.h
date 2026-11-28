#ifndef MSOFA_VEC_H
#define MSOFA_VEC_H

#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>
#include <type_traits>

namespace sofa {
namespace defaulttype {

// Pass NOINIT only in performance-sensitive code that immediately fills every
// component. The normal constructor deliberately initializes the vector to 0.
enum NoInit { NOINIT };

template <int N, typename RealT = double>
class Vec {
public:
    typedef RealT Real;
    enum { total_size = N, spatial_dimensions = N };

    Vec() : elems{} {}
    explicit Vec(NoInit) {}

    template <typename... Args,
              typename std::enable_if<sizeof...(Args) == N, int>::type = 0>
    explicit Vec(Args... values)
        : elems{static_cast<Real>(values)...} {}

    template <typename Other>
    Vec(const Vec<N, Other>& other) {
        for (int i = 0; i < N; ++i) elems[i] = static_cast<Real>(other[i]);
    }

    static int size() { return N; }

    Real& operator[](int i) { return elems[i]; }
    const Real& operator[](int i) const { return elems[i]; }
    Real& operator()(int i) { return elems[i]; }
    const Real& operator()(int i) const { return elems[i]; }

    Real* data() { return elems; }
    const Real* data() const { return elems; }
    Real* begin() { return elems; }
    const Real* begin() const { return elems; }
    Real* end() { return elems + N; }
    const Real* end() const { return elems + N; }

    void clear() { fill(Real(0)); }
    void fill(Real value) { std::fill(begin(), end(), value); }

    template <typename Other>
    Vec& operator=(const Vec<N, Other>& other) {
        for (int i = 0; i < N; ++i) elems[i] = static_cast<Real>(other[i]);
        return *this;
    }

    Vec operator+(const Vec& other) const {
        Vec result(NOINIT);
        for (int i = 0; i < N; ++i) result[i] = elems[i] + other[i];
        return result;
    }

    Vec operator-(const Vec& other) const {
        Vec result(NOINIT);
        for (int i = 0; i < N; ++i) result[i] = elems[i] - other[i];
        return result;
    }

    Vec operator-() const {
        Vec result(NOINIT);
        for (int i = 0; i < N; ++i) result[i] = -elems[i];
        return result;
    }

    Vec operator*(Real factor) const {
        Vec result(NOINIT);
        for (int i = 0; i < N; ++i) result[i] = elems[i] * factor;
        return result;
    }

    Vec operator/(Real factor) const {
        Vec result(NOINIT);
        for (int i = 0; i < N; ++i) result[i] = elems[i] / factor;
        return result;
    }

    Vec& operator+=(const Vec& other) {
        for (int i = 0; i < N; ++i) elems[i] += other[i];
        return *this;
    }

    Vec& operator-=(const Vec& other) {
        for (int i = 0; i < N; ++i) elems[i] -= other[i];
        return *this;
    }

    Vec& operator*=(Real factor) {
        for (int i = 0; i < N; ++i) elems[i] *= factor;
        return *this;
    }

    Vec& operator/=(Real factor) {
        for (int i = 0; i < N; ++i) elems[i] /= factor;
        return *this;
    }

    Real dot(const Vec& other) const {
        Real result = Real(0);
        for (int i = 0; i < N; ++i) result += elems[i] * other[i];
        return result;
    }

    // Kept as a compact alias because the teaching code uses both notations.
    Real operator*(const Vec& other) const { return dot(other); }

    Real norm2() const { return dot(*this); }
    Real norm() const { return static_cast<Real>(std::sqrt(norm2())); }

    Real normalize() {
        const Real length = norm();
        if (length != Real(0)) *this /= length;
        return length;
    }

    Vec cross(const Vec& other) const {
        static_assert(N == 3, "cross() is defined only for 3D vectors");
        return Vec(elems[1] * other[2] - elems[2] * other[1],
                   elems[2] * other[0] - elems[0] * other[2],
                   elems[0] * other[1] - elems[1] * other[0]);
    }

    bool operator==(const Vec& other) const {
        return std::equal(begin(), end(), other.begin());
    }
    bool operator!=(const Vec& other) const { return !(*this == other); }

    bool operator<(const Vec& other) const {
        return std::lexicographical_compare(begin(), end(),
                                            other.begin(), other.end());
    }

protected:
    // Keep this class to one plain array: libmicroSofaImpl exchanges Vec values
    // with the executable, so its binary layout is part of the interface.
    Real elems[N];
};

template <int N, typename Real>
Vec<N, Real> operator*(Real factor, const Vec<N, Real>& vector) {
    return vector * factor;
}

// Matrix rows historically use this type. It intentionally has the exact same
// data layout as Vec but skips zero-initialization.
template <int N, typename RealT = double>
class VecNoInit : public Vec<N, RealT> {
public:
    VecNoInit() : Vec<N, RealT>(NOINIT) {}
    VecNoInit(const Vec<N, RealT>& other) : Vec<N, RealT>(other) {}

    template <typename Other>
    VecNoInit& operator=(const Vec<N, Other>& other) {
        Vec<N, RealT>::operator=(other);
        return *this;
    }
};

template <int N, typename Real>
std::istream& operator>>(std::istream& input, Vec<N, Real>& vector) {
    for (int i = 0; i < N; ++i) input >> vector[i];
    return input;
}

template <int N, typename Real>
std::ostream& operator<<(std::ostream& output, const Vec<N, Real>& vector) {
    for (int i = 0; i < N; ++i) {
        if (i != 0) output << ' ';
        output << vector[i];
    }
    return output;
}

} // namespace defaulttype
} // namespace sofa

#endif
