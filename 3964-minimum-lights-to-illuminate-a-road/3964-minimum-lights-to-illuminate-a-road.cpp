class Solution {
public:
    int minLights(vector<int>& a) {
        int n = a.size();
        vector<int> d(n +1, 0);

        for(int i = 0; i<n; ++i){
            if(a[i] > 0){
                d[max(0, i - a[i])]++;
                 d[min(n - 1, i + a[i]) + 1]--;
            }
        }
        vector<int> c(n, 0);
        int s = 0;
        for(int i = 0; i < n; ++i){
            s += d[i];
            c[i] = (s > 0);
        }
                
        int ans = 0;
        for(int i =0; i<n ;){
            if(c[i] == 0){
                ans++;
                i +=3;
            }else{
                i++;
            }
        }
        return ans;
    }
};