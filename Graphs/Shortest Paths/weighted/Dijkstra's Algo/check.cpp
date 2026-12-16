struct Group {
    ll pos, speed;
    bool neverMerges;      // true => this is a final, surviving group
    ll mergeTimeNum, mergeTimeDen; // else merge time = mergeTimeNum / mergeTimeDen
};

class Solution {
public:
    int countGroups(vector<int>& position, vector<int>& speed, int distance) {
        int n = position.size();
        stack<Group> st;

        for (int i = n - 1; i >= 0; i--) {
            ll curPos = position[i];
            ll curSpeed = speed[i];
            bool curNeverMerges = false;
            ll curMergeNum = 0, curMergeDen = 1;

            while (!st.empty()) {
                Group& top = st.top();

                // Time for robot i to close the gap with the group on top of the stack
                ll initialGap = top.pos - curPos;

                bool candNeverMerges = false;
                ll candMergeNum = 0, candMergeDen = 1;

                if (initialGap <= distance) {
                    // Already within range: merges immediately (t = 0)
                    candMergeNum = 0;
                    candMergeDen = 1;
                } else if (curSpeed > top.speed) {
                    // Faster than the group ahead: gap shrinks, will merge later
                    candMergeNum = initialGap - distance;
                    candMergeDen = curSpeed - top.speed;
                } else {
                    // Gap never shrinks below distance: never merges with this group
                    candNeverMerges = true;
                }

                // Does robot i reach the top group before the top group itself
                // gets absorbed into whatever is further right?
                bool reachesBeforeTopMerges;
                if (top.neverMerges) {
                    reachesBeforeTopMerges = true;
                } else if (candNeverMerges) {
                    reachesBeforeTopMerges = false;
                } else {
                    // candMergeNum/candMergeDen <= top.mergeTimeNum/top.mergeTimeDen
                    reachesBeforeTopMerges =
                        (candMergeNum * top.mergeTimeDen <= top.mergeTimeNum * candMergeDen);
                }

                if (reachesBeforeTopMerges) {
                    curNeverMerges = candNeverMerges;
                    curMergeNum = candMergeNum;
                    curMergeDen = candMergeDen;
                    break;
                }

                // Top group is absorbed before robot i would ever reach it, so drop it
                st.pop();
            }

            if (st.empty()) {
                curNeverMerges = true; // nothing left to the right to merge with
            }

            st.push({curPos, curSpeed, curNeverMerges, curMergeNum, curMergeDen});
        }

        int groupCount = 0;
        while (!st.empty()) {
            if (st.top().neverMerges) groupCount++;
            st.pop();
        }
        return groupCount;
    }
};