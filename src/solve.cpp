#include<iostream>
#include<vector>
#include "solve.hpp"

using namespace std;
using Matrix=vector<vector<double>>;

vector<double> solve(const Matrix& A,const vector<double>& b){
    int n=b.size();
    vector<double> x;
    x.assign(n,0.0);
    return x;
}
