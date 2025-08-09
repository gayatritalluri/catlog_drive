
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include <cctype>

using json = nlohmann::json;
using namespace std;

// Function to convert a number from given base to decimal
long long toDecimal(const string& value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c)) {
            digit = c - '0';
        } else {
            digit = tolower(c) - 'a' + 10;
        }
        if (digit >= base) {
            throw runtime_error("Invalid digit for base");
        }
        result = result * base + digit;
    }
    return result;
}

// Function to solve for a, b, c using three points and return c
long long solveForC(const vector<pair<long long, long long>>& points) {
    if (points.size() < 3) {
        throw runtime_error("Not enough points to solve for quadratic");
    }

    // Use points (x1, y1), (x2, y2), (x3, y3)
    long long x1 = points[0].first, y1 = points[0].second;
    long long x2 = points[1].first, y2 = points[1].second;
    long long x3 = points[2].first, y3 = points[2].second;

    // Check if all y-values are the same (constant polynomial)
    if (y1 == y2 && y2 == y3) {
        return y1; // Polynomial is constant, so c = y
    }

    // Set up system of equations: ax^2 + bx + c = y
    // a*x1^2 + b*x1 + c = y1
    // a*x2^2 + b*x2 + c = y2
    // a*x3^2 + b*x3 + c = y3
    long double x1_sq = x1 * x1, x2_sq = x2 * x2, x3_sq = x3 * x3;
    long double denom = x1_sq * (x2 - x3) + x2_sq * (x3 - x1) + x3_sq * (x1 - x2);

    if (abs(denom) < 1e-10) {
        throw runtime_error("Degenerate system: points may be collinear or identical");
    }

    // Solve for a using Cramer's rule
    long double a_num = y1 * (x2 - x3) + y2 * (x3 - x1) + y3 * (x1 - x2);
    long double a = a_num / denom;

    // Solve for b
    long double b_num = y1 * (x3_sq - x2_sq) + y2 * (x1_sq - x3_sq) + y3 * (x2_sq - x1_sq);
    long double b = b_num / denom;

    // Solve for c
    long double c = y1 - a * x1_sq - b * x1;

    // Since c should be an integer based on the test case, round it
    return static_cast<long long>(round(c));
}

int main() {
    // Read JSON file
    ifstream file("testcase.json");
    if (!file.is_open()) {
        cerr << "Error: Could not open JSON file" << endl;
        return 1;
    }

    json j;
    try {
        file >> j;
    } catch (const json::exception& e) {
        cerr << "Error parsing JSON: " << e.what() << endl;
        return 1;
    }

    // Extract n and k
    int n = j["keys"]["n"].get<int>();
    int k = j["keys"]["k"].get<int>();

    // Extract points
    vector<pair<long long, long long>> points;
    for (const auto& [key, value] : j.items()) {
        if (key != "keys") {
            int x = stoi(key);
            int base = stoi(value["base"].get<string>());
            string y_str = value["value"].get<string>();
            long long y = toDecimal(y_str, base);
            points.emplace_back(x, y);
        }
    }

    // Sort points by x to ensure consistent selection
    sort(points.begin(), points.end());

    // Solve for c using the first three points
    try {
        long long c = solveForC(points);
        cout << c << endl;
    } catch (const runtime_error& e) {
        cerr << "Error solving polynomial: " << e.what() << endl;
        return 1;
    }

    return 0;
}
