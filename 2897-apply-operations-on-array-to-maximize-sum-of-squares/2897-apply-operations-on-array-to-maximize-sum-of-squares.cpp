
class Solution {
public:
    int maxSum(vector<int>& nums, int k) {
        const long long MOD = 1'000'000'007;
        vector<int> bitCount(30, 0);

        // Step 1: Count occurrences of every bit
        for (int num : nums) {
            for (int bit = 0; bit < 30; bit++) {
                if (num & (1 << bit)) {
                    bitCount[bit]++;
                }
            }
        }

        long long ans = 0;

        // Step 2: Greedily construct k numbers
        for (int i = 0; i < k; i++) {
            long long x = 0;

            for (int bit = 0; bit < 30; bit++) {
                if (bitCount[bit] > 0) {
                    x |= (1LL << bit);
                    bitCount[bit]--;
                }
            }

            // Step 3: Add the square
            ans = (ans + x * x) % MOD;
        }

        return static_cast<int>(ans);
    }
};
