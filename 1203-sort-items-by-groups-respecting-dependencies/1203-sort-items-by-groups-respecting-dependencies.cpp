
class Solution {
public:

    // Topological Sort using Kahn's Algorithm (BFS)
    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree) {

        queue<int> q;
        vector<int> ans;

        // Push all nodes having indegree 0
        for (int i = 0; i < adj.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            ans.push_back(node);

            for (int neighbor : adj[node]) {

                indegree[neighbor]--;

                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        // Cycle detected if all nodes aren't processed
        if (ans.size() != adj.size()) {
            return {};
        }

        return ans;
    }


    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // STEP 1: Assign unique groups to ungrouped items

        int groupCount = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groupCount++;
            }
        }


        // STEP 2: Create two graphs

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(groupCount);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(groupCount, 0);


        // STEP 3: Build both graphs

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                // Same group: dependency inside item graph
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Different groups: dependency between groups
                if (group[prev] != group[i]) {

                    groupGraph[group[prev]].push_back(group[i]);

                    groupIndegree[group[i]]++;
                }
            }
        }


        // STEP 4: Topological sort of items

        vector<int> sortedItems =
            topoSort(itemGraph, itemIndegree);

        if (sortedItems.empty()) {
            return {};
        }


        // STEP 5: Topological sort of groups

        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree);

        if (sortedGroups.empty()) {
            return {};
        }


        // STEP 6: Store sorted items according to their groups

        vector<vector<int>> groupItems(groupCount);

        for (int item : sortedItems) {
            groupItems[group[item]].push_back(item);
        }


        // STEP 7: Construct final answer

        vector<int> ans;

        for (int g : sortedGroups) {

            for (int item : groupItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
