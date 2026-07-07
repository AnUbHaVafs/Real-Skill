/*
Form 1 -
    subsset sum -related pbs:
    1. find subset sum equals T.
    2. For queries Q, cache dp across queries by switiching from sum_taken -> sum_left that depends only on T given (rather how much we collected from front/prev levels)
    3. Generate Solutions (retrace + backptr) - look at code
    Retrace - go the dirn of ans (and keep printing the take case)
    Backtrack - store the transition using key at each config/level which leads us to the final/best ans.
*/

/*
Form 2 - ending at i
    LIS using form 1 and then form 2 - TC = O(N^2)
    Practice Problems - (B - Frog 2) + (ACODE - Alphacode)
    Decompose into k subbarrs

Form 2 - Practice
    # of distinct subsqs.
    LCS of 3 Strings
    Count LIS

Form 2 - Grid Based Applications
    # of paths from (1,1) to (N,M) with walls #. (when I'm at curr config/level - I have to take contr. of it (imp) & move further or prev.)
    max/min Sum of Cost with similar setup like above.
    Maximum Area of Square
    Number of Paths in Grid + unblock k cells
    The Witcher II - min initial health req to reach end cell. ----(good ques & code logic)----
*/

/*
Form 3 - lcs-related
    LCS concepts (2 & 3 strings)
    Diff Uitiliy - find len & generate/print ----(good ques & code logic)----
        If x = AATU, y = ATUA:
        Diff Utility = -A A T U +A (to print) & (len = 5)
        Note:
        1. x = LCS + (-ve chars in diff_utility)
           y = LCS + (+ve chars in diff_utility)
        2. In case of stroing backptr, always take the last base only (exact one) in order to save as much as states into backptr as possible
           & apply checks instead of pruning
    F - LCS (find len & print LCS)
    Edit Distance - insert/remove/replace to make string s1 equals s2.
*/

/*
Form 4 -
    Rod-cutting problem
    Determine min cuts in an arr such that each part is a Palindrome (Form 2 + Form 4) ----(good ques & code logic)----
    Merge Elements 1 - merge 2 continuous ele into 1 - benefit = x*y, merge_val = (x+y)%100 ----(good ques & code logic)----
    Destroy Coloured Gemstones - merge 2 non-continuous ele into 1
        Interval DP with “merging after clearing middle” / “Delay deletion to merge later”
        Instead of deleting arr[l] immediately:
            wait
            find a matching arr[k]
            remove everything in between
            then remove them together
    Matrix Chain Mulitplication
    Print MCM order -> ((1 2) 3) -->
            1. every no. will have some open brac. & some close brac.
            2. Find optimal path that leads to ans using backptr[l][r] = mid. saving optimal mid for every [l to r].
            3. For every l,r-> opb[l]++; clb[r]++; do the trans. accordingly.

Form 5 -
    Subtraction Game
    All Forms Chart


Learning more Ideas - 1
    LIS nlogn (len + print)
    Longest Bitonic subs (hint: find LIS ending at i)
    Generate n-len binary string taht does not contain "0100" as a 1. Subsequence, 2. Substring
        Ideas:
            1. Prefix Match
            2. Building Automata
            3. Last three (mask for config) / how to maintain lastThree -> [((x<<1)|y) & N]
    Distinct subsequences of string s [extend only from last matching chars to current i-1]
    Distinct substrings of string s + (no duplicates substrings of len>=100) -- [total - duplicates under len<=100]
    whytof's game - 2 piles stones game problem (O(N^3)-> O(N^2)?)
    Count of Binary Strings - [ to generate b.s of len n acorss all queries we need to make our rec independent
                              of n therefore, starting generating from n->1 levels and
                              start matching from end only which create automata from end -
                              -- always always start from stae=0 and ban the state=4 ]

Learning More Ideas - 2
    maximum score - carry sum in state only
    Convex Polygon Triangulation
    balanced bracket sequence - [1. whenever pb says sum of n*n (or smth) is <10^6 (smth) Always make dp array dynamic]
                                [2. Apply mod if given (res of 2 mod can also greater than mod so apply mod on ans too)]
    Maximum K Subarrays Sum - (TODO)

DP Practice Level 1
    I-coins (probability of more heads than tails)
    Make Palindrome - easy peasy
    Bricks Colouring -
        V.Imp. 3-observations -
        1. starting next index rather than initial index bc we need to account for what is prev_taken +
        2. if equal then 1-choice else m-1 choices,
        3. Base case at len n not at last index n-1
    Maximum Sum in Grid - [V.IMP Observation - "sum of n×m over all test cases does not exceed 10^5 ==> means N^2*M --> time complexity will pass given that n<m write 2 cases for if m<=n & n<m.]
                          [2 ptrs + kadane's algo]
    Sort the strings -

DP Practice Level 2
    Maximum Area of Rectangle - always look for allowed tc in grid + form2 related pbs.
    Uncommon Subsequences - form 3 easy but + (nice pre-computation what is the first matching char index for s[i] in string t before j, using carry forward the last matching char until new match found in t)
    Word break - Transtions on states are far better then considering them in states.
                for ex - string formed till yet => storing this in state would trouble us in - creating string-based cache and overflow the R.S.S.
                therefore, doing transtions from curr i till j until that matching word in found in dict is far better.
    Maximising the cost
    Remove Marbles - form 4 + merge non-contiguous elements version (+ carry info for matching arr[l])
    Mountain Array II - n - (max len mountain (Mountain Array I))
    Merge Elements 2 - ----(good ques & very nice observation on merging values range)----
    Scrambled String - form 4 + good varaition (carry the starting index of (to match with) string s2)

Digit Dp
    Digit Sum - carry digits sum [(sum+i)%D]
    D-magic number - parity + how to carry even/odd positions for generated number without carrying leading zeroes cnt.
    Maximum XOR - carry number with mod [(10*num + i)%D] + binary + contribution at level in ans. (+ 2^(len-level-1)*xor_val_lvl)
    The Larger String - putting char at curr level and can make reverse both 0(greater) or 1(samller or equal) but at the end
                        rev tight should be 1 only so that lexicographically rev_string_gen > given_string.

DP on Tree (Mixed Problems):
    Nastia Plays with a Tree -
        0. Convert a Tree -> a bamboo (To Find - [min op/deleted edges ?] AND [track which is deleted and which is added])
        1. Break entire tree (dfs1) -> group of bamboos (with property of [bamboo definition] - a node will not have any child with deg>2 AND does not contain more than 2 child)
        2. On the basis of above - easy to track deleted edges (those deleted)
        3. Get the endpoints/leaf nodes for a bamboos (dfs2) (either 1 or 2 size).
        4. Noe just add the endpoints of all bamboo's leaf nodes to add the edges - added edges found.
    F - Select Edges -
        0. Find the maximum possible total weight of the chosen edges (upto N) given degree constraints.
        1. Base: "Don't connect to any child" & get best ans for curr node. (like taking best sum from each child subtrees using their all degree capacities)
        2. Delta - "Change in base/profit/ans If I take the node-v1 edge" + now we can take deg[v]-1 edges sum from v's subtree.
        3. Sort deltas and get best.
        Think as is - knapsack on tree.
        Basically, we are finding the best ans for a node from 2 choices either purely from child subtrees(at most k)
        Or partial from child's subtree + curr edge (node-v) (at most k-1 edges)
    V- Subtree
        1. ----(good ques & code logic)---- prefixProd * suffixProduct (in-out dp variant)
    E - Tree Painting
        1. calculating the base - vairant problem.
*/

/*
Pending:
1. DP on Tress platform problems
2. Dp optimizations video
3. Little and Elephant - dp on bitmask
4. SOS DP
*/