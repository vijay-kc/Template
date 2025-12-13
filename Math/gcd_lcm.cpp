#include <bits/stdc++.h>
using namespace std;

// Function to compute GCD (Euclidean Algorithm)
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to compute LCM
long long lcm(long long a, long long b) {
    return (a / gcd(a, b)) * b; // careful to avoid overflow
}

int main() {
    long long a, b;
    cin >> a >> b;

    long long g = gcd(a, b);
    long long l = lcm(a, b);

    cout << "GCD: " << g << "\n";
    cout << "LCM: " << l << "\n";

    return 0;
}
