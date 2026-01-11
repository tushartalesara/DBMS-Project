
#include <bits/stdc++.h>
#include <cctype>
using namespace std;
int valid;

set<string> directory{"student", "department","study"};
struct relation
{
    string table_name;
    set<vector<string>> enteries;
    map<string, int> attributes_idx;
    vector<string> attributes;
};

relation unary_opt(char op, string qry, relation r);
relation binary_opt(char op, relation r1, relation r2);
relation user_query(string qry);
relation project(string qry, relation data);
relation rename(string qry, relation data);
relation utility(string qry, relation data);
relation select(string qry, relation data);
relation Union(relation r1, relation r2);
relation intersection(relation r1, relation r2);
relation cartesian(relation r1, relation r2);
relation set_diff(relation r1, relation r2);
relation join(relation r1, relation r2);
relation division(relation r1, relation r2);

bool union_compatible(relation r1, relation r2)
{
    if (r1.attributes != r2.attributes)
        return false;
    return true;
}
bool constant(string r)
{
    return r[0] == '\'' && r[r.size() - 1] == '\'';
}
template <typename T, typename U>
bool func(const T& a, const U& b, const string& cond)
{
    if (cond == "=")
        return a == b;
    if (cond == ">=")
        return a >= b;
    if (cond == "<=")
        return a <= b;
    if (cond == "<")
        return a < b;
    if (cond == ">")
        return a > b;
    if (cond == "!")
        return !(a == b);
    return false;
}
int int_conversion(string s)
{
    for (int i = 0; i < s.size(); i++)
        if (!isdigit(s[i]))
            return -1;
    return stoi(s);
}

string white_space(string s)
{
    s.erase(std::remove_if(s.begin(), s.end(), ::isspace),
            s.end());
    return s;
}
vector<string> breakdown(string s, char c)
{
    vector<string> v;
    stringstream ss(s);
    string partition;
    while (getline(ss, partition, c))
    {
        partition = white_space(partition);
        v.push_back(partition);
    }
    return v;
}

class Table
{
    relation data;

public:
    Table(string name)
    {
        data.table_name = name;
        load_data("relations/" + name + ".csv");
    }
    void load_data(string file_name)
    {
        ifstream file(file_name);
        if (file.is_open())
        {
            string line;
            if (getline(file, line))
            {
                istringstream ss(line);
                string partition;
                while (getline(ss, partition, ','))
                {
                    data.attributes.push_back(partition);
                    data.attributes_idx[partition] = data.attributes_idx.size() - 1;
                }
            }
            while (getline(file, line))
            {
                istringstream ss(line);
                string partition;
                vector<string> row;
                while (getline(ss, partition, ','))
                {
                    row.push_back(partition);
                }
                data.enteries.insert(row);
            }
        }
        else 
            cout << "Error opening file." << endl;
    }
    relation parse_query(string qry)
    {
        stack<pair<char, string>> t_stack;

        while (qry != data.table_name)
        {
            int a = qry.find("[");
            int b = a;
            int ct = 1;
            while (a < qry.size())
            {
                a++;
                ct += (qry[a] == '[') - (qry[a] == ']');
                if (ct <= 0)
                    break;
            }

            string args = qry.substr(b + 1, a - b - 1);
            t_stack.push({toupper(qry.front()), args});
            b = qry.find("(", a + 1);
            a = qry.size() - 1;
            while (qry[a] != ')')
                a--;
            qry = qry.substr(b + 1, a - b - 1);
            qry = white_space(qry);
            int i;
            for (i = 0; i < qry.size(); i++)
            {
                if (qry[i] != '(' || qry[qry.size() - 1 - i] != ')')
                {
                    break;
                }
            }
            qry = qry.substr(i, qry.size() - 2 * i);
        }
        relation ans = data;

        while (!t_stack.empty())
        {
            pair<char, string> x = t_stack.top();
            t_stack.pop();
            if (x.first == 'S' || x.first == 'P' || x.first == 'R')
                ans = unary_opt(x.first, x.second, ans);
            else
                ans = binary_opt(x.first, user_query(x.second), ans);
        }
        return ans;
    }
};

relation unary_opt(char op, string qry, relation r)
{
    relation ans;
    switch (op)
    {
    case 'S':
        ans = utility(qry, r);
        break;
    case 'R':
        ans = rename(qry, r);
        break;
    case 'P':
        ans = project(qry, r);
        break;
    default:
    {
        cout << "required operator does not exist: " << op << "\n";
        valid = 0;
    }
    }
    return ans;
}

relation binary_opt(char op, relation r1, relation r2)
{
    relation ans;
    switch (op)
    {
    case 'U':
        ans = Union(r1, r2);
        break;
    case 'I':
        ans = intersection(r1, r2);
        break;
    case 'C':
        ans = cartesian(r1, r2);
        break;
    case 'D':
        ans = set_diff(r1, r2);
        break;
    case 'J':
        ans = join(r1,r2);
        break;
    case 'V':
        ans = division(r1,r2);
        break;
    default:
    {
        cout << "required operator does not exist: " << op << "\n";
        valid = 0;
    }
    }

    return ans;
}
vector<string> infix_to_postfix(string qry)
{
    stack<string> t_stack;
    vector<string> postfix;
    string s = "";
    for (int i = 0; i < qry.size(); i++)
    {
        switch (qry[i])
        {
        case '(':
        {
            if (s.size())
            {
                postfix.push_back(s);
                s.clear();
            }
            t_stack.push("(");
            break;
        }

        case ')':
        {
            if (s.size())
            {
                postfix.push_back(s);
                s.clear();
            }
            while (!t_stack.empty() && t_stack.top() != "(")
            {
                postfix.push_back(t_stack.top());
                t_stack.pop();
            }
            t_stack.pop();
            break;
        }
        case '^':
        {
            if (s.size())
            {
                postfix.push_back(s);
                s.clear();
            }
            while (!t_stack.empty() && t_stack.top() != "(")
            {
                postfix.push_back(t_stack.top());
                t_stack.pop();
            }
            t_stack.push("^");
            break;
        }
        case '|':
        {
            if (s.size())
            {
                postfix.push_back(s);
                s.clear();
            }
            while (!t_stack.empty() && t_stack.top() != "(")
            {
                postfix.push_back(t_stack.top());
                t_stack.pop();
            }
            t_stack.push("|");
            break;
        }
        default:
        {
            if (qry[i] != ' ')
                s += qry[i];
        }
        }
    }
    if (s.size())
    {
        postfix.push_back(s);
        s.clear();
    }
    while (!t_stack.empty())
    {
        postfix.push_back(t_stack.top());
        t_stack.pop();
    }

    return postfix;
}
void print(relation ans)
{
    cout << "\n\n***Output Of The Entered Query***\n\n";
    int maxi = 0;
    for (auto i : ans.attributes)
    {
        maxi = max(maxi, (int)i.size());
    }
    for (auto i : ans.enteries)
    {
        for (auto j : i)
            maxi = max(maxi, (int)j.size());
    }
    int sum = maxi * ans.attributes.size();
    for (auto i : ans.attributes)
    {
        string s = i;
        cout << s;
        int diff = maxi + 2 - s.size();
        while (diff--)
            cout << " ";
    }
    cout << "\n";
    while (sum--)
        cout << "-";
    cout << "\n";
    for (auto i : ans.enteries)
    {
        for (auto j : i)
        {
            cout << j;
            int diff = maxi + 2 - j.size();
            while (diff--)
                cout << " ";
        }
        cout << "\n";
    }
}

relation utility(string qry, relation data)
{
    vector<string> postfixed_query = infix_to_postfix(qry);
    vector<relation> relations;
    for (int i = 0; i < postfixed_query.size(); i++)
    {
        if (postfixed_query[i] != "^" && postfixed_query[i] != "|")
            relations.push_back(select(white_space(postfixed_query[i]), data));
        else
            relations.push_back(data);
    }
    vector<relation> temporary_output;
    for (int i = 0; i < postfixed_query.size(); i++)
    {
        if (postfixed_query[i] == "^")
        {
            relation r1 = temporary_output.back();
            temporary_output.pop_back();
            relation r2 = temporary_output.back();
            temporary_output.pop_back();
            relation ans = r1;
            for (auto j : ans.enteries)
            {
                if (r2.enteries.find(j) == r2.enteries.end())
                    ans.enteries.erase(j);
            }
            temporary_output.push_back(ans);
        }
        else if (postfixed_query[i] == "|")
        {
            relation r1 = temporary_output.back();
            temporary_output.pop_back();
            relation r2 = temporary_output.back();
            temporary_output.pop_back();
            relation ans = r1;
            for (auto j : r2.enteries)
                ans.enteries.insert(j);
            temporary_output.push_back(ans);
        }
        else
        {
            temporary_output.push_back(relations[i]);
        }
    }
    return temporary_output.back();
}

relation condition(string cond, string qry, relation data)
{
    relation ans;
    if (cond.size() > 1)
        qry.erase(qry.begin() + qry.find(cond));
    vector<string> partition = breakdown(qry, cond[cond.size() - 1]);
    string left_part = partition[0];
    string right_part = partition[1];
    if (constant(right_part))
    {
        right_part.erase(right_part.begin());
        right_part.erase(right_part.size() - 1);
        if (!data.attributes_idx.count(left_part))
        {
            valid = 0;
            cout << "ERROR: Column does not exist\n\n";
            return ans;
        }
        ans.attributes_idx = data.attributes_idx;
        ans.attributes = data.attributes;
        for (auto i : data.enteries)
        {
            if (int_conversion(right_part) != -1 && int_conversion(i[data.attributes_idx[left_part]]) != -1 ){
                if(func(int_conversion(i[data.attributes_idx[left_part]]), int_conversion(right_part), cond))
                    ans.enteries.insert(i);
            }
            else if (func(i[data.attributes_idx[left_part]], right_part, cond))
                ans.enteries.insert(i);
        }
    }
    else
    {
        if (!data.attributes_idx.count(left_part) || !data.attributes_idx.count(right_part))
        {
            valid = 0;
            cout << "ERROR: Column does not exist\n\n";
            return ans;
        }
        ans.attributes_idx = data.attributes_idx;
        ans.attributes = data.attributes;
        for (auto i : data.enteries)
        {
            if (int_conversion(i[data.attributes_idx[right_part]]) != -1 && int_conversion(i[data.attributes_idx[left_part]]) != -1 ){

               if(func(int_conversion(i[data.attributes_idx[left_part]]), int_conversion(i[data.attributes_idx[right_part]]), cond))
                ans.enteries.insert(i);
            }
            else if (func(i[data.attributes_idx[left_part]], i[data.attributes_idx[right_part]], cond))
                ans.enteries.insert(i);
        }
    }

    return ans;
}

relation select(string qry, relation data)
{
    relation ans;
    if (qry.find(">=") < qry.size())
        ans = condition(">=", qry, data);
    else if (qry.find("<=") < qry.size())
        ans = condition("<=", qry, data);
    else if (qry.find(">") < qry.size())
        ans = condition(">", qry, data);
    else if (qry.find("<") < qry.size())
        ans = condition("<", qry, data);
    else if (qry.find("=") < qry.size())
        ans = condition("=", qry, data);
    else if (qry.find("!") < qry.size())
        ans = condition("!", qry, data);
    else
    {
        cout << "ERROR: Not enough arguments\n\n";
        valid = 0;
        return ans;
    }
    return ans;
}

relation project(string qry, relation r)
{
    vector<string> pro = breakdown(qry, ',');
    relation ans;
    if (!valid)
        return ans;
    int ct = 0;
    for (auto x : pro)
    {
        if (r.attributes_idx.find(x) == r.attributes_idx.end())
        {
            valid = 0;
            cout << "The given attribute to project does not exist";
            return ans;
        }
        ans.attributes_idx[x] = ct;
        ct++;
    }
    ans.attributes = pro;
    for (auto v : r.enteries)
    {
        vector<string> temp;
        for (auto x : pro)
        {
            temp.push_back(v[r.attributes_idx[x]]);
        }
        ans.enteries.insert(temp);
    }
    return ans;
}

relation rename(string qry, relation data)
{
    qry = white_space(qry);
    int index1 = -1, index2 = -1;
    relation ans;
    for (int i = 0; i < qry.size(); i++)
    {
        if (qry[i] == '(' && index1 == -1)
            index1 = i;
        if (qry[i] == ')' && index2 == -1)
            index2 = i;
    }
    if (index1 == -1 && index2 == -1)
    {
        ans = data;
        ans.table_name = white_space(qry);
        return ans;
    }
    if ((index1 == -1 && index2 != -1) || (index1 != -1 && index2 == -1))
    {
        valid = 0;
        cout << "****Wrong Query Entered****\n\n";
    }
    else
    {
        if (qry.front() == '(')
        {
            valid = 0;
            cout << "ERROR: Name for table not entered\n\n";
            return ans;
        }
        string new_table_name = qry.substr(0, index1);
        qry = qry.substr(index1 + 1, index2 - index1 - 1);
        vector<string> list_attributes = breakdown(qry, ',');
        if (list_attributes.size() - count(list_attributes.begin(), list_attributes.end(), "") == data.attributes.size())
        {
            for (int i = 0; i < list_attributes.size(); i++)
                ans.attributes_idx[list_attributes[i]] = i;
            ans.table_name = new_table_name;
            ans.enteries = data.enteries;
            ans.attributes = list_attributes;
        }
        else
        {
            cout << "ERROR: Not provided enough column names\n\n";
            valid = 0;
        }
    }
    return ans;
}

relation Union(relation r1, relation r2)
{

    relation r = r1;
    r.table_name = r1.table_name + " U " + r2.table_name;
    r.attributes = r1.attributes;
    r.attributes_idx = r1.attributes_idx;
    r.enteries = r1.enteries;
    if (!union_compatible(r1, r2))
    {
        valid = 0;
        cout << "Union compatibility does not hold\n";
        return r;
    }
    for (auto x : r2.enteries)
    {
        r.enteries.insert(x);
    }
    return r;
}

relation intersection(relation r1, relation r2)
{
    relation r = r1;
    r.table_name = r1.table_name + " I " + r2.table_name;
    r.attributes = r1.attributes;
    r.attributes_idx = r1.attributes_idx;
    r.enteries = r1.enteries;
    if (!union_compatible(r1, r2))
    {
        valid = 0;
        cout << "Union compatibility does not hold\n";
        return r;
    }
    for (auto x : r.enteries)
    {
        if (r2.enteries.count(x) == 0)
            r.enteries.erase(x);
    }
    return r;
}

relation set_diff(relation r1, relation r2)
{
    relation r = r1;
    r.table_name = r1.table_name + " D " + r2.table_name;
    r.attributes = r1.attributes;
    r.attributes_idx = r1.attributes_idx;
    r.enteries = r1.enteries;
    if (!union_compatible(r1, r2))
    {
        valid = 0;
        cout << "Union compatibility does not hold\n";
        return r;
    }
    for (auto x : r2.enteries)
    {
        r.enteries.erase(x);
    }
    return r;
}


relation cartesian(relation r1, relation r2)
{
    relation ans;
    ans.table_name = r1.table_name + " X " + r2.table_name;
    for (auto x : r1.attributes)
        ans.attributes.push_back(r1.table_name + x);
    for (auto x : r2.attributes)
        ans.attributes.push_back(r2.table_name+ x);
    set<string> chk(ans.attributes.begin(), ans.attributes.end());
    if (r1.table_name == r2.table_name && chk.size() < ans.attributes.size())
    {
        cout << "Cartesian Product Not Possible\n";
    }
    int ct = 0;
    for (auto i : ans.attributes)
        ans.attributes_idx[i] = ct++;
    for (auto x : r1.enteries)
    {
        for (auto y : r2.enteries)
        {
            vector<string> v;
            for (auto val : x)
                v.push_back(val);
            for (auto val : y)
                v.push_back(val);
            ans.enteries.insert(v);
        }
    }
    return ans;
}
relation division(relation r1, relation r2)
{
    string qry1="";
    for(auto i : r1.attributes)
    {
    	if(!r2.attributes_idx.count(i))
    		qry1 = qry1+i+",";
    }
    qry1.erase(qry1.size()-1);
    string qry2=qry1;
    for(auto i : r2.attributes)
    	qry2 += (","+i);
    relation temp1 = project(qry1, r1);
    relation a = project(qry2, r1);
    relation b = cartesian(temp1, r2);
    relation c= set_diff(b,a);
    relation temp2 = project(qry1, c);
    relation ans = set_diff(temp1, temp2);
    
    ans.table_name=r1.table_name+" / "+r2.table_name;
    return ans;
}
relation join(relation r1, relation r2)
{
    relation ans;
    ans.table_name = r1.table_name + " join " + r2.table_name;
    for (auto i : r1.attributes)
        ans.attributes.push_back(i);
    for (auto i : r2.attributes)
        ans.attributes.push_back(i);
    for (auto i : r1.enteries)
    {
        for (auto j : r2.enteries)
        {
            bool match = true;
            for (int k = 0; k < r1.attributes.size(); k++)
            {
                if (r2.attributes_idx.count(r1.attributes[k]) != 0)
                {
                    if (i[k] != j[r2.attributes_idx[r1.attributes[k]]])
                    {
                        match = false;
                        break;
                    }
                };
            }
            if (match)
            {
                vector<string> v;
                for (auto jk : i)
                    v.push_back(jk);
                for (auto jk : j)
                    v.push_back(jk);
                ans.enteries.insert(v);
            }
        }
    }
    for (int i = 0; i < ans.attributes.size(); i++)
    {
        for (int j = i + 1; j < ans.attributes.size(); j++)
        {
            if (ans.attributes[i] == ans.attributes[j])
            {
                ans.attributes.erase(ans.attributes.begin() + j);
                set <vector<string>> s1;
                for (auto k : ans.enteries){
                    (k).erase(k.begin()+j);
                    s1.insert(k);
                }
                ans.enteries =s1;
            }
        }
    }
    for (int i = 0; i < ans.attributes.size(); i++)
        ans.attributes_idx[ans.attributes[i]] = i;
    return ans;
}
string decompose(string qry, char c, char d)
{
    while (qry.find(c) < qry.size())
    {
        int a = qry.find(c);
        int b = qry.find(c);
        int ct = 1;
        while (a < qry.size())
        {
            a++;
            ct += (qry[a] == c) - (qry[a] == d);
            if (ct <= 0)
                break;
        }
        if ((a >= qry.size()))
            return "-1";

        if (c == '[')
            qry.erase(qry.begin() + b, qry.begin() + a + 1);
        else
        {
            if (qry.front() != c)
                qry.erase(qry.begin());
            else if (qry.front() == c)
            {
                int i;
                for (i = 0; i < qry.size(); i++)
                {
                    if (qry[i] != '(' || qry[qry.size() - 1 - i] != ')')
                    {
                        break;
                    }
                }
                qry = qry.substr(i, qry.size() - 2 * i);
            }
        }
    }
    return qry;
}
relation user_query(string qry)
{
    string new_qry = qry;
    relation ans;
    new_qry = decompose(new_qry, '[', ']');
    new_qry = decompose(new_qry, '(', ')');
    if (new_qry == "-1")
    {
        valid = 0;
        cout << "Enter correct query\n\n";
        return ans;
    }

    if (directory.count(new_qry))
    {
        Table A(new_qry);
        if (valid)
        {
            qry = white_space(qry);
            int i;
            for (i = 0; i < qry.size(); i++)
            {
                if (qry[i] != '(' || qry[qry.size() - 1 - i] != ')')
                {
                    break;
                }
            }
            qry = qry.substr(i, qry.size() - 2 * i);
            ans = A.parse_query(qry);
        }
    }
    else
    {
        valid = 0;
        cout << "ERROR: Table does not exist in the directory\n\n";
    }

    return ans;
}

int main()
{
    cout << "\nInstructions :\n";
    cout << "Select: S[conditions](relation)\n";
    cout << "Project: P[attributes_list_separated_by_commas](relation)\n";
    cout << "Rename: R[new_relation_name(new_column_names_separated_by_commas)](relation)\n";
    cout << "Union: U[relation1](relation2)\n";
    cout << "Intersection: I[relation1](relation2)\n";
    cout << "Cross Product: C[relation1](relation2)\n";
    cout << "Difference: D[relation1](relation2)\n";
    cout << "Join: J[relation1](relation2)\n";
    cout << "Division: V[relation1](relation2)\n";
    string qry = "";
    bool loop = true;
    do
    {
        cout << ">> ";
        getline(cin, qry);
        if (qry == "exit")
        {
            loop = false;
            break;
        }
        else if (qry == "")
            continue;
        valid = true;
        relation output = user_query(qry);
        if (valid)
            print(output);
    } while (loop);
    return 0;
}