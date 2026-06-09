#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

class big_integer {
private:
    std::string value;

public:
    
    big_integer(std::string str) : value(std::move(str)) {}

   
    big_integer(big_integer&& other) noexcept : value(std::move(other.value)) {
        
    }

   
    big_integer& operator=(big_integer&& other) noexcept {
        if (this != &other) {
            value = std::move(other.value);
        }
        return *this;
    }

  
    big_integer(const big_integer& other) = default;
    big_integer& operator=(const big_integer& other) = default;

    
    big_integer operator+(const big_integer& other) const {
        std::string result = "";
        int i = value.length() - 1;
        int j = other.value.length() - 1;
        int carry = 0;

        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;
            if (i >= 0) sum += value[i--] - '0';
            if (j >= 0) sum += other.value[j--] - '0';

            result += std::to_string(sum % 10);
            carry = sum / 10;
        }

        std::reverse(result.begin(), result.end());
        return big_integer(result);
    }

   
    big_integer operator*(int multiplier) const {
        if (multiplier == 0) return big_integer("0");
        if (multiplier == 1) return *this;

        std::string result = "";
        int carry = 0;

       
        for (int i = value.length() - 1; i >= 0; --i) {
            long long current = (value[i] - '0') * 1LL * multiplier + carry;
            result += std::to_string(current % 10);
            carry = current / 10;
        }

        while (carry) {
            result += std::to_string(carry % 10);
            carry /= 10;
        }

        std::reverse(result.begin(), result.end());
        return big_integer(result);
    }

   
    friend std::ostream& operator<<(std::ostream& os, const big_integer& bi) {
        os << bi.value;
        return os;
    }
};

int main() {
  
    auto number1 = big_integer("114575");
    auto number2 = big_integer("78524");

   
    auto result = number1 + number2;
    std::cout << "Addition: " << result << std::endl; 

   
    auto number3 = big_integer("123");
    auto multiplied = number3 * 15;
    std::cout << "Multiplication: " << multiplied << std::endl;

    return 0;
}