#include <bits/stdc++.h>
using namespace std;

int lengthOfLongestSubstring(string s)
{
    int n = s.size();

    int left = 0, right = 0;
    unordered_map<char, int> mp;
    int maxLen = 0;

    while (right < n)
    {

        // expand and update the state
        mp[s[right]]++;

        // if not valid -> shrink Shrink until the window contains no duplicate characters.
        while (mp[s[right]] > 1)
        {
            mp[s[left]]--;
            left++;
        }

        // if valid
        int len = right - left + 1;
        maxLen = max(maxLen, len);

        right++;
    }
    return maxLen;
}

int minSubArrayLen(int target, vector<int> &nums)
{
    int n = nums.size();
    int left = 0, right = 0;
    int minLen = n + 1;
    int windowSum = 0;

    while(right < n) {

        // Expand and include the new element
        windowSum += nums[right];

        // if window becomes valid
        while(windowSum >= target) {

            // update minLen
            minLen = min(minLen, right - left + 1);

            // shrink to find valid smaller subarray
            windowSum -= nums[left];
            left++;
        }

        right++;

    }

    if(minLen == n + 1) {
        return 0;
    } 
    return minLen;
}
int main()
{
    int target = 7;
    vector<int> nums = {2, 3, 1, 2, 4, 3};

    cout << "Minimum Subarray Sum <= target : " << minSubArrayLen(target, nums) << endl;
    return 0;
}
