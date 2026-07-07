#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 1000;
bool dp[MAXN + 1][MAXN + 1];

// Optimized precompute function
void precompute()
{
    for (int a = 0; a <= MAXN; ++a)
    {
        for (int b = 0; b <= MAXN; ++b)
        {
            if (a == 0 && b == 0)
            {
                dp[a][b] = false; // Base case: no tiles, lose
                continue;
            }

            bool canWin = false;

            // Check if taking from pile A leads to a losing position for opponent
            if (a > 0 && !dp[a - 1][b])
                canWin = true;
            // Check if taking from pile B leads to a losing position for opponent
            if (b > 0 && !dp[a][b - 1])
                canWin = true;
            // Check if taking from both piles leads to a losing position for opponent
            if (a > 0 && b > 0 && !dp[a - 1][b - 1])
                canWin = true;

            dp[a][b] = canWin;
        }
    }
}

string whoWins(int a, int b)
{
    return dp[a][b] ? "Player 1 wins" : "Player 2 wins";
}

int main()
{
    precompute();

    int a, b;
    cout << "Enter two pile sizes (0 <= a,b <= 1000): ";
    cin >> a >> b;

    cout << whoWins(a, b) << endl;

    return 0;
}
