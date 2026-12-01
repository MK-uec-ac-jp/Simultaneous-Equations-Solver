#include<iostream>
#include<vector>
#include "solve.hpp"

using namespace std;
using Matrix=vector<vector<long double>>;

//行入れ替え
void swap_row(Matrix& A,vector<long double>& b,int k){
    int n=A.size();
    vector<long double> tmp(n+1);
    for(int j=0;j<n;j++){
        tmp[j]=A[k][j];
    }
    tmp[n]=b[k];
    int pivot=k+1;
    while(pivot<n-1&&A[pivot][k]==0){
        pivot++;//非零のpivotを探す(正則行列が前提であるから必ず存在)
    }
    for(int j=0;j<n;j++){
        A[k][j]=A[pivot][j];
        A[pivot][j]=tmp[j];
    }
    b[k]=b[pivot];
    b[pivot]=tmp[n];
}


vector<long double> solve(Matrix& A,vector<long double>& b){
    int n=A.size();
    //消去法
    for(int k=0;k<n-1;k++){
            for(int i=k+1;i<n;i++){
                if(A[k][k]==0){
                    swap_row(A,b,k);
                }
                long double l=A[i][k]/A[k][k];
                for(int j=k+1;j<n;j++){
                    A[i][j]-=l*A[k][j];
                }
                A[i][k]=0;
                b[i]-=l*b[k];
        }
    }
    //後退代入
        for(int k=n-1;k>=0;k--){
            for(int j=k+1;j<n;j++){
                b[k]-=A[k][j]*b[j];//bを解ベクトルとして使用
            }
            b[k]/=A[k][k];
        }
        return b;
}
