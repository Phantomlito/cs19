#ifndef _CS19INTEGER_H_
#define _CS19INTEGER_H_

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace cs19 {

struct Integer {
 private:
  // `true` (1) negative, `false` (0) positive
  bool sign = 1;
  std::vector<int> vector_x = {};

  static double abs_val(const Integer& that) {
    if (that.sign == 0) {
      return -static_cast<double>(that);
    } else {
      return static_cast<double>(that);
    }
  }

 public:
  // default constructor
  Integer() : sign(1), vector_x(1, 0) {}

  // string constructor
  Integer(std::string x) {
    size_t i = 0;
    if (x[i] == '-') {
      sign = 0;
      if (x.size() == 1) {
        throw std::invalid_argument("not enough digits");
      }
      i += 1;
    }

    while (i < x.size()) {
      if (std::isdigit(x[i])) {
        vector_x.push_back(x[i] - '0');
      } else {
        throw std::invalid_argument("invalid digit");
      }
      i++;
    }
  }

  // copy constructor
  Integer(const Integer& that) : sign(that.sign), vector_x(that.vector_x) {}

  /* operator overloading */

  operator double() const {
    long double sum = 0;
    double power_counter = 0;
    for (double i = this->vector_x.size(); i > 0; --i) {
      sum += static_cast<double>(vector_x[i - 1] * pow(10, power_counter++));
    }

    if (sign == 0) {
      sum *= -1;
    }

    return sum;
  }

  operator std::string() const {
    std::string str = "";

    if (this->sign == 0) {
      str += '-';
    }

    for (size_t i = 0; i < this->vector_x.size(); ++i) {
      str += (this->vector_x[i] + '0');
    }
    return str;
  }

  Integer operator=(const Integer& that) {
    if (this->vector_x == that.vector_x) {
      return *this;
    }
    this->vector_x = that.vector_x;
    return *this;
  }

  bool operator==(const Integer& that) const { return this->vector_x == that.vector_x; }

  bool operator!=(const Integer& that) { return !(this->vector_x == that.vector_x); }

  Integer operator+(const Integer& that) const {
    Integer sum;

    // default is a zero with sign positive true(1)
    // erase that zero
    sum.vector_x.clear();

    std::vector<int> temp_this = this->vector_x;
    std::vector<int> temp_that = that.vector_x;

    // both Integers have the same sign
    if (this->sign == that.sign) {
      sum.sign = this->sign;

      std::reverse(temp_this.begin(), temp_this.end());
      std::reverse(temp_that.begin(), temp_that.end());

      size_t max_length = std::max(temp_this.size(), temp_that.size());

      int carry_over = 0;

      for (size_t i = 0; i < max_length; ++i) {
        int digit_this = 0;
        int digit_that = 0;

        if (i < temp_this.size()) {
          digit_this = temp_this[i];
        } else {
          digit_this = 0;
        }
        if (i < temp_that.size()) {
          digit_that = temp_that[i];
        } else {
          digit_that = 0;
        }

        int sum_digit = digit_this + digit_that + carry_over;

        carry_over = sum_digit / 10;
        sum.vector_x.push_back(sum_digit % 10);
      }

      if (carry_over > 0) {
        sum.vector_x.push_back(carry_over);
      }
      std::reverse(sum.vector_x.begin(), sum.vector_x.end());
    }

    if (this->sign != that.sign) {
      // positive this plus negative that
      if (this->sign) {
        return *this - (-that);
      } else {
        return that - (-*this);
      }
    }

    return sum;
  }

  Integer operator-(const Integer& that) const {
    Integer sub;

    sub.vector_x.erase(sub.vector_x.begin());  // empty vector
    std::vector<int> top;
    std::vector<int> bottom;

    if (this->sign == 0 && that.sign == 1) {
      sub.sign = 0;
      sub = (-*this + that);
      return sub;
    }

    if (this->sign == 1 && that.sign == 0) {
      sub.sign = 1;
      sub = (*this + -(that));
      return sub;
    }

    if (abs_val(*this) > abs_val(that)) {
      top = this->vector_x;
      bottom = that.vector_x;
      sub.sign = this->sign;
    } else if (abs_val(that) > abs_val(*this)) {
      top = that.vector_x;
      bottom = this->vector_x;
      sub.sign = !that.sign;
    } else if (abs_val(*this) == abs_val(that)) {
      if (this->sign != that.sign) {
        sub = *this + -(that);
        sub.sign = this->sign;
        return sub;
      } else if (this->sign == that.sign) {
        sub.vector_x.push_back(0);
        sub.sign = 1;
        return sub;
      }
    }

    int carry = 0;
    std::reverse(top.begin(), top.end());
    std::reverse(bottom.begin(), bottom.end());

    for (size_t i = 0; i < top.size(); i++) {
      int top_digit = top[i];
      int bottom_digit;
      if (i < bottom.size()) {
        bottom_digit = bottom[i];
      } else {
        bottom_digit = 0;
      }

      int sub_digit = top_digit - bottom_digit - carry;
      if (sub_digit < 0) {
        sub_digit += 10;
        carry = 1;
      } else {
        carry = 0;
      }

      sub.vector_x.push_back(sub_digit);
    }

    while (sub.vector_x.back() == 0 && sub.vector_x.size() > 1) {
      sub.vector_x.pop_back();
    }
    std::reverse(sub.vector_x.begin(), sub.vector_x.end());

    return sub;
  }

  Integer operator*(const Integer& that) const {
    Integer mult;

    mult.vector_x.clear();  // empty vector

    std::vector<int> temp_this = this->vector_x;
    std::vector<int> temp_that = that.vector_x;

    // max digits 99 * 99 = 9801 999 * 99 = 98901
    mult.vector_x.assign(temp_this.size() + temp_that.size(), 0);

    mult.sign = !(this->sign ^ that.sign);

    std::reverse(temp_that.begin(), temp_that.end());
    std::reverse(temp_this.begin(), temp_this.end());

    for (size_t i = 0; i < temp_that.size(); i++) {
      int carry = 0;
      for (size_t j = 0; j < temp_this.size(); j++) {
        int product = mult.vector_x[i + j] + temp_this[j] * temp_that[i] + carry;
        mult.vector_x[i + j] = product % 10;
        carry = product / 10;
      }
      if (carry) {
        mult.vector_x[i + temp_this.size()] += carry;
      }
    }

    while (mult.vector_x.back() == 0 && mult.vector_x.size() > 1) {
      mult.vector_x.pop_back();
    }

    std::reverse(mult.vector_x.begin(), mult.vector_x.end());

    return mult;
  }

  Integer operator-() const {
    Integer negation;

    negation.vector_x = this->vector_x;

    // toggle
    negation.sign = !this->sign;

    return negation;
  }

  auto operator<=>(const Integer& that) const {
    return static_cast<double>(*this) <=> static_cast<double>(that);
  }

  friend std::ostream& operator<<(std::ostream& out, const Integer& that) {
    if (that.sign == 0) {
      out << '-';
    }

    for (size_t i = 0; i < that.vector_x.size(); ++i) {
      out << that.vector_x[i];
    }

    return out;
  }
};  // struct
}  // namespace cs19

#endif
