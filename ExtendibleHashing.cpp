#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> buckets(1000001);
vector<int> directory(1000001, -1);
int global_depth = 0;
vector<int> local_depth(1000001, 0);
int capacity;
set<int> availabe_buckets;
int gd_buckets = 1;
void display()
{
    if (directory[0] == -1)
    {
        cout << "No Data to display\n";
        return;
    }
    cout << "Global Depth: " << global_depth << "\n";
    for (int i = 0; i < (1 << global_depth); i++)
    {
        cout << "[ ";
        for (int j = global_depth - 1; j >= 0; j--)
        {
            (i & (1 << j)) == 0 ? cout << 0 : cout << 1;
        }
        cout << " ] ---> ";
        cout << "( Local Depth: " << local_depth[directory[i]] << " )[ ";
        for (int j = 0; j < buckets[directory[i]].size(); j++)
        {
            cout << buckets[directory[i]][j] << " ";
        }
        cout << "]\n";
    }
}

void double_directory()
{
    int size = (1 << global_depth);
    for (int i = 0; i < size; i++)
    {
        directory[i + size] = directory[i];
    }
    global_depth++;
    gd_buckets = 0;
}

void split_bucket(int n)
{
    int old_index = directory[(n & ((1 << global_depth) - 1))];
    int new_bucket_index = *(availabe_buckets.begin());
    availabe_buckets.erase(*(availabe_buckets.begin()));
    vector<int> temp;
    int l_depth = local_depth[old_index];
    for (int i = 0; i < capacity; i++)
    {
        if ((buckets[old_index][i] & (1 << l_depth)))
        {
            buckets[new_bucket_index].push_back(buckets[old_index][i]);
        }
        else
        {
            temp.push_back(buckets[old_index][i]);
        }
    }
    buckets[old_index] = temp;
    int n1 = n & ((1 << l_depth) - 1);
    for (int i = 0; i < (1 << global_depth); i++)
    {
        if ((i & ((1 << l_depth) - 1)) == n1)
        {
            if (i & (1 << l_depth))
            {
                directory[i] = new_bucket_index;
            }
            else
            {
                directory[i] = old_index;
            }
        }
    }
    local_depth[old_index]++;
    local_depth[new_bucket_index] = local_depth[old_index];
    if (local_depth[old_index] == global_depth)
    {
        gd_buckets += 2;
    }
}

void insert(int n)
{
    if (global_depth == 0 && directory[0] == -1)
    {
        availabe_buckets.erase(0);
        directory[0] = 0;
    }
    int index = (n & ((1 << global_depth) - 1));
    bool found = false;
    for (int i = 0; i < buckets[directory[index]].size(); i++)
    {
        if (buckets[directory[index]][i] == n)
        {
            found = true;
            break;
        }
    }
    if (found == true)
    {
        cout << "Element with same value already present\n";
        return;
    }

    while (buckets[directory[index]].size() == capacity)
    {
        if (local_depth[directory[index]] == global_depth)
        {
            double_directory();
        }
        split_bucket(n);
        index = (n & ((1 << global_depth) - 1));
    }
    buckets[directory[index]].push_back(n);
}

void merge_if_possible(int index)
{
    int b_index = directory[index];
    int l_depth = local_depth[b_index];
    int sibling_index;
    if (index & (1 << (l_depth - 1)))
    {
        sibling_index = (index & ((1 << (l_depth - 1)) - 1));
    }
    else
    {
        sibling_index = (index & ((1 << (l_depth - 1)) - 1)) + (1 << (l_depth - 1));
    }
    if (buckets[directory[index]].size() + buckets[directory[sibling_index]].size() <= capacity && local_depth[directory[sibling_index]] == l_depth)
    {
        for (int i = 0; i < buckets[directory[sibling_index]].size(); i++)
        {
            buckets[directory[index]].push_back(buckets[directory[sibling_index]][i]);
        }
        buckets[directory[sibling_index]].clear();
        availabe_buckets.insert(directory[sibling_index]);
        if (local_depth[directory[sibling_index]] == global_depth)
        {
            gd_buckets -= 2;
        }
        local_depth[directory[sibling_index]] = 0;
        for (int i = 0; i < (1 << global_depth); i++)
        {
            if ((i & ((1 << (l_depth - 1)) - 1)) == (index & ((1 << (l_depth - 1)) - 1)))
            {
                directory[i] = directory[index];
            }
        }
        local_depth[directory[index]]--;
        merge_if_possible(index);
    }
    else
    {
        return;
    }
}

void reduce_directory()
{
    int size = (1 << (global_depth - 1));
    global_depth--;
    set<int> bi;
    for (int i = 0; i < size; i++)
    {
        if (bi.count(directory[i]) == 0 && local_depth[directory[i]] == global_depth)
        {
            gd_buckets++;
            bi.insert(directory[i]);
        }
        directory[i + size] = -1;
    }
}

void deleten(int n)
{
    if (global_depth == 0)
    {
        int x = 0;
        for (auto it : availabe_buckets)
        {
            if (it != x)
            {
                break;
            }
            x++;
        }
        if (buckets[x].size() == 0)
        {
            cout << "No such element found\n";
        }
        else
        {
            vector<int> temp;
            for (int i = 0; i < buckets[x].size(); i++)
            {
                if (buckets[x][i] == n)
                {
                    continue;
                }
                else
                {
                    temp.push_back(buckets[x][i]);
                }
            }
            buckets[x] = temp;
        }
        if (buckets[x].size() == 0)
        {
            availabe_buckets.insert(x);
            directory[0] = -1;
        }
        return;
    }
    int index = (n & ((1 << global_depth) - 1));
    vector<int> temp;
    bool found = false;
    for (int i = 0; i < buckets[directory[index]].size(); i++)
    {
        if (buckets[directory[index]][i] == n)
        {
            found = true;
        }
        else
        {
            temp.push_back(buckets[directory[index]][i]);
        }
    }
    if (found == false)
    {
        cout << "No such element found\n";
        return;
    }
    buckets[directory[index]] = temp;
    merge_if_possible(index);
    while (gd_buckets == 0)
    {
        reduce_directory();
    }
}

int main()
{

    for (int i = 0; i < 1000001; i++)
    {
        availabe_buckets.insert(i);
    }
    cout << "Enter the capacity of each bucket: ";
    cin >> capacity;
    cout << "Input one of the following operations in:\n";
    cout << "For Insertion: I {number}\n";
    cout << "For Deletion: D {number}\n";
    cout << "To Show: S\n";
    cout << "To Exit: E\n";
    while (true)
    {

        string operation;
        cin >> operation;
        if (operation == "I")
        {
            int n;
            cin >> n;
            insert(n);
        }
        else if (operation == "D")
        {
            int n;
            cin >> n;
            deleten(n);
        }
        else if (operation == "S")
        {
            display();
        }
        else
        {
            break;
        }
    }
    return 0;
}