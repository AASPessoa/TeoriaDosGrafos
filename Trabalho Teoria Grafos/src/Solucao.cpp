#include "Solucao.hpp"

Solution::Solution(){

    totalCost=0;

}

Solution::Solution(int numVertices,int numGroups){

    totalCost=0;

    selected.assign(numVertices+1,false);

    coveredGroups.assign(numGroups,false);

    representative.assign(numGroups,-1);

}

void Solution::selectVertex(int vertex,int group){

    if(!selected[vertex]){

        selected[vertex]=true;

        coveredGroups[group]=true;

        representative[group]=vertex;

        selectedVertices.push_back(vertex);

    }

}

bool Solution::isSelected(int vertex) const{

    return selected[vertex];

}

bool Solution::groupCovered(int group) const{

    return coveredGroups[group];

}

void Solution::clear(){

    selectedVertices.clear();

    tree.clear();

    totalCost=0;

    std::fill(selected.begin(),selected.end(),false);

    std::fill(coveredGroups.begin(),coveredGroups.end(),false);

}

void Solution::addEdge(const Edge &edge){

    tree.push_back(edge);

}

void Solution::setCost(int cost){

    totalCost=cost;

}

int Solution::getCost() const{

    return totalCost;

}

const std::vector<int>& Solution::getSelectedVertices() const{

    return selectedVertices;

}

const std::vector<Edge>& Solution::getTree() const{

    return tree;

}

int Solution::getRepresentative(int group) const{

    return representative[group];

}