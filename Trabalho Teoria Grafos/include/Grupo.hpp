#ifndef UNION_FIND_H
#define UNION_FIND_H

#include <vector>

class UnionFind{

private:

    std::vector<int> parent;
    std::vector<int> rank;

public:

    UnionFind(int n){

        parent.resize(n+1);
        rank.resize(n+1);

        for(int i=0;i<=n;i++){
            parent[i]=i;
            rank[i]=0;
        }

    }

    int find(int x){

        if(parent[x]==x)
            return x;

        return parent[x]=find(parent[x]);

    }

    bool unite(int a,int b){

        a=find(a);
        b=find(b);

        if(a==b)
            return false;

        if(rank[a]<rank[b])
            std::swap(a,b);

        parent[b]=a;

        if(rank[a]==rank[b])
            rank[a]++;

        return true;

    }

};

#endif