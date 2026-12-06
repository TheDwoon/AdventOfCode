#ifndef HEADER_VEC2
#define HEADER_VEC2
#include <tuple>
#include <ostream>

template<typename T>
struct vec2 {
    T x;
    T y;

    vec2() : x(0), y(0) {

    }

    vec2(T x, T y) : x(x), y(y) {

    }

    static vec2<T> min(const vec2<T>& a, const vec2<T>& b) {
        vec2<T> v;
        v.x = std::min(a.x, b.x);
        v.y = std::min(a.y, b.y);

        return v;
    }

    static vec2<T> max(const vec2<T>& a, const vec2<T>& b) {
        vec2<T> v;
        v.x = std::max(a.x, b.x);
        v.y = std::max(a.y, b.y);

        return v;
    }
    [[nodiscard]]
    T length2() const {
        return x * x + y * y;
    }

    vec2& operator+=(const vec2<T>& other) {
        x += other.x;
        y += other.y;

        return *this;
    }

    vec2& operator+=(const T& other) {
        x += other;
        y += other;

        return *this;
    }

    vec2& operator-=(const vec2<T>& other) {
        x -= other.x;
        y -= other.y;

        return *this;
    }

    vec2& operator*=(const T& other) {
        x *= other;
        y *= other;

        return *this;
    }

    friend vec2<T> operator+(vec2<T> lhs, const vec2<T> &rhs) {
        lhs += rhs;
        return lhs;
    }

    friend vec2<T> operator+(vec2<T> lhs, const T& rhs) {
        lhs += rhs;
        return lhs;
    }

    friend vec2<T> operator-(vec2<T> lhs, const vec2<T> &rhs) {
        lhs -= rhs;
        return lhs;
    }

    friend vec2<T> operator*(vec2<T> lhs, const T& rhs) {
        lhs.x *= rhs;
        lhs.y *= rhs;
        return lhs;
    }

    friend vec2<T> operator*(const T& rhs, vec2<T> lhs) {
        lhs.x *= rhs;
        lhs.y *= rhs;
        return lhs;
    }

    friend T operator*(const vec2<T> &lhs, const vec2<T> &rhs) {
        return lhs.x * rhs.x + lhs.y * rhs.y;
    }

    friend vec2<T> operator/(vec2<T> lhs, const vec2<T>& rhs) {
        lhs.x = lhs.x / rhs.x;
        lhs.y = lhs.y / rhs.y;
        return lhs;
    }

    friend vec2<T> operator/(vec2<T> lhs, const T rhs) {
        lhs.x /= rhs;
        lhs.y /= rhs;
        return lhs;
    }

    friend bool operator<(const vec2<T> &lhs, const vec2<T> &rhs) {
        return std::tie(lhs.y, lhs.x) < std::tie(rhs.y, rhs.x);
    }

    friend bool operator==(const vec2<T> &lhs, const vec2<T> &rhs) {
        return lhs.y == rhs.y && lhs.x == rhs.x;
    }

    friend bool operator!=(const vec2<T> &lhs, const vec2<T> &rhs) {
        return lhs.y != rhs.y || lhs.x != rhs.x;
    }

    friend std::ostream& operator<<(std::ostream& stream, const vec2<T> &v) {
        stream << "(" << v.x << ", " << v.y << ")";
        return stream;
    }
};

template<>
struct std::hash<vec2<int>> {
    auto operator()(const vec2<int> &v) const noexcept {
        return (v.y << 16) ^ v.x;
    }
};

typedef vec2<int> vec2i;
typedef vec2<float> vec2f;
typedef vec2<double> vec2d;
#endif
