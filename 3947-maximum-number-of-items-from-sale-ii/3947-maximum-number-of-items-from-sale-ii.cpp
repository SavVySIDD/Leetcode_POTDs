class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // freq[f] = number of item types with factor f.
        vector<int> freq(n + 1, 0);

        for (const auto& item : items) {
            freq[item[0]]++;
        }

        // divisible[f] = number of item types whose factor
        // is divisible by f.
        vector<int> divisible(n + 1, 0);

        for (int f = 1; f <= n; f++) {
            for (int multiple = f; multiple <= n; multiple += f) {
                divisible[f] += freq[multiple];
            }
        }

        // Process item types from cheapest to most expensive.
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        long long remaining = budget;
        long long answer = 0;
        int minPrice = items[0][1];

        for (const auto& item : items) {
            int factor = item[0];
            int price = item[1];

            // Two ordinary copies of the cheapest item cost no more
            // than one bonus-earning purchase of this type.
            if ((long long)price >= 2LL * minPrice) {
                break;
            }

            // Exclude the current item type itself.
            int freeLimit = divisible[factor] - 1;

            long long copies = min(
                (long long)freeLimit,
                remaining / price
            );

            // Each of these purchased copies gives one free copy.
            answer += 2 * copies;
            remaining -= copies * price;
        }

        // Spend the remaining budget on the cheapest item.
        answer += remaining / minPrice;

        return (int)answer;
    }
};