class Solution {
    bool visited[41][41][2001];

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        int n1 = s1.size(), n2 = s2.size();
        if (i == n1 && j == n2) {
            return diff == 0;
        }
        if (visited[i][j][diff + 1000]) {
            return false;
        }
        visited[i][j][diff + 1000] = true;

        // 1. Expand digits in s1 when s1 is not ahead
        if (i < n1 && isdigit(s1[i]) && diff <= 0) {
            int num = 0;
            for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + num)) {
                    return true;
                }
            }
            return false;
        }

        // 2. Expand digits in s2 when s2 is not ahead
        if (j < n2 && isdigit(s2[j]) && diff >= 0) {
            int num = 0;
            for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - num)) {
                    return true;
                }
            }
            return false;
        }

        // 3. Consume a letter in s2 using s1's wildcard lead
        if (diff > 0 && j < n2 && isalpha(s2[j])) {
            return dfs(s1, s2, i, j + 1, diff - 1);
        }

        // 4. Consume a letter in s1 using s2's wildcard lead
        if (diff < 0 && i < n1 && isalpha(s1[i])) {
            return dfs(s1, s2, i + 1, j, diff + 1);
        }

        // 5. Both aligned on letters — they must match
        if (diff == 0 && i < n1 && j < n2 && s1[i] == s2[j]) {
            return dfs(s1, s2, i + 1, j + 1, 0);
        }

        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(visited, 0, sizeof(visited));
        return dfs(s1, s2, 0, 0, 0);
    }
};