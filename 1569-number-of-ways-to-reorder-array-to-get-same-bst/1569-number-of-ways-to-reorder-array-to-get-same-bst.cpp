class Solution {
public:
    const long long MOD = 1e9 + 7;
    vector<vector<long long>> choose;

    long long countWays(vector<int>& nums) {
        int n = nums.size();

        // Base case: only one ordering for 0, 1, or 2 elements
        if (n <= 2) {
            return 1;
        }

        int root = nums[0];

        vector<int> left, right;

        // Partition elements according to the BST root
        for (int i = 1; i < n; i++) {
            if (nums[i] < root) {
                left.push_back(nums[i]);
            } else {
                right.push_back(nums[i]);
            }
        }

        int L = left.size();
        int R = right.size();

        // Recursively count valid orderings
        long long leftWays = countWays(left);
        long long rightWays = countWays(right);

        // Interleave left and right subtree elements
        long long ways = choose[L + R][L];
        ways = ways * leftWays % MOD;
        ways = ways * rightWays % MOD;

        return ways;
    }

    int numOfWays(vector<int>& nums) {
        int n = nums.size();

        // Precompute combinations using Pascal's triangle
        choose.assign(n, vector<long long>(n, 0));

        for (int i = 0; i < n; i++) {
            choose[i][0] = choose[i][i] = 1;

            for (int j = 1; j < i; j++) {
                choose[i][j] =
                    (choose[i - 1][j - 1]
                     + choose[i - 1][j]) % MOD;
            }
        }

        // Subtract the original ordering
        return (countWays(nums) - 1 + MOD) % MOD;
    }
};