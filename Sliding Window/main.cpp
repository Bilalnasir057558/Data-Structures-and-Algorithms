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

    while (right < n)
    {

        // Expand and include the new element
        windowSum += nums[right];

        // if window becomes valid
        while (windowSum >= target)
        {

            // update minLen
            minLen = min(minLen, right - left + 1);

            // shrink to find valid smaller subarray
            windowSum -= nums[left];
            left++;
        }

        right++;
    }

    if (minLen == n + 1)
    {
        return 0;
    }
    return minLen;
}

int longestOnes(vector<int> &nums, int k)
{

    int n = nums.size();
    int left = 0, right = 0;
    int maxLen = 0;
    int zerosFlipped = 0;

    while (right < n)
    {

        // expand
        if (nums[right] == 0)
        {
            zerosFlipped++;
        }

        // Invalid window -> shrink until validity restored
        while (zerosFlipped > k)
        {

            if (nums[left] == 0)
            {
                zerosFlipped--;
            }
            left++;
        }

        maxLen = max(maxLen, right - left + 1);
        right++;
    }

    return maxLen;
}

bool checkInclusion(string s1, string s2)
{
    int k = s1.size();
    int left = 0, right = 0;
    int n = s2.size();

    int hashArr[26] = {0};

    for (int i = 0; i < k; i++)
    {
        hashArr[s1[i] - 'a']++;
    }

    while (right < n)
    {

        // expand
        hashArr[s2[right] - 'a']--;

        if (right - left + 1 == k)
        {
            bool invalid = 0;
            // check window is valid
            for (int i = 0; i < 26; i++)
            {
                if (hashArr[i] != 0)
                {

                    invalid = 1;

                    // if invalid -> shrink
                    hashArr[s2[left] - 'a']++;
                    left++;

                    break;
                }
            }

            if (invalid == 0)
                return true;
        }
        right++;
    }
    return false;
}

vector<int> findAnagrams(string s, string p)
{
    int n = s.size();
    int k = p.size();
    int freq[26] = {0};
    int left = 0, right = 0;
    vector<int> result = {};

    for (int i = 0; i < k; i++)
    {
        freq[p[i] - 'a']++;
    }

    while (right < n)
    {

        // Expand window by including s[right]
        freq[s[right] - 'a']--;

        // Keep window size at most k
        if (right - left + 1 > k)
        {
            freq[s[left] - 'a']++;
            left++;
        }

        // Check validity once window reaches size k
        if (right - left + 1 == k)
        {
            bool invalid = false;
            for (int i = 0; i < 26; i++)
            {

                if (freq[i] != 0)
                {
                    invalid = true;
                    freq[s[left] - 'a']++;
                    left++;

                    break;
                }
            }

            if (!invalid)
            {
                result.push_back(left);
            }
        }
        right++;
    }

    return result;
}

int characterReplacement(string s, int k)
{
    int n = s.size();
    int left = 0, right = 0;
    int maxLen = 0;
    int maxFreq = 0;
    int freq[26] = {0};

    while (right < n)
    {

        // expand and calculate most frequent element
        freq[s[right] - 'A']++;
        maxFreq = max(maxFreq, freq[s[right] - 'A']);

        // shrink when replacements in the current winow exceeds k
        while ((right - left + 1) - maxFreq > k)
        {
            freq[s[left] - 'A']--;
            left++;
        }

        maxLen = max(maxLen, right - left + 1);
        right++;
    }
    return maxLen;
}

int longestSubarray(vector<int> &nums)
{
    int n = nums.size();
    int left = 0, right = 0;
    int maxLen = 0;
    int zerosCount = 0;

    while (right < n)
    {

        // expand
        if (nums[right] == 0)
        {
            zerosCount++;
        }

        // shrink when number of zeros exceeds 1, b/c if two zeros appear in a window, one is deleted and other remains giving invalid window (maximum ones required and one element should be deleted).
        while (zerosCount > 1)
        {
            if (nums[left] == 0)
            {
                zerosCount--;
            }
            left++;
        }

        // valid window - atmost one zero
        maxLen = max(maxLen, right - left + 1);
        right++;
    }

    return maxLen - 1;
}

int atmostK(vector<int> &nums, int k)
{
    int n = nums.size();
    int left = 0, right = 0;
    unordered_map<int, int> mp;
    int ans = 0;

    while (right < n)
    {

        // expand the window
        mp[nums[right]]++;

        while (mp.size() > k)
        {
            mp[nums[left]]--;

            // if frequency becomes 0, remove the key
            if (mp[nums[left]] == 0)
            {
                mp.erase(nums[left]);
            }
            left++;
        }

        ans += (right - left + 1);
        right++;
    }
    return ans;
}

int subarraysWithKDistinct(vector<int> &nums, int k)
{
    return atmostK(nums, k) - atmostK(nums, k - 1);
}

string minWindow(string s, string t)
{
    int m = s.size();
    int n = t.size();

    int minLen = INT_MAX;
    int start = 0;
    int missing = t.size();

    int freq[256] = {0};

    int left = 0, right = 0;

    for (char c : t)
    {
        freq[c]++;
    }

    while (right < m)
    {

        // expand the window - if incoming character is still required ->
        // decrement missing
        char c = s[right];

        if (freq[c] > 0)
        {
            missing--;
        }

        freq[c]--;

        // if nothing is required -> window is valid as it contains all the
        // characters is t -> shrink while it remains valid
        while (missing == 0)
        {

            if (right - left + 1 < minLen)
            {
                minLen = right - left + 1;
                start = left;
            }

            char c = s[left];
            freq[c]++;

            // if required character is removed -> increment missing
            if (freq[c] > 0)
            {
                missing++;
            }
            left++;
        }

        right++;
    }

    if (minLen != INT_MAX)
    {
        return s.substr(start, minLen);
    }
    return "";
}

int main()
{
    // int target = 7;
    // vector<int> nums = {2, 3, 1, 2, 4, 3};

    // cout << "Minimum Subarray Sum <= target : " << minSubArrayLen(target, nums) << endl;

    // vector<int> nums = {0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1};
    // int k = 3;

    // cout<< "Max Consecutive ones : " << longestOnes(nums, k) << endl;

    // string s1 = "ab";
    // string s2 = "eidboaoo";

    // if(checkInclusion(s1, s2)) {
    //     cout<< "True" << endl;
    // } else cout<< "False" << endl;

    // string s = "abab";
    // string p = "ab";

    // vector<int> res = findAnagrams(s, p);

    // for(int i = 0; i < res.size(); i++) {
    //     cout<< res[i] << " ";
    // }
    // cout<< endl;

    // string s = "AABA";
    // int k = 0;

    // cout << "Longest Repeating Character Substring : " << characterReplacement(s, k) << endl;

    // vector<int> nums = {1, 2, 1, 2, 3};
    // cout << "Subarray with K distinct : " << subarraysWithKDistinct(nums, 2) << endl;

    string s = "ADOBECODEBANC";
    string t = "ABC";

    string res = minWindow(s, t);
    cout << "Minimum Window Substring : " << res << endl;
    return 0;
}
