class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupCount = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groupCount++;
            }
        }

        vector<vector<int>> groupGraph(groupCount);
        vector<int> groupIndegree(groupCount, 0);
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        for (int i = 0; i < n; i++) {
            for (int before : beforeItems[i]) {
                itemGraph[before].push_back(i);
                itemIndegree[i]++;

                if (group[before] != group[i]) {
                    groupGraph[group[before]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        auto topoSort = [](int size, vector<vector<int>>& graph, vector<int>& indegree) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < size; i++) {
                if (indegree[i] == 0) q.push(i);
            }
            vector<int> order;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                order.push_back(u);
                for (int v : graph[u]) {
                    if (--indegree[v] == 0) q.push(v);
                }
            }
            return order;
        };

        vector<int> groupOrder = topoSort(groupCount, groupGraph, groupIndegree);
        vector<int> itemOrder = topoSort(n, itemGraph, itemIndegree);

        if ((int)groupOrder.size() != groupCount || (int)itemOrder.size() != n) {
            return {};
        }

        vector<vector<int>> itemsInGroup(groupCount);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};