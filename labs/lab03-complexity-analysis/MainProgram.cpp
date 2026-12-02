#include "functions.hpp"

#include <chrono>
#include <cmath>
#include <string>


// ---------------- Q1: O(n^3) brute force ----------------
long long maxSubarrayCubic(const int arr[], int n, long long& steps) {
    long long best = arr[0];
   for(int i = 0; i < n; i++) {
       for(int j = i; j < n; j++) {
           long long summa = 0;
           for(int k = i; k <= j; k++) {
               summa += arr[k];
               steps++;
           }
           if (summa > best) best = summa;
       }
   }
   return best;
}


// ---------------- Q2: O(n^2) running sum ----------------
long long maxSubarrayQuadratic(const int arr[], int n, long long& steps) {
    // TODO: two nested loops (i, j). steps++ inside the j loop.
    long long best = arr[0];  
    for(int i = 0; i < n; i++) {
       long long summa = 0;
       for(int j = i; j < n; j++) {
           summa += arr[j];
           steps++;
           if (summa > best) best = summa;
       }
   }
   return best;
}

// ---------------- Q3: O(n) Kadane ----------------
long long maxSubarrayLinear(const int arr[], int n, long long& steps) {
    // TODO: one loop over the array. steps++ once per element.
     long long best = arr[0];
   long long current = 0;
   for(int i = 0; i < n; i++){
       steps++;
       if (current > 0) {
           current += arr[i];  
       } else {
           current = arr[i];
       }
       if (current > best) best = current;
   }
   return best;
}

// ---------------- Q4a ----------------
double timeAlgorithmMs(MaxSubarrayFn alg, const int arr[], int n, int repeats) {
    // TODO: time `repeats` calls with std::chrono::steady_clock,
    //       return the average time of ONE call in milliseconds.
     long long steps = 0;
   auto start = std::chrono::steady_clock::now();
   for(int r = 0; r < repeats; r++){
       alg(arr, n, steps);
   }
   auto end = std::chrono::steady_clock::now();
   std::chrono::duration<double, std::milli> elapsed = end - start;
   return elapsed.count() / repeats;
}

// ---------------- Q4b ----------------
double estimateExponent(int n1, double t1, int n2, double t2) {
    // TODO: k = log(t2 / t1) / log(n2 / n1)   (careful: n2 / n1 is int division!)
    return std::log(t2 / t1) / std::log(static_cast<double>(n2) / n1);
}

// ---------------- Q4c ----------------
std::string bigOFromExponent(double k) {
    // TODO: round k to the nearest integer and build "O(1)", "O(n)", "O(n^2)", ...
    long long r = std::lround(k);
   if (r <= 0) return "O(1)";
   if (r == 1) return "O(n)";
   return "O(n^" + std::to_string(r) + ")";
}

