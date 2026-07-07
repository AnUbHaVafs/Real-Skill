#include <bits/stdc++.h>
using namespace std;

int N;
int M;

vector<string> splitString(string str){
    vector<string> fullphrase;
    string word="";
    for(int i=0;i<str.size();i++){
        string s(1,str[i]);
        if(s==" "){
            fullphrase.push_back(word);
            word="";
        }
        else{
            word+=s;
        }
    }
    fullphrase.push_back(word);
    return fullphrase;
}

vector<string> removeInSignWords(vector<string> &phrase, unordered_map<string, int> &inSgnWords){
    vector<string> filterWords;
    for(auto word: phrase){
        if(!inSgnWords[word]){
            filterWords.push_back(word);
        }
    }
    return filterWords;
}

bool allWordsGetACM(unordered_map<int, int> &wordMatched)
{
    cout<<"----"<<endl;
    for(auto charMatchFreqinWord: wordMatched){
        cout<<charMatchFreqinWord.second<<" ";
        if (charMatchFreqinWord.second==0)return false;
    }
    cout<<endl;
    return true;
}

string ABB; 
vector<string> PHRASE;

int rec(int i, int j, int k, unordered_map<int, int> &wordMatched)
{
    // if(k>0)cout<<"helllo";
    // cout << i << j << ABB << k<< endl;
    // pruning
    // base case
    if (tolower(PHRASE[i][j]) == tolower(ABB[k])  && k + 1 == M )
    {
        wordMatched[i]++;
        if(allWordsGetACM(wordMatched)){
            cout << "hello" << endl;
            wordMatched[i]--;
            return 1;
        }
            wordMatched[i]--;
        
    }

    if (tolower(PHRASE[i][j]) == tolower(ABB[k])  && k + 1 == M)
    {
        wordMatched[i]++;
        if (!allWordsGetACM(wordMatched))
        {
            wordMatched[i]--;
            cout<<"NO"<<endl;
            return 0;
        }
            wordMatched[i]--;
        return 0;
    }

    if(i==N){
        // cout<<"OK"<<endl;
        return 0;
    }
    // cache check
    // compute and transition
    int ans=0;
    if (tolower(PHRASE[i][j]) == tolower(ABB[k]))
    {
        wordMatched[i]++;
        if (j + 1 < PHRASE[i].size())
        {
            ans += rec(i, j + 1, k+1, wordMatched);
        }
        ans+=rec(i+1,0,k+1, wordMatched);
        wordMatched[i]--;
    }
    else{
        if (j + 1 < PHRASE[i].size())
        {
            ans += rec(i, j + 1, k, wordMatched);
        }
        if(wordMatched[i]){
            ans += rec(i + 1, 0, k, wordMatched);
        }
    }
    // save and return
    return ans;
}

void solve2(string &abb, vector<string> &phrase, unordered_map<string, int> &inSgnWords)
{
    ABB = abb;
    M = abb.size();
    vector<string> signWords = removeInSignWords(phrase, inSgnWords);
    N = signWords.size();
    unordered_map<int,int> wordMatched;
    for(int i=0;i<N;i++){
        wordMatched[i]=0;
    }
    PHRASE = signWords;
    int l =0;
    cout << "---->" << rec(0, 0, l, wordMatched);
    cout<<"Here: "<<endl;
    // cout<<N<<M<<ABB<<endl;

    cout<<ABB<<endl;
    for(auto word:PHRASE){
        cout<<word<<endl;
    }
}

void solve()
{
    int n;
    cin>>n;
    // cout<<n<<endl;
    unordered_map<string,int> inSgnWords;
    while(n--){
        string word;
        cin>>word;
        inSgnWords[word]++;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string phraseAndAbb;
    getline(cin, phraseAndAbb);
    // cout<<phraseAndAbb<<endl;
    vector<string> abbAndPhrase = splitString(phraseAndAbb);
    string abb = abbAndPhrase[0];
    vector<string> phrase(abbAndPhrase.begin() + 1, abbAndPhrase.end());
    // cout<<"phrase: "<<endl;
    // for(auto word:phrase){
        // cout<<word<<" ";
    // }
    // cout<<endl;
    // cout<<abb<<endl;
    // cout<<endl;

    solve2(abb, phrase, inSgnWords);
}

int main()
{
    int tt = 1;
    // cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}