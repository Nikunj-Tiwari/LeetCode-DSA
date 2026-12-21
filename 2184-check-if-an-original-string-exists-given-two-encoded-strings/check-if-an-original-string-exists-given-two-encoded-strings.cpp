class Solution {
public:
    string s1, s2;
    int n, m;
    unordered_map<long long, int> memo;

    bool solve(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        long long key = (((long long)i * (m + 1) + j) * 2001) + (diff + 1000);
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;

        bool res = false;

        if (diff > 0) {
            // s1 is ahead; s2 must catch up
            if (j < m && isalpha(s2[j])) {
                res = solve(i, j + 1, diff - 1);
            }
            if (!res && j < m && isdigit(s2[j])) {
                int num = 0, k = j;
                while (k < m && isdigit(s2[k])) {
                    num = num * 10 + (s2[k] - '0');
                    k++;
                    if (solve(i, k, diff - num)) { res = true; break; }
                }
            }
        } else if (diff < 0) {
            // s2 is ahead; s1 must catch up
            if (i < n && isalpha(s1[i])) {
                res = solve(i + 1, j, diff + 1);
            }
            if (!res && i < n && isdigit(s1[i])) {
                int num = 0, k = i;
                while (k < n && isdigit(s1[k])) {
                    num = num * 10 + (s1[k] - '0');
                    k++;
                    if (solve(k, j, diff + num)) { res = true; break; }
                }
            }
        } else {
            if (i < n && j < m && isalpha(s1[i]) && isalpha(s2[j])) {
                if (s1[i] == s2[j]) res = solve(i + 1, j + 1, 0);
            } else {
                if (!res && i < n && isdigit(s1[i])) {
                    int num = 0, k = i;
                    while (k < n && isdigit(s1[k])) {
                        num = num * 10 + (s1[k] - '0');
                        k++;
                        if (solve(k, j, num)) { res = true; break; }
                    }
                }
                if (!res && j < m && isdigit(s2[j])) {
                    int num = 0, k = j;
                    while (k < m && isdigit(s2[k])) {
                        num = num * 10 + (s2[k] - '0');
                        k++;
                        if (solve(i, k, -num)) { res = true; break; }
                    }
                }
            }
        }

        memo[key] = res;
        return res;
    }

    bool possiblyEquals(string str1, string str2) {
        s1 = str1;
        s2 = str2;
        n = s1.size();
        m = s2.size();
        memo.clear();
        return solve(0, 0, 0);
    }
};