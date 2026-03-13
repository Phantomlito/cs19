     1	/**
     2	 * @file cs19_integer.h
     3	 *
     4	 * The beginnings of an arbitrary-precision immutable integer type.
     5	 */
     6	
     7	// Don't forget a #define guard
     8	
     9	#ifndef _CS19INTEGER_H_
    10	#define _CS19INTEGER_H_
    11	
    12	#include <algorithm>
    13	#include <cmath>
    14	#include <iostream>
    15	#include <string>
    16	#include <vector>
    17	
    18	namespace cs19 {
    19	
    20	struct Integer {
    21	  // Decide on your data member(s).
    22	  std::string data;
    23	  std::vector<int> vector_x;
    24	
    25	  // Constructors
    26	  Integer() {}
    27	  Integer(const Integer &that) : vector_x(that.vector_x){}
    28	
    29	  Integer(std::string x) {
    30	    for (size_t i = 0; i < x.length(); ++i) {
    31	      this->vector_x.push_back(x[i] - '0');  // ASCII conversion
    32	    }
    33	  }
    34	
    35	  operator double() const {
    36	    double sum = 0;
    37	    double power_counter = 0;
    38	    for (double i = this->vector_x.size(); i > 0; --i) {
    39	      sum += static_cast<double>(
    40	          (vector_x[i - 1] * pow(10, power_counter++)));  // ++ placement finally mattered
    41	    }
    42	    return sum;  // TODO: return the closest approximation to this integer, as a `double`
    43	  }
    44	
    45	  operator std::string() const {
    46	    std::string str = "";
    47	    for (size_t i = 0; i < this->vector_x.size(); ++i) {
    48	      str += (this->vector_x[i] + '0');  // ascii conversion
    49	    }
    50	    return str;  // TODO: return a string containing the digits in this integer
    51	  }
    52	
    53	  Integer operator=(const Integer &that) {
    54	    this->vector_x = that.vector_x;
    55	    return *this;
    56	  }
    57	
    58	  bool operator==(const Integer &that) const { return this->vector_x == that.vector_x; }
    59	
    60	  Integer operator+(const Integer &that) const {
    61	    Integer sum;
    62	    std::vector<int> temp_this = this->vector_x;
    63	    std::vector<int> temp_that = that.vector_x;
    64	
    65	    std::reverse(temp_this.begin(), temp_this.end());
    66	    std::reverse(temp_that.begin(), temp_that.end());
    67	    size_t max_length = std::max(temp_this.size(), temp_that.size());
    68	    // everything in reverse
    69	
    70	    int carry_over = 0;  // first index it should be a carry over of zero
    71	
    72	    for (size_t i = 0; i < max_length; ++i) {  // up to max length
    73	      int digit_this = 0;
    74	      int digit_that = 0;
    75	
    76	      if (i < temp_this.size()) {
    77	        digit_this = temp_this[i];
    78	      } else {
    79	        digit_this = 0;
    80	      }  // when we run out of digits then we are adding zeros; padding
    81	      if (i < temp_that.size()) {
    82	        digit_that = temp_that[i];
    83	      } else {
    84	        digit_that = 0;
    85	      }  // ' '
    86	      int sum_digit = digit_this + digit_that + carry_over;  // making our sum vector
    87	
    88	      carry_over = sum_digit / 10;  // if sum so far happens to be above 10 we'd get max an int of 1
    89	                                    // 0.9 converting to int would be a 0
    90	      sum.vector_x.push_back(sum_digit % 10);  // 9 % 10 = 9 && 10 % 10 = 0
    91	    }
    92	
    93	    // after max_length and we have still have a carry over remaining tac it on
    94	    if (carry_over > 0) {
    95	      sum.vector_x.push_back(carry_over);
    96	    }
    97	    // reverse again to get a final sum.
    98	    std::reverse(sum.vector_x.begin(), sum.vector_x.end());
    99	    return sum;
   100	  }
   101	};  // struct
   102	
   103	}  // namespace cs19
   104	
   105	#endif  // _CS19INTEGER_H_
