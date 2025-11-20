//Do not place a main in this file.
#include "sieve.h"
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

int counter(bool *sieve, int size) {
    int count = 0;
    for (int i = 2; i < size; i++) {
        if (sieve[i]) count++;
    }
    return count;
}

int finder(bool *sieve, int size, int n) {
    int count = 0;
    for (int i = 2; i < size; i++) {
        if (sieve[i]) {
            count++;
            if (count == n) return i;
        }
    }
    return -1; 
}

int finder2(char *sieve, int size, int n) {
    int count = 0;
    for (int i = 2; i < size; i++) {
        if (sieve[i]) {
            count++;
            if (count == n) return i;
        }
    }
    return -1; 
}

// Version 1: Basic sieve implementation
int sieveV1(int n) {
    int SIZE = 32452844; 
    
    // Allocate memory for the sieve
    bool *is_prime = (bool *) malloc(SIZE * sizeof(bool));
    
    //all numbers are prime
    for (int i = 2; i < SIZE; i++) {
        is_prime[i] = true;
    }

    // Sieve of Eratosthenes - Mark multiples of primes as not prime
    for (int p = 2; p <= sqrt(SIZE); p++) {
        if (is_prime[p]) {
            for (int x = p * p; x < SIZE; x += p) {
                is_prime[x] = false;
            }
        }
    }

    // Find the nth prime
    int nth_prime = finder(is_prime, SIZE, n);
    
    // Free memory
    free(is_prime);

    return nth_prime;
}
// Version 2: Estimate the size of your array using math (see prime approximation below)
// The prime number is approximately n * ln(n) by the prime number theorem. However this is not always >= the n'th prime. 
// You will need to add a coefficient or offset. 
int sieveV2(int n) {
    int SIZE = (int)(3*n+(n*(log(n))));
    
    bool *is_prime = (bool *) malloc(SIZE * sizeof(bool));
    
    for (int i = 2; i < SIZE; i++) {
        is_prime[i] = true;
    }
    for (int p = 2; p <= sqrt(SIZE); p++) {
        if (is_prime[p]) {
            for (int x = p * p; x < SIZE; x += p) {
                is_prime[x] = false;
            }
        }
    }

    int nth_prime = finder(is_prime, SIZE, n);
    
    free(is_prime);

    return nth_prime;
}

//Sieve V3: Use char array instead of int

int sieveV3(int n) {
    int SIZE = (int)(3*n+(n*(log(n))));
    
    char *is_prime = (char *) malloc(SIZE * sizeof(char));
    
    for (int i = 2; i < SIZE; i++) {
        is_prime[i] = 1;
    }
    for (int p = 2; p <= sqrt(SIZE); p++) {
        if (is_prime[p]) {
            for (int x = p * p; x < SIZE; x += p) {
                is_prime[x] = 0;
            }
        }
    }
    int nth_prime = finder2(is_prime, SIZE, n);
    free(is_prime);
    return nth_prime;
}

// V4: Only cross out xs of primes IF the prime is less than the sqrt of the SIZE. This makes the entire process stop when you reach a high enough prime.

int sieveV4(int n) {
    int SIZE = (int)(3*n+(n*(log(n))));
    char *is_prime = (char *) malloc(SIZE * sizeof(char));
    for (int i = 2; i < SIZE; i++) {
        is_prime[i] = 1;
    }

    int limit = (int)sqrt(SIZE);  
    for (int p = 2; p <= limit; p++) {
        if (is_prime[p]) {
            for (int x = p * p; x < SIZE; x += p) {
                is_prime[x] = 0;
            }
        }
    }
    int nth_prime = finder2(is_prime, SIZE, n);
    free(is_prime);

    return nth_prime;
}


int sieve(int n) {
    if (n == 1) { //first prime is 2
        return 2;
    }

    int SIZE = (int)(3 * n + (n * log(n)));

    char *is_prime = (char *) calloc((SIZE / 2), sizeof(char)); 
    if (is_prime == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return -1;
    }
    for (int i = 0; i < SIZE / 2; i++) {
        is_prime[i] = 1; 
    }

    int limit = (int)sqrt(SIZE);
    for (int p = 3; p <= limit; p += 2) {
        if (is_prime[((p - 3) / 2)]) { 
            for (int x = p * p; x < SIZE; x += 2 * p) { 
                is_prime[((x - 3) / 2)] = 0;
            }
        }
    }

    int count = 1; 
    for (int i = 0; i < SIZE / 2; i++) {
        if (is_prime[i]) {
            count++;
            if (count == n) {
                free(is_prime);
                return 2 * i + 3; 
            }
        }
    }

    free(is_prime);
    return -1;
}
