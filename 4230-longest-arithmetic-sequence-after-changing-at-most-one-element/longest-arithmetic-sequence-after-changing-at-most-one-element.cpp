
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        if (n <= 2) return n;

        vector<int> L(n, 1), R(n, 1);
        vector<int> leftDiff(n, 0), rightDiff(n, 0);

        for (int i = 1; i < n; i++) {
            leftDiff[i] = nums[i] - nums[i - 1];
            L[i] = 2;

            if (i >= 2 && leftDiff[i] == leftDiff[i - 1]) {
                L[i] = L[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            rightDiff[i] = nums[i + 1] - nums[i];
            R[i] = 2;

            if (i + 2 < n && rightDiff[i] == rightDiff[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        int ans = max(L[n - 1], R[0]);

        ans = max(ans, L[n - 2] + 1);
        ans = max(ans, R[1] + 1);

        for (int i = 1; i < n - 1; i++) {
            ans = max(ans, L[i - 1] + 1);
            ans = max(ans, R[i + 1] + 1);

            long long gap = (long long)nums[i + 1] - nums[i - 1];

            if (gap % 2 == 0) {
                long long d = gap / 2;

                int left = 1, right = 1;

                if (leftDiff[i - 1] == d) {
                    left = L[i - 1];
                }

                if (rightDiff[i + 1] == d) {
                    right = R[i + 1];
                }

                ans = max(ans, left + 1 + right);
            }
        }

        return ans;
    }
};
