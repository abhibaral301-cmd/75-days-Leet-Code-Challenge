class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        for(const auto& s: strs) {
            auto tmp = s;
            sort(tmp.begin(), tmp.end());
            groups[tmp].push_back(s);
        }
        vector<vector<string>> result;
        for(auto& [key, words]: groups) {
            result.emplace_back(std::move(words));
        }
        return result;
    }
};