#ifndef HELPER_FUNCTIONS_H
#define HELPER_FUNCTIONS_H
#include<iostream>
#include<ctime>
#include<iomanip>
#include<string>
#include<cmath>
using namespace std;
inline string toLowerCase(const string& str) {
    string result = str;
    for (int i = 0; i < (int)result.length(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] + 32;
        }
    }
    return result;
}

inline string toUpperCase(const string& str) {
    string result = str;
    for (int i = 0; i < (int)result.length(); i++) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = result[i] - 32;
        }
    }
    return result;
}

inline bool equalsIgnoreCase(const string& str1, const string& str2) {
    if (str1.length() != str2.length()) return false;

    for (int i = 0; i < (int)str1.length(); i++) {
        char c1 = str1[i];
        char c2 = str2[i];

        //converting both to lowercase for comparison
        if (c1 >= 'A' && c1 <= 'Z') c1 = c1 + 32;
        if (c2 >= 'A' && c2 <= 'Z') c2 = c2 + 32;

        if (c1 != c2) return false;
    }
    return true;
}


inline string trim(const string& str) {
    int start = 0;
    int end = (int)str.length() - 1;

    while (start <= end && (str[start] == ' ' || str[start] == '\t' ||
        str[start] == '\n' || str[start] == '\r')) start++;
    while (end >= start && (str[end] == ' ' || str[end] == '\t' ||
        str[end] == '\n' || str[end] == '\r')) end--;

    if (start > end) return "";
    return str.substr(start, end - start + 1);
}


int stringToInt(string str) {
    int result = 0;
    bool negative = false;
    int start = 0;

    if (str.length() > 0 && str[0] == '-') {
        negative = true;
        start = 1;
    }

    for (int i = start; i < str.length(); i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            result = result * 10 + (str[i] - '0');
        }
    }

    return negative ? -result : result;
}
double parseDouble(string str) {
    double result = 0.0;
    bool negative = false;
    int start = 0;
    int dotPos = -1;

    //checking for negative sign
    if (str.length() > 0 && str[0] == '-') {
        negative = true;
        start = 1;
    }
    for (int i = start; i < str.length(); i++) {
        if (str[i] == '.') {
            dotPos = i;
            break;
        }
    }

    //If no decimal point, treat as integer
    if (dotPos == -1) {
        return negative ? -stringToInt(str.substr(start)) : stringToInt(str.substr(start));
    }

    //parsing whole part
    string wholeStr = str.substr(start, dotPos - start);
    int wholePart = 0;
    if (wholeStr.length() > 0) {
        wholePart = stringToInt(wholeStr);
    }

    //parsing fractional part after decimal upto 3 decimal places
    string fracStr = str.substr(dotPos + 1);
    double fractionalValue = 0.0;

    int decimalPlaces = 0;
    for (int i = 0; i < fracStr.length() && decimalPlaces < 3; i++) {
        if (fracStr[i] >= '0' && fracStr[i] <= '9') {
            fractionalValue = fractionalValue * 10.0 + (fracStr[i] - '0');
            decimalPlaces++;
        }
    }

    //dividing by appropriate power of 10 based on how many digits are read
    if (decimalPlaces == 1) {
        fractionalValue = fractionalValue / 10.0;    
    }
    else if (decimalPlaces == 2) {
        fractionalValue = fractionalValue / 100.0;   
    }
    else if (decimalPlaces == 3) {
        fractionalValue = fractionalValue / 1000.0;    
    }

    //combining whole and fractional parts
    result = wholePart + fractionalValue;

    return negative ? -result : result;
}
string intToString(int num) {
    if (num == 0) return "0";
    string result = "";
    bool negative = false;
    if (num < 0) {
        negative = true;
        num = -num;
    }
    while (num > 0) {
        result = char('0' + num % 10) + result;
        num /= 10;
    }
    if (negative) result = "-" + result;
    return result;
}
string doubleToString(double num) {
    int intPart = (int)num;
    int decPart = (int)((num - intPart) * 1000);

    //handling negative numbers
    if (decPart < 0) decPart = -decPart;

    string result = intToString(intPart) + ".";

    //padding with zeros if needed for values like 0.007 -> "007"
    if (decPart < 10) {
        result += "00" + intToString(decPart);
    }
    else if (decPart < 100) {
        result += "0" + intToString(decPart);
    }
    else {
        result += intToString(decPart);
    }

    return result;
}
void splitString(string str, char delimiter, string result[], int& count) {
    count = 0;
    int start = 0;

    for (int i = 0; i < str.length(); i++) {
        if (str[i] == delimiter) {
            if (i > start) {
                result[count++] = trim(str.substr(start, i - start));
            }
            start = i + 1;
        }
    }

    if (start < str.length()) {
        result[count++] = trim(str.substr(start));
    }
}

void splitCSVLine(string line, string result[], int& count) {
    count = 0;
    bool inQuotes = false;
    string currentField = "";

    for (int i = 0; i < line.length(); i++) {
        char c = line[i];

        if (c == '"') {
            inQuotes = !inQuotes;  
        }
        else if (c == ',' && !inQuotes) {
            result[count++] = trim(currentField);
            currentField = "";
        }
        else {
            currentField += c;
        }
    }
    if (currentField.length() > 0 || count > 0) {
        result[count++] = trim(currentField);
    }
}





//case insensitive contains check
bool containsIgnoreCase(string haystack, string needle) {
    string haystackLower = toLowerCase(haystack);
    string needleLower = toLowerCase(needle);

    if (needle.length() > haystack.length()) {
        return false;
    }

    for (int i = 0; i <= haystack.length() - needle.length(); i++) {
        bool found = true;
        for (int j = 0; j < needle.length(); j++) {
            if (haystackLower[i + j] != needleLower[j]) {
                found = false;
                break;
            }
        }
        if (found) return true;
    }
    return false;
}

#endif
