class Solution {
public:
    bool isPrime(int x) {
        if (x <= 1) return false;

        for (int i = 2; i * i <= x; i++) {
            if (x % i == 0) return false;
        }

        return true;
    }

    int nextPrime(int x) {
        while (!isPrime(x)) {
            x++;
        }
        return x;
    }

    int nextNonPrime(int x) {
        while (isPrime(x)) {
            x++;
        }
        return x;
    }

    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int ops = 0;

        // Even indices must be prime
        // Odd indices must be non-prime

        for (int i = 0; i < n; i++) {
            if (i % 2 == 0) {
                if (!isPrime(nums[i])) {
                    ops += nextPrime(nums[i]) - nums[i];
                }
            }
            else {
                if (isPrime(nums[i])) {
                    ops += nextNonPrime(nums[i]) - nums[i];
                }
            }
        }

        return ops;
    }
};