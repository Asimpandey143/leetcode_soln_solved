class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;
        
        vector<int> pref(n + 1, -1), suff(n + 1, m);
        
        for (int i = 0, j = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) ++j;
            pref[i + 1] = (j < m) ? j++ : m;
        }
        if (pref[n] < m) return true;
        
        for (int i = n - 1, j = m - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) --j;
            suff[i] = (j >= 0) ? j-- : -1;
        }
        
        for (int i = 0; i < n; ++i) {
            if (pref[i] + 1 < suff[i + 1]) return true;
        }
        
        return false;
    }
};