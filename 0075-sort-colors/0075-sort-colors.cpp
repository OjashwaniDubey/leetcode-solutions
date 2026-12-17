class Solution {
public:
    void sortColors(vector<int>& nums) {
        int n = nums.size();
        //int count0 = 0;
        //int count1 = 0;
        //int count2 = 0;
        //for(int i = 0; i < n; i++){
        //    if(nums[i] == 0) count0++;
        //    if(nums[i] == 1) count1++;
        //    if(nums[i] == 2) count2++;
        //}
        //int i = 0;
        //while(count0 > 0){
        //    nums[i] = 0;
        //    count0--;
        //    i++;
        //}
        //while(count1 > 0){
        //    nums[i] = 1;
        //    count1--;
        //    i++;
        //}
        //while(count2 > 0){
        //    nums[i] = 2;
        //    count2--;
        //    i++;
        //}
        int l = 0;
        int mid = 0;
        int h = n-1;
        while(mid <= h){
            if(nums[mid] == 0){
                swap(nums[l], nums[mid]);
                l++;
                mid++;
            }
            else if(nums[mid] == 1) mid++;
            else if(nums[mid] == 2){
                swap(nums[h], nums[mid]);
                h--;
            }
        }
    }
};