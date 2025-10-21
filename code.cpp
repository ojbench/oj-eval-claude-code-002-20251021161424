// Integer 1:
// 实现一个有符号的大整数类，只需支持简单的加减

// Integer 2:
// 实现一个有符号的大整数类，支持加减乘除，并重载相关运算符

// 请不要使用除了以下头文件之外的其它头文件
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

// 请不要使用 using namespace std;

namespace sjtu {
class int2048 {
private:
    std::vector<int> digits;  // Store digits in reverse order (least significant first)
    bool negative;            // Sign flag
    static const int BASE = 1000000000;  // 10^9 for efficient computation
    static const int BASE_DIGITS = 9;    // Number of digits in BASE

public:
    // Constructors
    int2048();
    int2048(long long);
    int2048(const std::string &);
    int2048(const int2048 &);

    // Helper functions
    void normalize();
    int compare(const int2048 &) const;

    // 以下给定函数的形式参数类型仅供参考，可自行选择使用常量引用或者不使用引用
    // 如果需要，可以自行增加其他所需的函数
    // ===================================
    // Integer1
    // ===================================

    // 读入一个大整数
    void read(const std::string &);
    // 输出储存的大整数，无需换行
    void print();

    // 加上一个大整数
    int2048 &add(const int2048 &);
    // 返回两个大整数之和
    friend int2048 add(int2048, const int2048 &);

    // 减去一个大整数
    int2048 &minus(const int2048 &);
    // 返回两个大整数之差
    friend int2048 minus(int2048, const int2048 &);

    // ===================================
    // Integer2
    // ===================================

    int2048 operator+() const;
    int2048 operator-() const;

    int2048 &operator=(const int2048 &);

    int2048 &operator+=(const int2048 &);
    friend int2048 operator+(int2048, const int2048 &);

    int2048 &operator-=(const int2048 &);
    friend int2048 operator-(int2048, const int2048 &);

    int2048 &operator*=(const int2048 &);
    friend int2048 operator*(int2048, const int2048 &);

    int2048 &operator/=(const int2048 &);
    friend int2048 operator/(int2048, const int2048 &);

    int2048 &operator%=(const int2048 &);
    friend int2048 operator%(int2048, const int2048 &);

    friend std::istream &operator>>(std::istream &, int2048 &);
    friend std::ostream &operator<<(std::ostream &, const int2048 &);

    friend bool operator==(const int2048 &, const int2048 &);
    friend bool operator!=(const int2048 &, const int2048 &);
    friend bool operator<(const int2048 &, const int2048 &);
    friend bool operator>(const int2048 &, const int2048 &);
    friend bool operator<=(const int2048 &, const int2048 &);
    friend bool operator>=(const int2048 &, const int2048 &);
};

// Constructors
int2048::int2048() : digits(1, 0), negative(false) {}

int2048::int2048(long long num) : negative(false) {
    if (num < 0) {
        negative = true;
        num = -num;
    }
    if (num == 0) {
        digits.push_back(0);
    } else {
        while (num > 0) {
            digits.push_back(num % BASE);
            num /= BASE;
        }
    }
}

int2048::int2048(const std::string& str) {
    read(str);
}

int2048::int2048(const int2048& other) : digits(other.digits), negative(other.negative) {}

// Helper functions
void int2048::normalize() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
    if (digits.size() == 1 && digits[0] == 0) {
        negative = false;
    }
}

int int2048::compare(const int2048& other) const {
    if (negative && !other.negative) return -1;
    if (!negative && other.negative) return 1;

    int sign = negative ? -1 : 1;

    if (digits.size() != other.digits.size()) {
        return (digits.size() < other.digits.size() ? -sign : sign);
    }

    for (int i = digits.size() - 1; i >= 0; i--) {
        if (digits[i] != other.digits[i]) {
            return (digits[i] < other.digits[i] ? -sign : sign);
        }
    }
    return 0;
}

// Basic operations
void int2048::read(const std::string& str) {
    digits.clear();
    negative = false;

    int start = 0;
    if (str[0] == '-') {
        negative = true;
        start = 1;
    } else if (str[0] == '+') {
        start = 1;
    }

    // Process digits in chunks of BASE_DIGITS
    for (int i = str.length() - 1; i >= start; i -= BASE_DIGITS) {
        int chunk = 0;
        int limit = std::max(start, i - BASE_DIGITS + 1);
        for (int j = limit; j <= i; j++) {
            chunk = chunk * 10 + (str[j] - '0');
        }
        digits.push_back(chunk);
    }

    if (digits.empty()) {
        digits.push_back(0);
        negative = false;
    }

    normalize();
}

void int2048::print() {
    if (negative && (digits.size() > 1 || digits[0] != 0)) {
        std::cout << '-';
    }

    std::cout << digits.back();
    for (int i = digits.size() - 2; i >= 0; i--) {
        printf("%09d", digits[i]);
    }
}

int2048& int2048::add(const int2048& other) {
    if (negative == other.negative) {
        // Same sign: add absolute values
        std::vector<int> result;
        int carry = 0;
        size_t max_size = std::max(digits.size(), other.digits.size());

        for (size_t i = 0; i < max_size || carry; i++) {
            int sum = carry;
            if (i < digits.size()) sum += digits[i];
            if (i < other.digits.size()) sum += other.digits[i];

            result.push_back(sum % BASE);
            carry = sum / BASE;
        }

        digits = result;
    } else {
        // Different signs: subtract smaller from larger
        int cmp = compare(other);
        if (cmp == 0) {
            digits.assign(1, 0);
            negative = false;
        } else if (cmp > 0) {
            // |this| > |other|, subtract other from this
            std::vector<int> result;
            int borrow = 0;

            for (size_t i = 0; i < digits.size(); i++) {
                int diff = digits[i] - borrow;
                if (i < other.digits.size()) diff -= other.digits[i];

                if (diff < 0) {
                    diff += BASE;
                    borrow = 1;
                } else {
                    borrow = 0;
                }

                result.push_back(diff);
            }

            digits = result;
            normalize();
        } else {
            // |this| < |other|, subtract this from other
            std::vector<int> result;
            int borrow = 0;

            for (size_t i = 0; i < other.digits.size(); i++) {
                int diff = other.digits[i] - borrow;
                if (i < digits.size()) diff -= digits[i];

                if (diff < 0) {
                    diff += BASE;
                    borrow = 1;
                } else {
                    borrow = 0;
                }

                result.push_back(diff);
            }

            digits = result;
            negative = !negative;
            normalize();
        }
    }

    return *this;
}

int2048 add(int2048 lhs, const int2048& rhs) {
    return lhs.add(rhs);
}

int2048& int2048::minus(const int2048& other) {
    int2048 temp = other;
    temp.negative = !temp.negative;
    return add(temp);
}

int2048 minus(int2048 lhs, const int2048& rhs) {
    return lhs.minus(rhs);
}

// Operator overloading
int2048 int2048::operator+() const {
    return *this;
}

int2048 int2048::operator-() const {
    int2048 result = *this;
    if (result.digits.size() > 1 || result.digits[0] != 0) {
        result.negative = !result.negative;
    }
    return result;
}

int2048& int2048::operator=(const int2048& other) {
    if (this != &other) {
        digits = other.digits;
        negative = other.negative;
    }
    return *this;
}

int2048& int2048::operator+=(const int2048& other) {
    return add(other);
}

int2048 operator+(int2048 lhs, const int2048& rhs) {
    return lhs.add(rhs);
}

int2048& int2048::operator-=(const int2048& other) {
    return minus(other);
}

int2048 operator-(int2048 lhs, const int2048& rhs) {
    return lhs.minus(rhs);
}

int2048& int2048::operator*=(const int2048& other) {
    // TODO: Implement multiplication
    return *this;
}

int2048 operator*(int2048 lhs, const int2048& rhs) {
    return lhs *= rhs;
}

int2048& int2048::operator/=(const int2048& other) {
    // TODO: Implement division
    return *this;
}

int2048 operator/(int2048 lhs, const int2048& rhs) {
    return lhs /= rhs;
}

int2048& int2048::operator%=(const int2048& other) {
    // TODO: Implement modulo
    return *this;
}

int2048 operator%(int2048 lhs, const int2048& rhs) {
    return lhs %= rhs;
}

std::istream& operator>>(std::istream& is, int2048& obj) {
    std::string str;
    is >> str;
    obj.read(str);
    return is;
}

std::ostream& operator<<(std::ostream& os, const int2048& obj) {
    // TODO: Implement output
    return os;
}

bool operator==(const int2048& lhs, const int2048& rhs) {
    return lhs.compare(rhs) == 0;
}

bool operator!=(const int2048& lhs, const int2048& rhs) {
    return lhs.compare(rhs) != 0;
}

bool operator<(const int2048& lhs, const int2048& rhs) {
    return lhs.compare(rhs) < 0;
}

bool operator>(const int2048& lhs, const int2048& rhs) {
    return lhs.compare(rhs) > 0;
}

bool operator<=(const int2048& lhs, const int2048& rhs) {
    return lhs.compare(rhs) <= 0;
}

bool operator>=(const int2048& lhs, const int2048& rhs) {
    return lhs.compare(rhs) >= 0;
}

} // namespace sjtu