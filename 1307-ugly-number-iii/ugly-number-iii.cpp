
class Solution {
public:
    long long lcm(long long a, long long b) {
        return a / gcd(a, b) * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);

        auto count = [&](long long x) {
            return x / a + x / b + x / c
                 - x / ab - x / bc - x / ac
                 + x / abc;
        };

        long long left = 1, right = 2000000000LL;

        while (left < right) {
            long long mid = left + (right - left) / 2;

            if (count(mid) >= n)
                right = mid;
            else
                left = mid + 1;
        }

        return left;
    }
};
