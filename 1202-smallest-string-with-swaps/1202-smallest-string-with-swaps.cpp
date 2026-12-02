
class Solution {
public:
    vector<int> parent, size;

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    void unionSet(int u, int v) {
        u = find(u);
        v = find(v);

        if (u == v) return;

        if (size[u] < size[v]) {
            swap(u, v);
        }

        parent[v] = u;
        size[u] += size[v];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        size.resize(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        for (int i = 0; i < pairs.size(); i++) {
            unionSet(pairs[i][0], pairs[i][1]);
        }

        unordered_map<int, vector<char>> mp;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            mp[root].push_back(s[i]);
        }

        for (auto &it : mp) {
            sort(it.second.begin(), it.second.end(), greater<char>());
        }

        for (int i = 0; i < n; i++) {
            int root = find(i);

            s[i] = mp[root].back();
            mp[root].pop_back();
        }

        return s;
    }
};
