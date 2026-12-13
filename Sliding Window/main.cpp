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


int longestOnes(vector<int>& nums, int k) {
        
    int n = nums.size();
    int left = 0, right = 0;
    int maxLen = 0;
    int zerosFlipped = 0;

    while(right < n) {

        // expand
        if(nums[right] == 0) {
            zerosFlipped++;
        }

        // Invalid window -> shrink until validity restored
        while(zerosFlipped > k) {

            if(nums[left] == 0) {
                zerosFlipped--;
            }
            left++;
        }

        maxLen = max(maxLen, right - left + 1);
        right++;
    }

    return maxLen;
}

bool checkInclusion(string s1, string s2) {
    int k = s1.size();
    int left = 0, right = 0;
    int n = s2.size();

    int hashArr[26] = {0};

    for(int i = 0; i < k; i++) {
        hashArr[s1[i] - 'a']++;
    }

    while(right < n) {

        // expand
        hashArr[s2[right] - 'a']--;

        if(right - left + 1 == k) {
            bool invalid = 0;
            // check window is valid
            for(int i = 0; i < 26; i++) {
                if(hashArr[i] != 0) {

                    invalid = 1;

                    // if invalid -> shrink
                    hashArr[s2[left] - 'a']++;
                    left++;

                    break;
                } 
            }

            if(invalid == 0) return true;
        }
        right++;
    }
    return false;
}


int main()
{
    // int target = 7;
    // vector<int> nums = {2, 3, 1, 2, 4, 3};

    // cout << "Minimum Subarray Sum <= target : " << minSubArrayLen(target, nums) << endl;

    // vector<int> nums = {0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1};
    // int k = 3;  

    // cout<< "Max Consecutive ones : " << longestOnes(nums, k) << endl;


    string s1 = "ab";
    string s2 = "eidboaoo";

    if(checkInclusion(s1, s2)) {
        cout<< "True" << endl;
    } else cout<< "False" << endl;

    return 0;
}
