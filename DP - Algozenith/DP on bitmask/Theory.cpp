/**
  Bitmask DP - 
    1. We need to keep track of elements taken till now.
    2. N! -> 2^N time complexity. (choice at each i - take / not_take).
    3. Prominent forms - 
        dp(level, mask){}
        dp(mask){}
        dp(mask1, mask2){}
        dp(mask, k){}
 */