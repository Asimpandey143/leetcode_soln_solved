class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(nextGroupId);
        vector<int> groupIndegree(nextGroupId, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemGraph[prev].push_back(curr);
                itemIndegree[curr]++;

                if (group[prev] != group[curr]) {
                    groupGraph[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        auto topoSort = [](int totalNodes, const vector<vector<int>>& adj, vector<int> indegree) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < totalNodes; ++i) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(totalNodes);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : adj[u]) {
                    if (--indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            if (static_cast<int>(order.size()) != totalNodes) {
                return {};
            }
            return order;
        };

        vector<int> sortedGroups = topoSort(nextGroupId, groupGraph, groupIndegree);
        if (sortedGroups.empty()) {
            return {};
        }

        vector<int> sortedItems = topoSort(n, itemGraph, itemIndegree);
        if (sortedItems.empty()) {
            return {};
        }

        vector<vector<int>> itemsInGroup(nextGroupId);
        for (int item : sortedItems) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : sortedGroups) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};