#include<iostream>
using namespace std;

int main(){
    int t;
    cin>>t;
    while(t--){
        string curr_pos;
        cin>>curr_pos;
        char col = (curr_pos[0]);
        char row = (curr_pos[1]);
        // cout<<col<<row<<endl;
        for(int i=1;i<=8;i++){
            if(i==(row-'0'))continue;
            string s(1, col);
            string could_move = s+to_string(i);
            cout<<could_move<<endl;
        }
        string cols[] = {"a","b","c","d","e","f","g","h"};
        for(int i=1;i<=8;i++){
            string s(1, row);
            string st(1, col);
            if (cols[i-1] == st)
                continue;
            string could_move = cols[i-1] + (row);
            cout<<could_move<<endl;
        }
    }
    return 0;
}