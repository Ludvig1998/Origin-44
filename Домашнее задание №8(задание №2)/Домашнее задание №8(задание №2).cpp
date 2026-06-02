
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cmath>


class big_integer;
template <typename T>
T Converting_string(const std::string& numbers) {
    T result = 0;
    size_t size = numbers.size();
    for (size_t i = 0; i < size; ++i) {
        char ch = numbers[i];
        if (ch < '0' || ch > '9') throw std::invalid_argument("Invalid digit");
        auto digit = ch - '0';
        auto power = std::pow(10, size - i - 1);  
        result += digit * power;
    }
    return result;
}

template <>
big_integer Converting_string<big_integer>(const std::string& numbers);

class big_integer
{
private:
     std::string number;

     static std::string add_strings(const std::string& a, const std::string& b) {
         std::string res;
         int carry = 0;
         int i = (int)a.size() - 1, j = (int)b.size() - 1;
         while (i >= 0 || j >= 0 || carry) {
             int sum = carry;
             if (i >= 0) sum += a[i--] - '0';
             if (j >= 0) sum += b[j--] - '0';
             res.push_back(static_cast<char>(sum % 10 + '0'));
             carry = sum / 10;
         }
         std::reverse(res.begin(), res.end());
         return res;
     }

     static std::string multiply_by_digit(const std::string& a, int digit) {
         if (digit == 0 || a == "0") return "0";
         std::string res;
         int carry = 0;
         for (int i = (int)a.size() - 1; i >= 0; --i) {
             int prod = (a[i] - '0') * digit + carry;
             res.push_back(static_cast<char>(prod % 10 + '0'));
             carry = prod / 10;
         }
         if (carry) res.push_back(static_cast<char>(carry + '0'));
         std::reverse(res.begin(), res.end());
         return res;
     }
public:
    big_integer() = default;
    template <typename T>
    friend T Converting_string(const std::string&);
    big_integer(const std::string& big_number)
    {
        number = big_number;
        
    }
    big_integer(big_integer&& other) noexcept 
    {
        number = std::move(other.number);
        
       
    }

    big_integer& operator=(big_integer&& other) noexcept
    {
        number = std::move(other.number);
    
       return *this;
    }

    big_integer operator*(int other) const 
    {
        big_integer result;
        result.number = multiply_by_digit(number, other);
        return result;
    }


    big_integer operator+(const big_integer& other) const 
    {
        big_integer result;
        result.number = add_strings(number, other.number);
        return result;
    }
    friend std::ostream& operator<<(std::ostream& os, const big_integer& bi) 
    {
        os << bi.number;
        return os;
    }
    big_integer(const big_integer& other) = default;
    big_integer& operator=(const big_integer& other) = default;
    ~big_integer() = default;
};
template <>
big_integer Converting_string<big_integer>(const std::string& numbers)
{
    return big_integer(numbers);
}

int main()
{
    auto number1 = big_integer("114575");
    auto number2 = big_integer("78524");
    auto result = number1 + number2;
    auto result2 = number1 * 3 ;
    std::cout << result << std::endl;  
    std::cout << result2 << std::endl;
    auto number3 = std::move(number1);   
    std::cout << number3 << std::endl;  
    auto number4(std::move(number2));
    std::cout << number4 << std::endl;

    big_integer a("6459134876312645915375645915243562819842157684951435975462712564565467216417897215674812546818645");
    big_integer b("5643269487");
    big_integer product = a + b;
    big_integer summ = a * 132;
    std::cout << "Addition:" << product << std::endl;
    std::cout << "Sum:" << summ << std::endl;
    return 0;
}


