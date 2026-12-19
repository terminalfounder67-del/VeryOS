#include "Calculator.h"
#include <iostream>
#include <string>
#include <cmath>
#include <exception>
#include <iomanip>
#include <cctype>
using namespace std;
static long double lastAnswer = 0;
struct CalcError : public exception 
{
    string msg;
    size_t pos;
    CalcError(string m, size_t p) : msg(m), pos(p) {}
    const char* what() const noexcept override { return msg.c_str(); }
};
static void skipSpaces(const string &s, size_t &i)
{
    while (i < s.size() && isspace((unsigned char)s[i])) i++;
}
static long double factorial(long double x, size_t pos)
{
    if (x < 0 || x != floorl(x)) throw CalcError("factorial only works on whole numbers thats not negative", pos);
    if (x > 170) throw CalcError("that number is too big to factorial, it`ll just overflow", pos);
    long double result = 1;
    for (int n = 2; n <= (int)x; n++) result *= n;
    return result;
}
static long double parseExpression(const string &s, size_t &i);
const long double PI = 3.14159265358979323846;
static long double degToRad(long double deg) {return deg * PI / 180.0L;}
static long double snapZero(long double x)
{
    if (fabsl(x) < 1e-9) return 0.0L;
    return x;
}
static bool matchKeyword(const string &s, size_t &i, const string &name)
{
    if (s.compare(i, name.size(), name) == 0)
{
        i+=name.size();
        return true;
    }
    return false;
}
static long double parseFunctionArg(const string &s, size_t &i, const string &fname)
{
    skipSpaces(s, i);
    if (i >= s.size() || s[i] != '(') throw CalcError(fname + " needs parenthesis right after it, like " + fname + "(9)", i);
    i++;
    long double val = parseExpression(s, i);
    skipSpaces(s, i);
    if (i >= s.size() || s[i] != ')') throw CalcError("missing a closing parenthesis for this " + fname, i);
    i++;
    return val;
}
static long double parsePrimary(const string &s, size_t &i)
{
    skipSpaces(s, i);
    if (i >= s.size()) throw CalcError("expected a number here but the input just ended", i);
    if (s[i] == '(')
    {
        i++;
        long double val = parseExpression(s, i);
        skipSpaces(s, i);
        if (i >= s.size() || s[i] != ')') throw CalcError("missing a closing parenthesis for this one", i);
        i++;
        return val;
    }
    size_t here = i;
    if (matchKeyword(s,i,"sqrt"))
    {
        long double val = parseFunctionArg(s,i,"sqrt");
        if (val < 0) throw CalcError("cant sqrt a negative number, veryos doesnt do imaginary numbers", here);
        return sqrtl(val);
    }
    if (matchKeyword(s,i,"sin"))
    {
        return snapZero(sinl(degToRad(parseFunctionArg(s,i,"sin"))));
    }
    if (matchKeyword(s,i,"cos"))
    {
        return snapZero(cosl(degToRad(parseFunctionArg(s,i,"cos"))));
    }
    if (matchKeyword(s,i,"tan"))
    {
        long double rad = degToRad(parseFunctionArg(s,i,"tan"));
        if (fabsl(cosl(rad)) < 1e-9L) throw CalcError("tan shoots off to infinity at that angle, no real answer there", here);
        return snapZero(tanl(rad));
    }
    if (matchKeyword(s,i,"cot"))
    {
        long double rad = degToRad(parseFunctionArg(s,i,"cot"));
        if (fabsl(sinl(rad)) < 1e-9L) throw CalcError("cot shoots off to infinity at that angle, no real answer there", here);
        return snapZero(cosl(rad) / sinl(rad));
    }
    if (s.compare(i,3,"ans") == 0 && (i + 3 >= s.size() || !isalnum((unsigned char)s[i + 3])))
    {
        i += 3;
        return lastAnswer;
    }
    if (isdigit((unsigned char)s[i]) || s[i] == '.')
    {
        size_t start = i;
        while (i < s.size() && (isdigit((unsigned char)s[i]) || s[i] == '.')) i++;
        string numStr = s.substr(start, i - start);
        size_t consumed = 0;
        long double val = 0;
        bool ok = true;
        try
        {
            val = stold(numStr, &consumed);
        }
        catch (...)
        {
            ok = false;
        }
        if (!ok || consumed != numStr.size())
        {
            throw CalcError("'" + numStr + "' isnt a real number, too many decimal points maybe", start);
        }
        return val;
    }

    throw CalcError(string("dont know what to do with '") + s[i] + "' here", i);
}
static long double parsePostfix(const string &s, size_t &i)
{
    long double val = parsePrimary(s, i);
    while (true) {
        skipSpaces(s, i);
        if (i < s.size() && s[i] == '!')
        {
            val = factorial(val, i);
            i++;
        } 
        else
        {
            break;
        }
    }
    return val;
}
static long double parseUnary(const string &s, size_t &i);
static long double parsePower(const string &s, size_t &i)
{
    long double base = parsePostfix(s, i);
    skipSpaces(s, i);
    if (i < s.size() && s[i] == '^')
    {
        i++;
       long double exponent = parseUnary(s, i);
        return powl(base, exponent);
    }
    return base;
}
static long double parseUnary(const string &s, size_t &i)
{
    skipSpaces(s, i);
    if (i < s.size() && s[i] == '-')
    {
        i++;
        return -parseUnary(s, i);
    }
    if (i < s.size() && s[i] == '+')
    {
        i++;
        return parseUnary(s, i);
    }
    return parsePower(s, i);
}
static long double parseTerm(const string &s, size_t &i)
{
    long double val = parseUnary(s, i);
    while (true) {
        skipSpaces(s, i);
        if (i < s.size() && s[i] == '*')
        {
            i++;
            val *= parseUnary(s, i);
        }
        else if (i < s.size() && s[i] == '/')
        {
            size_t opPos = i;
            i++;
           long double divisor = parseUnary(s, i);
            if (divisor == 0) throw CalcError("cant divide by zero, math police will get me", opPos);
            val /= divisor;
        } 
        else if (i < s.size() && s[i] == '%')
        {
            i++;
           long double rhs = parseUnary(s, i);
            val = (val / 100.0L) * rhs;
        } else {
            break;
        }
    }
    return val;
}
static long double parseExpression(const string &s, size_t &i)
{
   long double val = parseTerm(s, i);
    while (true) {
        skipSpaces(s, i);
        if (i < s.size() && s[i] == '+')
        {
            i++;
            val += parseTerm(s, i);
        }
        else if (i < s.size() && s[i] == '-')
        {
            i++;
            val -= parseTerm(s, i);
        }
        else
        {
            break;
        }
    }
    return val;
}
static long double evaluate(const string &s)
{
    size_t i = 0;
    long double result = parseExpression(s, i);
    skipSpaces(s, i);
    if (i < s.size()) {
        throw CalcError("wasnt expecting anything after this, but the expression kept going", i);
    }
    return result;
}
static void printHelp()
{
    cout <<"\n=========== VERY-CALCULATOR HELP ===========\n";
    cout <<"-,+,-,*,/,      basic math            3+4*2\n";
    cout <<"-%              percentage            10%3\n";
    cout <<"-^              power                 2^10\n";
    cout <<"-!              factorial             5!\n";
    cout <<"-sqrt(x)        square root           sqrt(16)\n";
    cout <<"-( )            grouping              (2 + 3)\n";
    cout <<"-ans            your last answer      ans*2\n";
    cout <<"-sin(x) cos(x)  trig, in degrees      sin(90)\n";
    cout <<"-tan(x) cot(x)  trig, in degrees      tan(45)\n";
    cout <<"-exit           leaves the calculator\n";
    cout <<"-help           shows help menu\n";
    cout <<"============================================\n";
}
void handleCalculatorCommand()
{
    cout << "veryos calculator - not fancy, just does math\n";
    cout << "type help if you forget the syntax or exit to leave\n\n";
    cout << setprecision(10);
    string line;
    while (true)
    {
        cout << "calc> ";
        if (!getline(cin, line)) break;
        size_t start = line.find_first_not_of(" \t");
        if (start == string::npos) continue;
        string trimmed = line.substr(start);
        if (trimmed == "exit" || trimmed == "Exit" || trimmed == "EXIT")
        {
            break;
        }
        if (trimmed == "help" || trimmed == "Help" || trimmed == "HELP" || trimmed == "?")
        {
            printHelp();
            continue;
        }
        try
        {
            long double result = evaluate(line);
            lastAnswer = result;
            if (result == floorl(result))
            {
                cout << fixed << setprecision(0) << result << "\n";
                cout << defaultfloat << setprecision(10);
            }
            else
            {
                cout << result << "\n";
            }
        }
        catch (CalcError &e)
        {
            cout << string(6 + e.pos, ' ') << "^\n";
            cout << "error: " << e.msg << "\n";
        }
        catch (exception &e)
        {
            cout << "error: " << e.what() << "\n";
        }
    }
    cout << "\nleft the calculator\n";
}
