
class Solution {
public:

    // Kahn's Algorithm
    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree) {

        int n = adj.size();

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> ans;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for (int i = 0; i < adj[node].size(); i++) {
                int v = adj[node][i];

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

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m;
                m++;
            }
        }

        // Step 2: Create two graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Step 3: Build dependency graphs
        for (int i = 0; i < n; i++) {

            for (int j = 0; j < beforeItems[i].size(); j++) {

                int prev = beforeItems[i][j];

                // Item dependency: prev -> i
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency
                if (group[prev] != group[i]) {

                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological sort both graphs
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        // Step 5: Store items according to their groups
        vector<vector<int>> orderedGroups(m);

        for (int i = 0; i < itemOrder.size(); i++) {

            int item = itemOrder[i];

            orderedGroups[group[item]].push_back(item);
        }

        // Step 6: Combine groups in topological order
        vector<int> ans;

        for (int i = 0; i < groupOrder.size(); i++) {

            int g = groupOrder[i];

            for (int j = 0; j < orderedGroups[g].size(); j++) {
                ans.push_back(orderedGroups[g][j]);
            }
        }

        return ans;
    }
};
