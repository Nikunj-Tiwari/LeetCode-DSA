
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        vector<int> prefix(n + 1, m + 1);
        vector<int> suffix(n + 1, -1);
        prefix[0] = 0;

        for (int i = 0; i < n; i++) {
            int j = prefix[i];

            while (j < m && s[i] != t[j]) {
                j++;
            }

            if (j < m) {
                prefix[i + 1] = j + 1;
            }
        }
        suffix[n] = m;

        for (int i = n - 1; i >= 0; i--) {
            int j = suffix[i + 1] - 1;

            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            if (j >= 0) {
                suffix[i] = j;
            }
        }
        if (prefix[n] <= m) {
            return true;
        }

        for (int i = 0; i < n; i++) {
            if (prefix[i] < suffix[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
