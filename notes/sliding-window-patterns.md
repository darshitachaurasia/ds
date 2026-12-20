# Sliding window patterns (C++)

## Fixed-size window
Maintain the sum or frequency of exactly k elements. Add the incoming element and remove the outgoing element before evaluating the next window.

## Minimum-length window with sum at least target
For positive integers, expand the right boundary and shrink while the sum is at least target.

```cpp
int minSubArrayLen(int target, const vector<int>& nums) {
    int left = 0, best = INT_MAX;
    long long sum = 0;
    for (int right = 0; right < (int)nums.size(); ++right) {
        sum += nums[right];
        while (left <= right && sum >= target) {
            best = min(best, right - left + 1);
            sum -= nums[left++];
        }
    }
    return best == INT_MAX ? 0 : best;
}
```

Time: O(n). Auxiliary space: O(1). Assumes a positive target and positive array elements; negative values invalidate the monotonic shrinking argument.

Examples: target 7, [2,3,1,2,4,3] -> 2; target 10, [1,2,3] -> 0.

## Frequency-based windows
- Longest repeating character replacement: maintain character counts and shrink when window length minus maximum frequency exceeds k.
- Minimum window substring: track how many distinct required characters meet their required frequency; shrink while all requirements are met.

## Common mistakes
- Moving the left pointer without removing its contribution.
- Confusing minimum valid windows with maximum valid windows.
- Using lowercase character offsets for uppercase input.
- Returning a substring when no valid window was found.
