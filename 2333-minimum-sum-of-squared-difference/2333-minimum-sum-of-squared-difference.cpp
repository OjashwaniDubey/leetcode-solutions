
class Solution {
public:
    long long minSumSquareDiff(vector<int>& nums1,
                               vector<int>& nums2,
                               int k1, int k2) {
        int n = nums1.size();
        long long k = 1LL * k1 + k2;

        vector<int> d(n);
        int maxDiff = 0;
        long long total = 0;

        for (int i = 0; i < n; i++) {
            d[i] = abs(nums1[i] - nums2[i]);
            maxDiff = max(maxDiff, d[i]);
            total += d[i];
        }

        // Enough operations to make every difference zero.
        if (total <= k) return 0;

        // Minimum operations required to reach level L.
        auto cost = [&](int L) -> long long {
            long long operations = 0;

            for (int x : d) {
                if (x > L) {
                    operations += x - L;
                }
            }

            return operations;
        };

        // Find the smallest feasible level.
        int low = 0, high = maxDiff;

        while (low < high) {
            int mid = low + (high - low) / 2;

            if (cost(mid) <= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        int L = low;
        long long remaining = k - cost(L);

        // Reduce every difference to at most L.
        long long ans = 0;

        for (int x : d) {
            long long value = min(x, L);
            ans += value * value;
        }

        // Use remaining operations to reduce L to L - 1.
        ans -= remaining * (2LL * L - 1);

        return ans;
    }
};
