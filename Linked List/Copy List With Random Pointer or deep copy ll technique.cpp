
#include <bits/stdc++.h>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode *random;
    ListNode() : val(0), next(nullptr), random(nullptr) {}
    ListNode(int x) : val(x), next(nullptr), random(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next), random(nullptr) {}
    ListNode(int x, ListNode *next, ListNode *random) : val(x), next(next), random(random) {}
};

/*

Input Format
Each of the next lines contains the node value and the random index in the list to which the random pointer is pointing. If the random index is 
−1, then the random pointer is pointing at null.

Output Format
For each node in the copied list, output the node value and the value of the node pointed to by its random pointer (or
−1 if it is null), each on a new line, in the order of the list.
*/

// if u want to create deep copy of ll just make it's random pointer points to next node of org. ll.

// main logic 
ListNode* copyRandomList(ListNode* head) {
    if(head == NULL) return NULL;
    ListNode* cur = head;
    while(cur != NULL) {
        ListNode* temp = cur->next;
        cur->next = new ListNode(cur->val);
        cur->next->next = temp;
        cur = temp;
    }
    cur = head;
    while(cur != NULL) {
        cur->next->random = cur->random?cur->random->next:cur->random;
        cur = cur->next->next;
    }
    
    ListNode* original = head, *copy = head->next;
    ListNode* ans = copy;
    while(copy != NULL && original != NULL) {
        original->next = original->next->next;
        copy->next = copy->next?copy->next->next:copy->next;
        original = original->next;
        copy = copy->next;
    }
    return ans;
}


ListNode* GetList(vector<pair<int,int>> &num) {
    int n = (int)num.size();
    vector<ListNode*> copy(n);

    ListNode* head = NULL;
    ListNode* cur = NULL;

    for(int i = 0; i < n; i++) {
        ListNode* temp = new ListNode(num[i].first);
        copy[i] = temp;
        if(!head) {
            head = temp;
            cur = temp;
        }
        else {
            cur->next = temp;
            cur = cur->next;
        }
    }

    for(int i = 0; i < n; i++) {
        if(num[i].second == -1) continue;
        copy[i]->random = copy[num[i].second];
    }

    return head;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n;
    cin >> n;

    vector<pair<int,int>> num(n);

    for(int i = 0; i < n; i++) {
        cin >> num[i].first >> num[i].second;
    }

    ListNode* head = GetList(num);

    ListNode* ans = copyRandomList(head);

    while(ans) {
        cout << ans->val << " ";
        if(ans->random) cout << ans->random->val << "\n";
        else cout << "-1\n";
        ans = ans->next;
    }
    
    return 0;
}
