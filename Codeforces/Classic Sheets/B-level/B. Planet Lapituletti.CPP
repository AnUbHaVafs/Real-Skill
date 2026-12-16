#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define ALL(x) (x).begin(), (x).end()
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
#define mp(x, y) make_pair(x, y)
#define el '\n'
#define yes cout << "YES" << el
#define no cout << "NO" << el
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
#define printArr(arr, n)        \
    do {                        \
        for(int i = 0; i < n; i++) \
            cout << arr[i] << " "; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

unordered_map<char,char> mp;
int h, m;

string getTimeString(int currH, int currM){
    string revTime = "00:00";
    if(currH<10){
        revTime[1] = (currH+'0');
    }
    else{
        string s = to_string(currH);
        revTime[0] = s[0]; revTime[1] = s[1];
    }
    if(currM<10){
        revTime[4] = (currM+'0');
    }
    else{
        string s = to_string(currM);
        revTime[3] = s[0]; revTime[4] = s[1];
    }
    return revTime;
}

string getRevTime(string time){
    string rev = "00:00";
    for(int i=0; i<time.length(); i++){
        if(time[i]==':')continue;
        rev[i] = mp[time[i]];
    }
    reverse(ALL(rev));
    return rev;
}

bool isValid(string s){
    for(auto c: s){
        if(c=='-')return false;
    }
    int s1 = stoi(s.substr(0,2));
    int s2 = stoi(s.substr(3,2));
    if(s1<h && s2<m)return true;
    return false;
}

void solve()
{    
    cin>>h>>m;
    string time;
    cin>>time;

    string currTimeH = time.substr(0,2);
    string currTimeM = time.substr(3,2);
    int th=stoi(currTimeH), tm=stoi(currTimeM);
    int currTh = th, currTm = tm;
    string res = "";
    do{
        // cout<<currTh<<" "<<currTm<<endl;
        string currTimeString = getTimeString(currTh, currTm);
        string revTime = getRevTime(currTimeString);
        bool is_valid = isValid(revTime);
        string arr[2] = {currTimeString, revTime};
        // printArr(arr, 2);
        // cout<<is_valid<<endl;
        if(is_valid){
            res = currTimeString;
            break;
        }
        else{
            currTm++;
            if(currTm==m){
                currTm = 0;
                currTh++;
                if(currTh==h)currTh=0;
            }
            // cout<<currTh<<" "<<currTm<<endl;
        }
    }while((currTh!=th || currTm!=tm));
    cout<<res<<endl;
}

int main()
{
    IOS
    mp['0']='0';
    mp['1']='1';
    mp['2']='5';
    mp['3']='-';
    mp['4']='-';
    mp['5']='2';
    mp['6']='-';
    mp['7']='-';
    mp['8']='8';
    mp['9']='-';
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}

/*
#include <bits/stdc++.h>
using namespace std;

int mirror[10] = {0,1,5,-1,-1,2,-1,-1,8,-1}; // -1 = no valid mirror digit

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int T; cin >> T;
    while (T--) {
        int h, m; cin >> h >> m;
        string t; cin >> t;
        int th = (t[0]-'0')*10 + (t[1]-'0');
        int tm = (t[3]-'0')*10 + (t[4]-'0');

        for (int i = 0; i < h * m; i++) {
            int H = (th + (tm + i) / m) % h;
            int M = (tm + i) % m;

            int d1 = H/10, d2 = H%10, d3 = M/10, d4 = M%10;
            if (mirror[d1]!=-1 && mirror[d2]!=-1 && mirror[d3]!=-1 && mirror[d4]!=-1) {
                int rH = mirror[d4]*10 + mirror[d3];
                int rM = mirror[d2]*10 + mirror[d1];
                if (rH < h && rM < m) {
                    printf("%02d:%02d\n", H, M);
                    break;
                }
            }
        }
    }
}
*/