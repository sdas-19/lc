class Solution {
public:
    int shadowPairs(vector<int>& nums) {
        int n = static_cast<int>(nums.size());

      
        vector<int> vals = nums;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        unordered_map<int, int> val_to_idx;
        val_to_idx.reserve(vals.size());
        for (int i = 0; i < static_cast<int>(vals.size()); ++i) {
            val_to_idx[vals[i]] = i;
        }




        vector<vector<int>> groups(vals.size());
        for (int i = 0; i < n; ++i) {
            groups[val_to_idx[nums[i]]].push_back(i);
        }

        auto merge_and_count = [&](const vector<int>& left, const vector<int>& right) -> pair<vector<int>, int> {
            vector<int> merged;
            merged.reserve(left.size() + right.size());
            int cnt = 0;

            vector<int> stk1;
            vector<pair<int, int>> stk2;
            size_t i = 0;

            for (int idx : right) {
                while (i < left.size() && left[i] < idx) {
                    while (!stk1.empty() && stk1.back() < nums[left[i]]) {
                        stk1.pop_back();
                    }
                    if (!stk2.empty()) {
                        stk2.back().second = min(stk2.back().second, static_cast<int>(stk1.size()));
                    }
                    stk1.push_back(nums[left[i]]);
                    merged.push_back(left[i]);
                    ++i;
                }

                while (!stk2.empty() && stk2.back().first >= nums[idx]) {
                    int base = stk2.back().second;
                    stk2.pop_back();
                    if (!stk2.empty()) {
                        stk2.back().second = min(stk2.back().second, base);
                    }
                }

                int blocked = !stk2.empty() ? stk2.back().second : 0;
                cnt += static_cast<int>(stk1.size()) - blocked;
                stk2.emplace_back(nums[idx], static_cast<int>(stk1.size()));
                merged.push_back(idx);
            }

            while (i < left.size()) {
                merged.push_back(left[i]);
                ++i;
            }

            return {merged, cnt};
        };

        int result = 0;
        while (groups.size() > 1) {
            vector<vector<int>> new_groups;
            new_groups.reserve((groups.size() + 1) / 2);

            for (size_t i = 0; i + 1 < groups.size(); i += 2) {
                auto [merged, cnt] = merge_and_count(groups[i], groups[i + 1]);
                result += cnt;
                new_groups.push_back(move(merged));
            }

            if (groups.size() % 2 == 1) {
                new_groups.push_back(move(groups.back()));
            }
            groups = move(new_groups);
        }

        return result;
        
    }
};