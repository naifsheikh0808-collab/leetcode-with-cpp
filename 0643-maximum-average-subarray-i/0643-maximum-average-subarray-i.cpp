class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        int windowSum = 0;
        
        for(int i=0; i<k; i++){     //making window of size K
            windowSum += nums[i];
        }
        
        int maxWindow = windowSum;

        for(int i=k; i<nums.size(); i++){       //sliding the window by 1 index.
            windowSum += nums[i];
            windowSum -= nums[i-k];

            maxWindow = max(maxWindow, windowSum);  //comparing the current window with previous one.
        }

        return (double) maxWindow/k;    //return the Avg. of the max window (in decimal)
    }
};