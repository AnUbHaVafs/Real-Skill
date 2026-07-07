// class Solution
// {
// public:
//     int countLocalMaximums(vector<vector<int>> &matrix)
//     {

//         int n = matrix.size(), m = matrix[0].size();

//         vector<pair<int, int>> pos[201];

//         for (int i = 0; i < n; i++)
//         {
//             for (int j = 0; j < m; j++)
//             {
//                 pos[matrix[i][j]].push_back({i, j});
//             }
//         }

//         int ans = 0;

//         for (int i = 0; i < n; i++)
//         {

//             for (int j = 0; j < m; j++)
//             {

//                 int curr = matrix[i][j];

//                 if (curr == 0)
//                     continue;

//                 int s_row = i - curr, e_row = i + curr;
//                 int s_col = j - curr, e_col = j + curr;

//                 bool ok = true;

//                 // only search for larger values
//                 for (int val = curr + 1; val <= 200 && ok; val++)
//                 {

//                     for (auto &p : pos[val])
//                     {

//                         int ii = p.first;
//                         int jj = p.second;

//                         if (ii < max(0, s_row) || ii > min(n - 1, e_row))
//                             continue;

//                         if (jj < max(0, s_col) || jj > min(m - 1, e_col))
//                             continue;

//                         if ((ii == s_row && jj == s_col) ||
//                             (ii == s_row && jj == e_col) ||
//                             (ii == e_row && jj == s_col) ||
//                             (ii == e_row && jj == e_col) ||
//                             (ii == i && jj == j))
//                             continue;

//                         ok = false;
//                         break;
//                     }
//                 }

//                 if (ok)
//                     ans++;
//             }
//         }

//         return ans;
//     }
// };