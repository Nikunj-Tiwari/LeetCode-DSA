class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        return sumOfMax(nums, n) - sumOfMin(nums, n);
    }

private:
    long long sumOfMax(vector<int>& nums, int n) {
        vector<int> leftLess(n), rightLessEq(n);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] < nums[i]) st.pop();
            leftLess[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] <= nums[i]) st.pop();
            rightLessEq[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long result = 0;
        for (int i = 0; i < n; i++) {
            long long leftCount = i - leftLess[i];
            long long rightCount = rightLessEq[i] - i;
            result += (long long)nums[i] * leftCount * rightCount;
        }
        return result;
    }

    long long sumOfMin(vector<int>& nums, int n) {
        vector<int> leftGreater(n), rightGreaterEq(n);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] > nums[i]) st.pop();
            leftGreater[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] >= nums[i]) st.pop();
            rightGreaterEq[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long result = 0;
        for (int i = 0; i < n; i++) {
            long long leftCount = i - leftGreater[i];
            long long rightCount = rightGreaterEq[i] - i;
            result += (long long)nums[i] * leftCount * rightCount;
        }
        return result;
    }
};