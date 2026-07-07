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
    Distinct subsequences of string s
    Distinct substrings of string s + (no duplicates substrings of len>=100)
    2 piles stones game problem

Learning More Ideas - 2    
*/