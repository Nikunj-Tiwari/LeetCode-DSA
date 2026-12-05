class Solution {
public:
    string resultingString(string s) {
        string st;
        for (char c : s) {
            if (!st.empty() && areConsecutive(st.back(), c)) {
                st.pop_back();
            } else {
                st.push_back(c);
            }
        }
        return st;
    }

private:
    bool areConsecutive(char a, char b) {
        if (abs(a - b) == 1) return true;
        if ((a == 'a' && b == 'z') || (a == 'z' && b == 'a')) return true;
        return false;
    }
};