class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = sub.size();
        unordered_map<char,unordered_set<char>> og;
        for (auto& a: mappings) og[a[0]].insert(a[1]);

        for (int i = 0; i + n <= s.size(); i++){
            bool state = true;
            for (int j = 0; state && j < n; j++){
                char a = sub[j];
                char b = s[i+j];

                if (a != b && !og[a].count(b))
                    state =  false;
            }
            if (state) return true;
        }
        return false;
    }
};