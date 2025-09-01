// #include <bits/stdc++.h>
// #include <boost/multiprecision/cpp_int.hpp>
// #include "json.hpp"

// using namespace std;
// using namespace boost::multiprecision;
// using json = nlohmann::json;

// using BigInt = cpp_int;

// // Convert string in given base to BigInt
// BigInt convertToDecimal(const string &s, int base) {
//     BigInt value = 0;
//     for (char c : s) {
//         int digit;
//         if (isdigit(c)) digit = c - '0';
//         else digit = 10 + (tolower(c) - 'a');
//         value = value * base + digit;
//     }
//     return value;
// }

// // Gaussian elimination for Vandermonde system
// vector<BigInt> solveVandermonde(const vector<pair<int, BigInt>> &points, int k) {
//     int m = k - 1; // degree
//     int n = k;     // number of equations

//     // Build augmented matrix
//     vector<vector<BigInt>> A(n, vector<BigInt>(k + 1));
//     for (int i = 0; i < n; i++) {
//         BigInt x = points[i].first;
//         BigInt y = points[i].second;
//         BigInt term = 1;
//         for (int j = 0; j <= m; j++) {
//             A[i][j] = term;
//             term *= x;
//         }
//         A[i][m + 1] = y;
//     }

//     // Gaussian elimination
//     for (int col = 0, row = 0; col < k && row < n; col++, row++) {
//         // Pivot
//         if (A[row][col] == 0) {
//             for (int r = row + 1; r < n; r++) {
//                 if (A[r][col] != 0) {
//                     swap(A[row], A[r]);
//                     break;
//                 }
//             }
//         }
//         // Normalize pivot row
//         BigInt pivot = A[row][col];
//         for (int c = col; c <= k; c++) {
//             A[row][c] /= pivot;
//         }
//         // Eliminate below
//         for (int r = 0; r < n; r++) {
//             if (r == row) continue;
//             BigInt factor = A[r][col];
//             for (int c = col; c <= k; c++) {
//                 A[r][c] -= factor * A[row][c];
//             }
//         }
//     }

//     // Extract coefficients
//     vector<BigInt> coeffs(k);
//     for (int i = 0; i < k; i++) coeffs[i] = A[i][k];
//     return coeffs;
// }

// int main() {
//     // Read JSON file (example: test1.json or test2.json)
//     ifstream file("test2.json");
//     if (!file.is_open()) {
//         cerr << "Error: Cannot open JSON file" << endl;
//         return 1;
//     }
//     json j;
//     file >> j;

//     int n = j["keys"]["n"];
//     int k = j["keys"]["k"];

//     vector<pair<int, BigInt>> points;
//     int count = 0;

//     for (auto &el : j.items()) {
//         if (el.key() == "keys") continue;
//         if (count == k) break;
//         int base = stoi(el.value()["base"].get<string>());
//         string valStr = el.value()["value"].get<string>();
//         BigInt y = convertToDecimal(valStr, base);
//         points.push_back({base, y});
//         count++;
//     }

//     vector<BigInt> coeffs = solveVandermonde(points, k);

//     cout << "Polynomial coefficients (lowest degree first):\n";
//     for (auto &c : coeffs) {
//         cout << c << " ";
//     }
//     cout << endl;

//     return 0;
// }


#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <sstream>

// Class for handling big integers to support large numbers
class BigInteger {
private:
    std::string number;
    bool negative;

    void removeLeadingZeros() {
        size_t i = 0;
        while (i < number.size() - 1 && number[i] == '0') {
            i++;
        }
        number = number.substr(i);
    }

public:
    BigInteger() : number("0"), negative(false) {}

    BigInteger(const std::string& str) {
        if (str.empty()) {
            number = "0";
            negative = false;
            return;
        }

        if (str[0] == '-') {
            negative = true;
            number = str.substr(1);
        } else {
            negative = false;
            number = str;
        }

        removeLeadingZeros();
        if (number == "0") {
            negative = false;
        }
    }

    BigInteger(long long num) {
        negative = (num < 0);
        number = std::to_string(std::abs(num));

        removeLeadingZeros();
        if (number == "0") {
            negative = false;
        }
    }

    BigInteger operator+(const BigInteger& other) const {
        if (negative != other.negative) {
            if (negative) {
                BigInteger temp = *this;
                temp.negative = false;
                return other - temp;
            } else {
                BigInteger temp = other;
                temp.negative = false;
                return *this - temp;
            }
        }

        std::string result;
        int carry = 0;
        int i = number.size() - 1;
        int j = other.number.size() - 1;

        while (i >= 0 || j >= 0 || carry > 0) {
            int sum = carry;
            if (i >= 0) sum += number[i--] - '0';
            if (j >= 0) sum += other.number[j--] - '0';

            result.push_back('0' + sum % 10);
            carry = sum / 10;
        }

        std::reverse(result.begin(), result.end());
        BigInteger ans(result);
        ans.negative = negative;
        return ans;
    }

    BigInteger operator-(const BigInteger& other) const {
        if (negative != other.negative) {
            if (negative) {
                BigInteger temp = *this;
                temp.negative = false;
                BigInteger result = temp + other;
                result.negative = true;
                return result;
            } else {
                BigInteger temp = other;
                temp.negative = false;
                return *this + temp;
            }
        }

        if (negative) {
            BigInteger temp1 = *this;
            BigInteger temp2 = other;
            temp1.negative = false;
            temp2.negative = false;
            return temp2 - temp1;
        }

        int comp = compare(other);
        if (comp < 0) {
            BigInteger result = other - *this;
            result.negative = true;
            return result;
        } else if (comp == 0) {
            return BigInteger("0");
        }

        std::string result;
        int borrow = 0;
        int i = number.size() - 1;
        int j = other.number.size() - 1;

        while (i >= 0) {
            int diff = (number[i--] - '0') - borrow;
            if (j >= 0) diff -= (other.number[j--] - '0');

            if (diff < 0) {
                diff += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }

            result.push_back('0' + diff);
        }

        std::reverse(result.begin(), result.end());
        BigInteger ans(result);
        return ans;
    }

    BigInteger operator*(const BigInteger& other) const {
        if (number == "0" || other.number == "0") {
            return BigInteger("0");
        }

        std::vector<int> result(number.size() + other.number.size(), 0);

        for (int i = number.size() - 1; i >= 0; i--) {
            for (int j = other.number.size() - 1; j >= 0; j--) {
                int product = (number[i] - '0') * (other.number[j] - '0');
                int sum = product + result[i + j + 1];

                result[i + j + 1] = sum % 10;
                result[i + j] += sum / 10;
            }
        }

        std::string str_result;
        for (size_t i = 0; i < result.size(); i++) {
            if (i == 0 && result[i] == 0) continue;
            str_result.push_back('0' + result[i]);
        }

        BigInteger ans(str_result);
        ans.negative = (negative != other.negative);
        return ans;
    }

    int compare(const BigInteger& other) const {
        if (negative && !other.negative) return -1;
        if (!negative && other.negative) return 1;

        int sign = negative ? -1 : 1;

        if (number.size() != other.number.size()) {
            return sign * (number.size() > other.number.size() ? 1 : -1);
        }

        for (size_t i = 0; i < number.size(); i++) {
            if (number[i] != other.number[i]) {
                return sign * (number[i] > other.number[i] ? 1 : -1);
            }
        }

        return 0;
    }

    std::string toString() const {
        if (negative && number != "0") {
            return "-" + number;
        }
        return number;
    }
};

// Convert number in given base to base 10 BigInteger
BigInteger convertToBase10(const std::string& value, int base) {
    BigInteger result("0");
    BigInteger baseBI(base);

    for (char digit : value) {
        int d;
        if ('0' <= digit && digit <= '9') {
            d = digit - '0';
        } else if ('a' <= digit && digit <= 'z') {
            d = digit - 'a' + 10;
        } else if ('A' <= digit && digit <= 'Z') {
            d = digit - 'A' + 10;
        } else {
            throw std::runtime_error("Invalid digit in the given base");
        }

        if (d >= base) {
            throw std::runtime_error("Digit out of range for the given base");
        }

        result = result * baseBI + BigInteger(d);
    }

    return result;
}

// Compute polynomial coefficients from roots
std::vector<BigInteger> computeCoefficients(const std::vector<BigInteger>& roots) {
    int m = roots.size();
    std::vector<BigInteger> coeffs(m + 1);

    coeffs[0] = BigInteger("1");  // Coefficient of x^m

    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j > 0; j--) {
            coeffs[j] = coeffs[j] - roots[i] * coeffs[j - 1];
        }
    }

    return coeffs;
}

// Read full file content
std::string readFileContent(const std::string& filePath) {
    std::ifstream fileStream(filePath);
    if (!fileStream) {
        throw std::runtime_error("Could not open file: " + filePath);
    }

    std::stringstream buffer;
    buffer << fileStream.rdbuf();
    return buffer.str();
}

// Parse JSON manually
std::map<std::string, std::map<std::string, std::string>> parseJson(const std::string& json) {
    std::map<std::string, std::map<std::string, std::string>> result;
    std::map<std::string, std::string> keys;

    size_t pos = 0;

    pos = json.find("\"keys\":", pos);
    if (pos != std::string::npos) {
        pos = json.find("{", pos);
        size_t end = json.find("}", pos);
        std::string keysJson = json.substr(pos + 1, end - pos - 1);

        size_t nPos = keysJson.find("\"n\":");
        if (nPos != std::string::npos) {
            size_t nStart = keysJson.find_first_not_of(" \t\n", nPos + 4);
            size_t nEnd = keysJson.find_first_of(",}", nStart);
            keys["n"] = keysJson.substr(nStart, nEnd - nStart);
        }

        size_t kPos = keysJson.find("\"k\":");
        if (kPos != std::string::npos) {
            size_t kStart = keysJson.find_first_not_of(" \t\n", kPos + 4);
            size_t kEnd = keysJson.find_first_of(",}", kStart);
            keys["k"] = keysJson.substr(kStart, kEnd - kStart);
        }

        result["keys"] = keys;
    }

    for (int i = 1; i <= std::stoi(keys["n"]); i++) {
        std::string key = std::to_string(i);
        size_t entryPos = json.find("\"" + key + "\":", 0);
        if (entryPos != std::string::npos) {
            size_t openBrace = json.find("{", entryPos);
            size_t closeBrace = json.find("}", openBrace);
            std::string entryJson = json.substr(openBrace + 1, closeBrace - openBrace - 1);

            std::map<std::string, std::string> entry;

            size_t basePos = entryJson.find("\"base\":");
            if (basePos != std::string::npos) {
                size_t valueStart = entryJson.find("\"", basePos + 7) + 1;
                size_t valueEnd = entryJson.find("\"", valueStart);
                entry["base"] = entryJson.substr(valueStart, valueEnd - valueStart);
            }

            size_t valuePos = entryJson.find("\"value\":");
            if (valuePos != std::string::npos) {
                size_t valueStart = entryJson.find("\"", valuePos + 8) + 1;
                size_t valueEnd = entryJson.find("\"", valueStart);
                entry["value"] = entryJson.substr(valueStart, valueEnd - valueStart);
            }

            result[key] = entry;
        }
    }

    return result;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <json_file_path>" << std::endl;
        return 1;
    }

    std::string filePath = argv[1];
    std::string jsonStr;

    try {
        jsonStr = readFileContent(filePath);
    } catch (const std::exception& e) {
        std::cerr << "Error reading file: " << e.what() << std::endl;
        return 1;
    }

    auto jsonData = parseJson(jsonStr);

    int n = std::stoi(jsonData["keys"]["n"]);
    int k = std::stoi(jsonData["keys"]["k"]);

    std::vector<BigInteger> roots;
    for (int i = 1; i <= n; i++) {
        std::string key = std::to_string(i);
        if (jsonData.find(key) != jsonData.end()) {
            int base = std::stoi(jsonData[key]["base"]);
            std::string value = jsonData[key]["value"];

            try {
                BigInteger rootInBase10 = convertToBase10(value, base);
                roots.push_back(rootInBase10);

                if (roots.size() == k - 1) {
                    break;
                }
            } catch (const std::exception& e) {
                std::cerr << "Error converting value: " << e.what() << std::endl;
                return 1;
            }
        }
    }

    if (roots.size() < k - 1) {
        std::cerr << "Not enough valid roots found. Need " << (k - 1) << " but found " << roots.size() << std::endl;
        return 1;
    }

    std::vector<BigInteger> coefficients = computeCoefficients(roots);

    std::cout << "Coefficients of the polynomial:" << std::endl;
    for (size_t i = 0; i < coefficients.size(); i++) {
        std::cout << coefficients[i].toString() << " ";
    }
    std::cout << std::endl;

    return 0;
}
