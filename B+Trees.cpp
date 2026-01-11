#include<bits/stdc++.h>
using namespace std;
int m,mleaf;
vector<vector<int>> tree;
vector<vector<int>> pointer;
vector<int> rpointer;
set<int> leaves;
int rindex=0;

void findRoot(){
    for (int ii = 0; ii < tree.size(); ii++)
    {
        if(tree[rpointer[ii]].size()==0){
            rindex=ii;
            rpointer[rindex]=rindex;
            break;
        }
    } 
}

void insert(int num){
    if(tree.size()==0){
        tree.push_back({num});
        leaves.insert(rindex);
        pointer.push_back({-1,-1});
        rpointer.push_back(rindex);
        return;
    }
    else{
        int i=rindex;
        while(leaves.count(i)==0){
            int j=0;
            while(tree[i][j]<num && j<tree[i].size()){
                j++;
            }
            i=pointer[i][j];
        }
        int j=0;
        while(tree[i][j]<num && j<tree[i].size()){
            j++;
        }
        tree[i].insert(tree[i].begin()+j,num);
        if(tree[i].size()==mleaf+1){
            int mid=mleaf/2 + 1;
            int temp=tree[i][mid-1];
            vector<int> tmp1,tmp2;
            int k=0;
            while(k<mid){
                tmp1.push_back(tree[i][k]);
                k++;
            }
            while(k<=mleaf){
                tmp2.push_back(tree[i][k]);
                k++;
            }
            tree[i]=tmp1;
            pointer.push_back({i,pointer[i][1]});
            pointer[i][1]=tree.size();
            tree.push_back(tmp2);
            int x=i,y=tree.size()-1;
            rpointer.push_back(rpointer[i]);
            leaves.insert(y);
            if(pointer[y][1]!=-1){
                pointer[pointer[y][1]][0]=y;
            }
            if(i==rindex){
                tree.push_back({temp});
                pointer.push_back({x,y});
                rpointer[x]=tree.size()-1;
                rpointer[y]=tree.size()-1;
                rindex=tree.size()-1;
                rpointer.push_back(rindex);
                return;
            }
            int index=rpointer[x];
            int midd=(m+1)/2;
            while(true){
                int j=0;
                while(tree[index][j]<temp && j<tree[index].size()){
                    j++;
                }
                tree[index].insert(tree[index].begin()+j,temp);
                int ti=tree[index].size();
                while(ti>j+1){
                    if(pointer[index].size()==ti){pointer[index].push_back(pointer[index][ti-1]);}
                    else{pointer[index][ti]=pointer[index][ti-1];}
                    ti--;
                }
                if(pointer[index].size()==j+1){pointer[index].push_back(y);}
                else{pointer[index][j+1]=y;}
                rpointer[y]=index;
                if(tree[index].size()==m){
                    temp=tree[index][midd-1];
                    tmp1.clear();tmp2.clear();
                    int k=0;
                    vector<int> pnt1,pnt2;
                    while(k<midd-1){
                        tmp1.push_back(tree[index][k]);
                        pnt1.push_back(pointer[index][k]);
                        k++;
                    }
                    pnt1.push_back(pointer[index][k]);
                    k++;
                    while(k<=m-1){
                        tmp2.push_back(tree[index][k]);
                        pnt2.push_back(pointer[index][k]);
                        rpointer[pointer[index][k]]=tree.size();
                        k++;
                    }
                    pnt2.push_back(pointer[index][k]);
                    rpointer[pointer[index][k]]=tree.size();
                    pointer[index]=pnt1;
                    pointer.push_back(pnt2);
                    tree[index]=tmp1;
                    tree.push_back(tmp2);
                    x=index;y=tree.size()-1;
                    rpointer.push_back(rpointer[index]);
                    if(index==rindex){
                        tree.push_back({temp});
                        pointer.push_back({x,y});
                        rpointer[x]=tree.size()-1;
                        rpointer[y]=tree.size()-1;
                        rindex=tree.size()-1;
                        rpointer.push_back(rindex);
                        return;
                    }
                    index=rpointer[x];
                }
                else{
                    return;
                }
            }
        }
    }
}

void removeInternalNode(int i,int j){
    int index=rpointer[i],k=0;
    while(tree[index][k]<tree[i][0] && k<tree[index].size()){
        k++;
    }
    tree[i].erase(tree[i].begin()+j);
    pointer[i].erase(pointer[i].begin()+j);
    if(i==rindex){
        if(tree[i].size()==0){
            tree[i].clear();
            pointer[i].clear();
            rpointer[i]=-1; 
            findRoot();          
        }
        return;
    }
    if(tree[i].size()<(m-1)/2){
        if(k-1>=0 && tree[pointer[index][k-1]].size()>(m-1)/2){
            tree[i].insert(tree[i].begin(),tree[index][k-1]);
            pointer[i].insert(pointer[i].begin(),pointer[pointer[index][k-1]][tree[pointer[index][k-1]].size()]);
            rpointer[pointer[i][0]]=i;
            tree[index][k-1]=tree[pointer[index][k-1]][tree[pointer[index][k-1]].size()-1];
            tree[pointer[index][k-1]].pop_back();
            pointer[pointer[index][k-1]].pop_back();
        }
        else if(k+1<=tree[index].size() && tree[pointer[index][k+1]].size()>(m-1)/2){
            tree[i].push_back(tree[index][k+1]);
            pointer[i].push_back(pointer[pointer[index][k+1]][0]);
            rpointer[pointer[i][pointer[i].size()-1]]=i;
            tree[index][k]=tree[pointer[index][k+1]][0];
            tree[pointer[index][k+1]].erase(tree[pointer[index][k+1]].begin());
            pointer[pointer[index][k+1]].erase(pointer[pointer[index][k+1]].begin());   
        }
        else{
            if(k-1>=0){
                tree[i].insert(tree[i].begin(),tree[index][k-1]);
                tree[i].insert(tree[i].begin(),tree[pointer[index][k-1]].begin(),tree[pointer[index][k-1]].end());
                for (int kk = 0; kk < pointer[pointer[index][k-1]].size(); kk++)
                {
                    rpointer[pointer[pointer[index][k-1]][kk]]=i;
                }
                pointer[i].insert(pointer[i].begin(),pointer[pointer[index][k-1]].begin(),pointer[pointer[index][k-1]].end());
                tree[pointer[index][k-1]].clear();
                pointer[pointer[index][k-1]].clear();
                rpointer[pointer[index][k-1]]=-1;
                removeInternalNode(index,k-1);
                findRoot();
            }
            else if(k+1<=tree[index].size()){
                tree[pointer[index][k+1]].insert(tree[pointer[index][k+1]].begin(),tree[index][k]);
                tree[pointer[index][k+1]].insert(tree[pointer[index][k+1]].begin(),tree[i].begin(),tree[i].end());
                for (int kk = 0; kk < pointer[i].size(); kk++)
                {
                    rpointer[pointer[i][kk]]=pointer[index][k+1];
                }
                pointer[pointer[index][k+1]].insert(pointer[pointer[index][k+1]].begin(),pointer[i].begin(),pointer[i].end());
                tree[i].clear();
                pointer[i].clear();
                rpointer[i]=-1;
                removeInternalNode(index,k);
                findRoot();
            }
        }
    }
}

void remove(int num){
    if(tree.size()==0){cout<<"No item to delete\n";return;}
    else{
        int i=rindex;
        int j=0; 
        while(true){
            j=0;
            while(tree[i][j]<num && j<tree[i].size()){
                j++;
            }
            if(leaves.count(i)==1){break;}
            i=pointer[i][j];
        }
        
        if(tree[i][j]!=num || j==tree[i].size()){cout<<"Value not present\n";return;}
        tree[i].erase(tree[i].begin()+j);
        if(i==rindex){
            if(tree[i].size()==0){
                tree.clear();
                rindex=0;
            }
            return;
        }
        if(tree[i].size()<(mleaf+1)/2){
            if(pointer[i][0]!=-1 && tree[pointer[i][0]].size()>(mleaf+1)/2 && rpointer[pointer[i][0]]==rpointer[i]){
                int x=pointer[i][0];
                int temp=tree[x][tree[x].size()-1];
                tree[x].pop_back();
                tree[i].insert(tree[i].begin(),temp);
                int index=rpointer[x];
                int k=0;
                while(tree[index][k]<tree[i][0] && k<tree[index].size()){
                    k++;
                }
                tree[index][k]=tree[x][tree[x].size()-1];
                return;
            }
            else if(pointer[i][1]!=-1 && tree[pointer[i][1]].size()>(mleaf+1)/2 && rpointer[pointer[i][1]]==rpointer[i] && rpointer[pointer[i][1]]==rpointer[i]){
                int x=pointer[i][1];
                int temp=tree[x][0];
                tree[x].erase(tree[x].begin());
                tree[i].push_back(temp);
                int index=rpointer[x];
                int k=0;
                while(tree[index][k]<temp && k<tree[index].size()){
                    k++;
                }
                tree[index][k-1]=tree[i][tree[i].size()-1];
                return;
            }
            else{
                if(pointer[i][0]!=-1 && rpointer[pointer[i][0]]==rpointer[i]){
                    int x=pointer[i][0];
                    int index=rpointer[x];
                    int k=0;
                    while(tree[index][k]<tree[x][0] && k<tree[index].size()){
                        k++;
                    }
                    removeInternalNode(index,k);
                    tree[i].insert(tree[i].begin(),tree[x].begin(),tree[x].end());
                    pointer[i][0]=pointer[x][0];
                    if(pointer[i][0]!=-1){
                        pointer[pointer[i][0]][1]=i;
                    }
                    tree[x].clear();
                    pointer[x].clear();
                    rpointer[x]=-1;
                    leaves.erase(x);
                    findRoot();
                    return;
                }
                else if(pointer[i][1]!=-1 && rpointer[pointer[i][1]]==rpointer[i]){
                    int x=pointer[i][1];
                    int index=rpointer[i];
                    int k=0;
                    while(tree[index][k]<tree[i][0] && k<tree[index].size()){
                        k++;
                    }
                    removeInternalNode(index,k);
                    tree[x].insert(tree[x].begin(),tree[i].begin(),tree[i].end());
                    pointer[x][0]=pointer[i][0];
                    if(pointer[x][0]!=-1){
                        pointer[pointer[x][0]][1]=x;
                    }
                    tree[i].clear();
                    pointer[i].clear();
                    rpointer[i]=-1;
                    leaves.erase(i);
                    findRoot();
                    return;
                }
            }
        }
    }
}

void display(int index){
    if(index==rindex){cout<<"Root of the tree: ";}
    cout<<"[ ";
    for (int i = 0; i < tree[index].size(); i++)
    {
        cout<<tree[index][i]<<" ";
    }
    cout<<"] ";
    if(leaves.count(index)==0){cout<<": ";}
    for (int i = 0; i < pointer[index].size(); i++)
    {
        if(leaves.count(index)==0){
            cout<<"( ";
            for (int j = 0; j < tree[pointer[index][i]].size(); j++)
            {
                cout<<tree[pointer[index][i]][j]<<" ";
            }
            cout<<") ";   
        }
    }
    cout<<"\n\n";
    if(leaves.count(index)==0){
        for (int i = 0; i < pointer[index].size(); i++)
        {
            if(leaves.count(pointer[index][i])==0){
                display(pointer[index][i]);
            }
        }
    }
}

int main(){
    cout<<"Enter the order of internal node of tree: ";
    cin>>m;
    cout<<"\nEnter the order of leaf node of tree: ";
    cin>>mleaf;
    cout<<"\nFor insert type: I <number>\nFor delete type: D <number>\nFor display type: S\nFor exit type: E\n";
    char ch;
    int num;
    while(1){
        cin>>ch;
        if(ch=='I'){
            cin>>num;
            insert(num);
        }
        else if(ch=='D'){
            cin>>num;
            remove(num);
        }
        else if(ch=='S'){
            if(tree.size()==0){cout<<"No item to display\n";}
            else{
                display(rindex);
            }
        }
        else if(ch=='E'){
            break;
        }
        else{
            cout<<"Invalid input\n";
        }
    }
    return 0;
}