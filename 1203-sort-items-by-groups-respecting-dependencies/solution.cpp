class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> indegree(n, 0);
        for (int i = 0; i < n; i++) {
            for (int v : adj[i]) {
                indegree[v]++;
            }
        }
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        vector<int>ans;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ans.push_back(u);
            for (int v : adj[u]) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        if (ans.size() != n) {
            return {};
        }
        return ans;
    }
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        int totalGroups = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups;
                totalGroups++;
            }
        }
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);
        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                if (group[i] == group[j]) {
                    itemGraph[j].push_back(i);
                } else {
                    groupGraph[group[j]].push_back(group[i]);
                }
            }
        }
        vector<int> groupOrder = topoSort(groupGraph);
        vector<int> itemOrder = topoSort(itemGraph);
        if (groupOrder.empty() || itemOrder.empty()) {
            return {};
        }
        vector<vector<int>> itemsInGroup(totalGroups);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }
        vector<int> ans;
        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }
        return ans;
    }
};