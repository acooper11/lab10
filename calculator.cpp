#include "calculator.h"
#include <cctype>
#include <algorithm>
#include <iostream>

using namespace std;

// ---------------------- Validation ------------------------

bool isValidDouble(const string &s) {
    int n = s.size();
    if (n == 0) return false;

    int i = 0;

    // Optional sign
    if (s[i] == '+' || s[i] == '-') i++;
    if (i >= n) return false; // only sign, no digits

    bool hasDigitsBeforeDot = false;
    bool hasDigitsAfterDot = false;
    bool hasDot = false;

    for (; i < n; ++i) {
        if (isdigit(s[i])) {
            if (hasDot) hasDigitsAfterDot = true;
            else hasDigitsBeforeDot = true;
        } else if (s[i] == '.') {
            if (hasDot) return false; // only one dot allowed
            hasDot = true;
        } else {
            return false; // invalid character
        }
    }

    // Must have at least one digit
    if (!hasDigitsBeforeDot && !hasDigitsAfterDot)
        return false;

    // If there is a dot, it must have digits on both sides
    if (hasDot && (!hasDigitsBeforeDot || !hasDigitsAfterDot))
        return false;

    return true;
}

// ---------------------- Helpers ---------------------------

static string stripSign(const string &s) {
    if (s.empty()) return s;
    if (s[0] == '+' || s[0] == '-') return s.substr(1);
    return s;
}

static bool isNegative(const string &s) {
    return !s.empty() && s[0] == '-';
}

static pair<string, string> splitParts(const string &num) {
    size_t dotPos = num.find('.');
    if (dotPos == string::npos)
        return {num, ""};
    else
        return {num.substr(0, dotPos), num.substr(dotPos + 1)};
}

static string removeLeadingZeros(const string &s) {
    int i = 0;
    while (i < (int)s.size() - 1 && s[i] == '0') i++;
    return s.substr(i);
}

static string removeTrailingZeros(const string &s) {
    string out = s;
    while (out.size() > 1 && out.back() == '0')
        out.pop_back();
    return out;
}

// ---------------------- Core Addition ---------------------

string addStrings(const string &a, const string &b) {
    bool negA = isNegative(a);
    bool negB = isNegative(b);

    // This version only supports positive numbers
    if (negA || negB) {
        return "Error: negative numbers not supported in this version";
    }

    auto [intA, fracA] = splitParts(stripSign(a));
    auto [intB, fracB] = splitParts(stripSign(b));

    intA = removeLeadingZeros(intA);
    intB = removeLeadingZeros(intB);

    // Pad fractional parts to equal length
    while (fracA.size() < fracB.size()) fracA += '0';
    while (fracB.size() < fracA.size()) fracB += '0';

    // --- Add fractional parts ---
    string fracSum = "";
    int carry = 0;
    for (int i = (int)fracA.size() - 1; i >= 0; --i) {
        int sum = (fracA[i] - '0') + (fracB[i] - '0') + carry;
        carry = sum / 10;
        fracSum.push_back('0' + (sum % 10));
    }
    reverse(fracSum.begin(), fracSum.end());

    // --- Add integer parts ---
    string intSum = "";
    int i = (int)intA.size() - 1;
    int j = (int)intB.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int digitA = (i >= 0) ? intA[i--] - '0' : 0;
        int digitB = (j >= 0) ? intB[j--] - '0' : 0;
        int sum = digitA + digitB + carry;
        carry = sum / 10;
        intSum.push_back('0' + (sum % 10));
    }
    reverse(intSum.begin(), intSum.end());

    // --- Clean up fractional zeros ---
    fracSum = removeTrailingZeros(fracSum);

    // --- Combine result ---
    if (!fracSum.empty()) return intSum + "." + fracSum;
    return intSum;
}