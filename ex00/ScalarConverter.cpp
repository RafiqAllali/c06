#include "ScalarConverter.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <climits>
#include <cmath>
// #include <cerrno>
#include <iomanip>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter& other) { (void)other; }
ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other) 
{
    (void)other;
    return *this; 
}
ScalarConverter::~ScalarConverter() {}

static bool is_char(const std::string& s)
{
    return (s.length() == 3 && s[0] == '\'' && s[2] == '\'') || (s.length() == 1 && !std::isdigit(s[0]));
}

static bool is_int(const std::string& s) 
{
    size_t i = (s[0] == '+' || s[0] == '-') ? 1 : 0;
    if (i >= s.length())
        return false;
    while (i < s.length()) {
        if (!std::isdigit(s[i]))
            return false;
        i++;
    }
    return (true);
}

static bool is_float(const std::string& s)
{
    return (s == "nanf" || s == "+inff" || s == "-inff" || (s.length() > 1 && s[s.length() - 1] == 'f'));
}

static bool is_double(const std::string& s) 
{
    return (s == "nan" || s == "+inf" || s == "-inf" || s.find('.') != std::string::npos);
}

int check_overflow(const std::string& literal)
{
    if (!is_int(literal))
        return 0;
    char* end;
    long val = std::strtol(literal.c_str(), &end, 10);
    return (val > INT_MAX || val < INT_MIN ) ? 1 : 0;
}

void parse_the_string(const std::string& literal)
{
    if (literal.empty())
        throw std::invalid_argument("Empty string provided");
    if (!is_char(literal) && !is_int(literal) && !is_float(literal) && !is_double(literal))
        throw std::invalid_argument("Invalid literal format");
    if (check_overflow(literal))
        throw std::overflow_error("Invalid input or overflow detected");
}

static char to_char(const std::string& s)
{
    return (s.length() == 3) ? s[1] : s[0];
}

static int to_int(const std::string& s)
{
    return (std::atoi(s.c_str()));
}

static float to_float(const std::string& s)
{
    std::string clean = (s.length() > 0 && s[s.length() - 1] == 'f') ? s.substr(0, s.length() - 1) : s;
    return (static_cast<float>(std::atof(clean.c_str())));
}

static double to_double(const std::string& s)
{
    return std::atof(s.c_str());
}

static bool valid_char_from_int(int v)
{
    return v >= CHAR_MIN && v <= CHAR_MAX;
}

static bool valid_char_from_double(double v)
{
    return !(std::isnan(v) || std::isinf(v) || v < CHAR_MIN || v > CHAR_MAX || v != static_cast<double>(static_cast<int>(v)));
}

static bool valid_int_from_double(double v)
{
    return !(std::isnan(v) || std::isinf(v) || v > INT_MAX || v < INT_MIN);
}

static void print_char(char c, bool ok) 
{
    std::cout << "char: ";
    if (!ok)
        std::cout << "impossible";
    else if (c < 32 || c > 126)
        std::cout << "Non displayable";
    else
        std::cout << "'" << c << "'";
    std::cout << std::endl;
}

static void print_int(int i, bool ok)
{
    std::cout << "int: " << (ok ? "" : "impossible");
    if (ok)
        std::cout << i;
    std::cout << std::endl;
}

static void print_float(float f)
{
    std::cout << "float: ";
    if (std::isnan(f))
        std::cout << "nanf";
    else if (std::isinf(f))
        std::cout << (f > 0 ? "+inff" : "-inff");
    else 
        std::cout << std::fixed << std::setprecision(1) << f << "f";
    std::cout << std::endl;
}

static void print_double(double d) 
{
    std::cout << "double: ";
    if (std::isnan(d))
        std::cout << "nan";
    else if (std::isinf(d))
        std::cout << (d > 0 ? "+inf" : "-inf");
    else
        std::cout << std::fixed << std::setprecision(1) << d;
    std::cout << std::endl;
}

static void print_all_impossible() 
{
    std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible\n";
}

static void handle_char(const std::string& literal)
{
    char c = to_char(literal);
    print_char(c, true);
    print_int(static_cast<int>(c), true);
    print_float(static_cast<float>(c));
    print_double(static_cast<double>(c));
}

static void handle_int(const std::string& literal)
{
    int i = to_int(literal);
    bool c_ok = valid_char_from_int(i);
    print_char(c_ok ? static_cast<char>(i) : 0, c_ok);
    print_int(i, true);
    print_float(static_cast<float>(i));
    print_double(static_cast<double>(i));
}

static void handle_float(const std::string& literal)
{
    float f = to_float(literal);
    bool c_ok = valid_char_from_double(f);
    bool i_ok = valid_int_from_double(f);
    print_char(c_ok ? static_cast<char>(f) : 0, c_ok);
    print_int(i_ok ? static_cast<int>(f) : 0, i_ok);
    print_float(f);
    print_double(static_cast<double>(f));
}

static void handle_double(const std::string& literal)
{
    double d = to_double(literal);
    bool c_ok = valid_char_from_double(d);
    bool i_ok = valid_int_from_double(d);
    print_char(c_ok ? static_cast<char>(d) : 0, c_ok);
    print_int(i_ok ? static_cast<int>(d) : 0, i_ok);
    print_float(static_cast<float>(d));
    print_double(d);
}

void ScalarConverter::convert(const std::string& literal)
{
    try 
    {
        parse_the_string(literal);
        
        if (is_char(literal))
            handle_char(literal);
        else if (is_int(literal))
            handle_int(literal);
        else if (is_float(literal))
            handle_float(literal);
        else if (is_double(literal))
            handle_double(literal);
        else 
            throw std::invalid_argument("Unknown type");
    }
    catch (const std::invalid_argument& e)
    {
        std::cerr << "Invalid Argument Error: " << e.what() << std::endl;
        print_all_impossible();
    }
    catch (const std::overflow_error& e) 
    {
        std::cerr << "Overflow Error: " << e.what() << std::endl;
        print_all_impossible();
    }
    catch (const std::exception& e) 
    {
        std::cerr << "Error: " << e.what() << std::endl;
        print_all_impossible();
    }
}