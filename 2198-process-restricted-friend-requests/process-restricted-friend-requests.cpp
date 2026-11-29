
class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        vector<bool> ans;

        for (auto &req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);

            if (u == v) {
                ans.push_back(true);
                continue;
            }

            bool valid = true;

            for (auto &r : restrictions) {
                int a = find(r[0]);
                int b = find(r[1]);

                if ((a == u && b == v) || (a == v && b == u)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                parent[u] = v;
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};
