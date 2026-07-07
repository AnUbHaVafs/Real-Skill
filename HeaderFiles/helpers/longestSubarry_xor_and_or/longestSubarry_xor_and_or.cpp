#include<bits/stdc++.h>
using namespace std;

class Solution
{
    // 2 Ideas: 
    // 1. There will be log(A[i]) bit flips/poss. ANDs segment from [i...n-1];
    // 2. We can extend this prev_ends to backwards, new_ends with max ranges

    // Output:
    // from index i--> if we end at [l..r] then AND is x; // using new_ends
public:
    int longestSubarray(vector<int> &nums)
    {
        int n = nums.size();
        map<int, int> prev_ends;
        // map<int, int> all_ands_freq;
        for (int i = n - 1; i >= 0; i--)
        {
            map<int, int> new_ends;
            // new_ends--> & val x ending at y;
            for (auto v : prev_ends)
            {
                new_ends[nums[i] & v.first] = max(new_ends[nums[i] & v.first], v.second);
            }
            new_ends[nums[i]] = max(new_ends[nums[i]], i);
            prev_ends = new_ends;
            // cout<<"Starting at index "<<i<<": "<<endl;
            // for(auto en:new_ends){
            // cout<<en.first<<" "<<en.second<<endl;
            // }
            vector<pair<int, int>> ranges(new_ends.begin(), new_ends.end());
            reverse(ranges.begin(), ranges.end());
            for (int en = 0; en < ranges.size(); en++)
            {
                if(en==0){
                // [i...ranges[en].second] -> ranges[en].first
                cout<<i<<" "<<ranges[en].second<<"-->"<<ranges[en].first<<endl;
                }
                else cout<<ranges[en-1].second+1<<" "<<ranges[en].second<<"-->"<<ranges[en].first<<endl;
            }
        }
        return 0;
    }
};

int main(){
    
}