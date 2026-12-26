class Solution {
  public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();
        vector<pair<int, int>> valPos(n);
        for (int i = 0; i < n; i++) {
            valPos[i] = {arr[i], i};
        }

        // Sort by value to get the original positions in sorted value order
        sort(valPos.begin(), valPos.end());

        int deques = 1;
        for (int i = 1; i + 1 < n; i++) {
            if (valPos[i].second > valPos[i - 1].second &&
                valPos[i].second > valPos[i + 1].second) {
                deques++;
            }
        }

        return deques;
    }
};