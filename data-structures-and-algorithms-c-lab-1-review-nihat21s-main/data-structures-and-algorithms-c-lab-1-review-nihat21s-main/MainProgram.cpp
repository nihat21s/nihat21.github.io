#include "functions.hpp"
#include <stdexcept>

int sumArray(const int arr[], int n) {
        int sum = 0;
        if(n==0) {
            sum = 0;
        }
        else {
            for (int i = 0; i<n; i++) {
                sum += arr[i];
            }
        }
        return sum;
}

int findMax(const int arr[], int n) {
    int mx = arr[0];
    for (int i = 1; i<n; i++) {
        if (arr[i] > mx) {
            mx = arr[i];
        }
    }
    return mx;
}

void reverseArray(int arr[], int n) {
    int left = 0;
    int right = n-1;
    while (left<right) {
        int t = arr[left];
        arr[left] = arr[right];
        arr[right] = t;
        left++;
        right--;
    }
}

bool isSorted(const int arr[], int n) {
    for (int i = 1; i<n; i++) {
        if(arr[i] < arr[i-1]) {
            return false;
        }
    }
    return true;
} 

int countGreaterThanAverage(const int arr[], int n) {
    int sum = sumArray(arr, n);
    int count = 0;
    
    for (int i = 0; i<n; i++) {
        if(arr[i] * n > sum) {
            count++;
        }
    }
    return count;
}
