#include <iostream>
#include <algorithm>

using namespace std;

// Count digits
int numDigits(long long n) {
    if (n == 0)
        return 1;

    int count = 0;
    while (n != 0) {
        count++;
        n /= 10;
    }
    return count;
}

// Karatsuba multiplication
long long karatsuba(long long x, long long y) {

    // FIX: Raised base case to 100 to prevent (x1 + x0) from causing infinite recursion
    if (x < 100 || y < 100)
        return x * y;

    // Find maximum digits
    int n = max(numDigits(x), numDigits(y));

    // Half size
    int m = n / 2;

    // Compute 10^m manually
    long long p = 1;
    for (int i = 0; i < m; i++) {
        p *= 10;
    }

    // Split numbers
    long long x1 = x / p;
    long long x0 = x % p;

    long long y1 = y / p;
    long long y0 = y % p;

    // Recursive calls
    long long z2 = karatsuba(x1, y1);
    long long z0 = karatsuba(x0, y0);

    // This sum is now guaranteed not to cause infinite loops 
    long long z1 = karatsuba(x1 + x0, y1 + y0) - z2 - z0;

    // Combine results
    return z2 * p * p + z1 * p + z0;
}

int main() {
    long long x, y;

    cout << "Enter first number: ";
    cin >> x;

    cout << "Enter second number: ";
    cin >> y;

    long long result = karatsuba(x, y);

    cout << "Result = " << result << endl;

    return 0;
}