class Solution {
public:
    std::vector<int> toggleLightBulbs(std::vector<int>& bulbs) {
        std::vector<int> counts(101, 0);
        for(int b : bulbs){
            counts[b]++;
            
        }
        std::vector <int> result;
        for (int i = 1; i <= 100; ++i){
            if (counts[i] %2 != 0){
                result.push_back(i);
                
            }
        }
        return result;
        
    }
};