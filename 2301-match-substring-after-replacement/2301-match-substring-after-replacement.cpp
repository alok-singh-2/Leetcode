class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {

        bool mp[128][128] = {false};

        for(int i = 0; i < mappings.size(); i++) {
            char oldChar = mappings[i][0];
            char newChar = mappings[i][1];

            mp[oldChar][newChar] = true;
        }

        int n = s.size();
        int m = sub.size();

        for(int i = 0; i <= n - m; i++) {

            bool flag = true;

            for(int j = 0; j < m; j++) {

                if(s[i+j] != sub[j] && !mp[sub[j]][s[i+j]]) {
                    flag = false;
                    break;
                }
            }

            if(flag) {
                return true;
            }
        }

        return false;
    }
};