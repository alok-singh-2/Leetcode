
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if(parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if(a == b) return;

        if(sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        sz.assign(n, 1);

        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> ans;

        for(int i = 0; i < requests.size(); i++) {

            int u = requests[i][0];
            int v = requests[i][1];

            int pu = find(u);
            int pv = find(v);

            if(pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool valid = true;

            for(int j = 0; j < restrictions.size(); j++) {

                int a = find(restrictions[j][0]);
                int b = find(restrictions[j][1]);

                if((a == pu && b == pv) ||
                   (a == pv && b == pu)) {

                    valid = false;
                    break;
                }
            }

            if(valid) {
                unite(pu, pv);
                ans.push_back(true);
            }
            else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};
