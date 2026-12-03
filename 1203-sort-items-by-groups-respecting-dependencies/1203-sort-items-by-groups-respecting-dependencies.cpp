class Solution {
public:
    void topo(int g, vector<vector<int>>& beforeGroups, vector<int>& groupOrder, vector<bool>& avail) {
        if (!avail[g]) return;
        avail[g] = false;
        for (auto &child : beforeGroups[g]) {
            topo(child, beforeGroups, groupOrder, avail);
        }
        groupOrder.push_back(g);
    }
    bool cycles(vector<vector<int>>& beforeGroups, vector<int>& groupOrder) {
        unordered_map<int, int> pos;
        for (int i = 0; i < groupOrder.size(); ++i) pos[groupOrder[i]] = i;
        for (int g = 0; g < beforeGroups.size(); ++g) {
            for (auto &child : beforeGroups[g]) {
                if (pos[g] < pos[child]) {
                    return true;
                }
            }
        }
        return false;
    }
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = m;
                ++m;
            }
        }
        vector<vector<int>> groupItems(m, vector<int>(0));
        vector<unordered_set<int>> beforeGroupsSet(m, unordered_set<int>());
        for (int i = 0; i < n; ++i) {
            groupItems[group[i]].push_back(i);
            for (auto &child : beforeItems[i]) {
                if (group[i] != group[child]) beforeGroupsSet[group[i]].insert(group[child]);
            }
        }
        vector<vector<int>> beforeGroups(m, vector<int>(0));
        for (int i = 0; i < m; ++i) {
            for (auto &g : beforeGroupsSet[i]) beforeGroups[i].push_back(g);
        }
        vector<int> groupOrder;
        groupOrder.reserve(m);
        vector<bool> avail(m, true);
        for (int g = 0; g < m; ++g) {
            if (avail[g]) topo(g, beforeGroups, groupOrder, avail);
        }
        if (cycles(beforeGroups, groupOrder)) return {};
        avail.reserve(n);
        for (int i = 0; i < n-m; ++i) avail.push_back(false);
        vector<int> itemOrder;
        itemOrder.reserve(n);
        for (int o = 0; o < m; ++o) {
            int g = groupOrder[o];
            for (int i = 0; i < n; ++i) avail[i] = false;
            for (auto &item : groupItems[g]) avail[item] = true;
            for (auto &item : groupItems[g]) {
                if (avail[item]) topo(item, beforeItems, itemOrder, avail);
            }
        }
        if (cycles(beforeItems, itemOrder)) return {};
        return itemOrder;
    }
};