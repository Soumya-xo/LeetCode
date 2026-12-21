class Solution {
    int memo[41][41][2000];
    
    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }
        if (memo[i][j][diff + 1000] != -1) {
            return memo[i][j][diff + 1000];
        }
        
        if (i < s1.size() && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < s1.size() && isdigit(s1[k]); ++k) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + num, s1, s2)) {
                    return memo[i][j][diff + 1000] = true;
                }
            }
            return memo[i][j][diff + 1000] = false;
        }
        
        if (j < s2.size() && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < s2.size() && isdigit(s2[k]); ++k) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - num, s1, s2)) {
                    return memo[i][j][diff + 1000] = true;
                }
            }
            return memo[i][j][diff + 1000] = false;
        }
        
        if (diff > 0) {
            if (j < s2.size() && dfs(i, j + 1, diff - 1, s1, s2)) {
                return memo[i][j][diff + 1000] = true;
            }
        } else if (diff < 0) {
            if (i < s1.size() && dfs(i + 1, j, diff + 1, s1, s2)) {
                return memo[i][j][diff + 1000] = true;
            }
        } else {
            if (i < s1.size() && j < s2.size() && s1[i] == s2[j]) {
                if (dfs(i + 1, j + 1, 0, s1, s2)) {
                    return memo[i][j][diff + 1000] = true;
                }
            }
        }
        
        return memo[i][j][diff + 1000] = false;
    }
    
public:
    bool possiblyEquals(string s1, string s2) {
        memset(memo, -1, sizeof(memo));
        return dfs(0, 0, 0, s1, s2);
    }
};