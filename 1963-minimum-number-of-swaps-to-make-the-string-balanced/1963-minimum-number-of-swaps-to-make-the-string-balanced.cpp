class Solution {
public:
    int minSwaps(string s) {
        int balance = 0;
        int imbalance = 0;
        for(char ch : s){
            if(ch == '['){
                balance++;
            }
            else balance--;
            imbalance = max(imbalance, -balance);
        }
        return (imbalance + 1)/2;
    }
};