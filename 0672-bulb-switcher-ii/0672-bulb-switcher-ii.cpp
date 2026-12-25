class Solution {
public:
    int flipLights(int n, int presses) {
        int m = min(n, 6);
        int buttons[4] = {};

        for (int j = 1; j <= m; ++j) {
            int bit = 1 << (j - 1);
            buttons[0] |= bit;
            buttons[j % 2 == 0 ? 1 : 2] |= bit;

            if (j % 3 == 1)
                buttons[3] |= bit;
        }
        unordered_set<int> states;
        for (int mask = 0; mask < 16; ++mask) {
            int count = __builtin_popcount(mask);
            if (count > presses || (presses - count) % 2 != 0)
                continue;

            int state = (1 << m) - 1;
            for (int i = 0; i < 4; ++i) {
                if (mask & (1 << i))
                    state ^= buttons[i];}
            states.insert(state);
        }

        return states.size();
    }
};