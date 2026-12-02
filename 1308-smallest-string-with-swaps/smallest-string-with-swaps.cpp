class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);

        function<int(int)> find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        auto unite = [&](int a, int b) {
            int ra = find(a), rb = find(b);
            if (ra != rb) parent[ra] = rb;
        };

        for (auto& p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        string result = s;
        for (auto& [root, indices] : groups) {
            vector<char> chars;
            for (int idx : indices) chars.push_back(s[idx]);
            sort(chars.begin(), chars.end());
            sort(indices.begin(), indices.end());
            for (int k = 0; k < indices.size(); k++) {
                result[indices[k]] = chars[k];
            }
        }

        return result;
    }
};