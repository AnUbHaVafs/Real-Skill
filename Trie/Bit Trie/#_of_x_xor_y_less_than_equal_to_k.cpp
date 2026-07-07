const int MAX_BITS = 31;
struct node
{
    node *child[2];
    int cnt;
    node()
    {
        child[0] = nullptr;
        child[1] = nullptr;
        cnt = 0;
    }
};

class Trie
{
    node *root;

public:
    Trie()
    {
        root = new node();
    }

    void insert(int n)
    {
        node *curr = root;
        for (int i = MAX_BITS - 1; i >= 0; i--)
        {
            int bit = (n & (1 << i)) ? 1 : 0;
            if (curr->child[bit] == nullptr)
            {
                curr->child[bit] = new node();
            }
            curr = curr->child[bit];
            curr->cnt++;
        }
    }

    int query(int y, int k)
    {
        node *curr = root;
        int res = 0;
        for (int i = MAX_BITS - 1; i >= 0; i--)
        {
            if (curr == nullptr)
            {
                break;
            }
            if ((y & (1 << i)) == (k & (1 << i)))
            {
                if ((k & (1 << i)) && curr->child[1])
                {
                    res += curr->child[1]->cnt;
                }
                curr = curr->child[0];
            }
            else
            {
                if ((k & (1 << i)) && curr->child[0])
                {
                    res += curr->child[0]->cnt;
                }
                curr = curr->child[1];
            }
        }
        return res;
    }
};

