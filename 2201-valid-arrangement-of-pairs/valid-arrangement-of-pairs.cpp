class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> outDegree, inDegree;

        for (auto& p : pairs) {
            graph[p[0]].push_back(p[1]);
            outDegree[p[0]]++;
            inDegree[p[1]]++;
        }

        int startNode = pairs[0][0];
        for (auto& p : pairs) {
            int node = p[0];
            if (outDegree[node] - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        unordered_map<int, int> edgePtr;
        for (auto& [node, neighbors] : graph) {
            edgePtr[node] = 0;
        }

        vector<int> path;
        vector<int> stack = {startNode};

        while (!stack.empty()) {
            int node = stack.back();
            if (edgePtr[node] < (int)graph[node].size()) {
                int nextNode = graph[node][edgePtr[node]];
                edgePtr[node]++;
                stack.push_back(nextNode);
            } else {
                path.push_back(node);
                stack.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> result;
        for (int i = 0; i + 1 < (int)path.size(); i++) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};