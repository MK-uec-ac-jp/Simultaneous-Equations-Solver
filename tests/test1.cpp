#include<iostream>
#include<iomanip>
#include<vector>
#include<optional>
#include<cassert>
#include<random>
#include "solve.hpp"

using namespace std;
using Matrix=vector<vector<long double>>;

class test{
    public:
    random_device rd;
    mt19937 gen{rd()};//擬似乱数
    uniform_real_distribution<long double> dist{-100.0,100.0};
    uniform_int_distribution<int> dist_n{1,100};
    Matrix A;
    Matrix A1;
    vector<long double> b;
    vector<long double> b1;
    vector<long double> b_test;
    int n;

    void make_test(){
        n=dist_n(gen);
        A.assign(n,vector<long double>(n,0.0));
        b.assign(n,0.0);
        vector<long double> sum2;
        sum2.assign(n,0.0);
        //対角優位行列Aをランダムに作成
        /*for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                //要素は[-100,100]の実数
                if(i!=j){
                    //非対角要素
                    A[i][j]=dist(gen);
                    sum2[i]+=abs(A[i][j]);
                }
            }
            //対角要素
            A[i][i]=sum2[i]+dist(gen)+101;
        }*/

        //正則行列でないものもテストに含める
        for(int i=0;i<n;i++){
            if(i!=0&&dist_n(gen)%50==0){
                for(int j=0;j<n;j++){
                    A[i][j]=A[i-1][j];
                }
            }else{
                for(int j=0;j<n;j++){
                    A[i][j]=dist(gen);
                }
            }
        }
        A1=A;//初期値を保存

        //ベクトルbをランダムに生成
        for(int i=0;i<n;i++){
            b[i]=dist(gen);
        }
        b1=b;//初期値を保存
    }

    //事前条件
    void previous_check(){
        //サイズ確認
        assert(A.size()==n);
        for(int i=0;i<n;i++){
            assert(A[i].size()==n);
        }
        assert(b.size()==n);
    }

    //実行
    optional<vector<long double>> execute(){
        return solve(A,b);
    }

    //事後条件
    void post_check(optional<vector<long double>> x){
        //サイズ確認
        if(x.has_value()){
        assert(x->size()==n);
        assert(A.size()==n);
        for(int i=0;i<n;i++){
            assert(A[i].size()==n);
        }
        assert(b.size()==n);
        b_test.assign(n,0.0);
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                b_test[i]+=A1[i][j]*(*x)[j];
            }
            assert(abs(b1[i]-b_test[i])<1e-5);//誤差を少し許し検算(浮動小数点誤差を許容)
        }
    }
    }
};


int main(){
    test Test;
    //100回のテスト
    for(int i=0;i<100;i++){
        optional<vector<long double>> x;
        Test.make_test();
        Test.previous_check();
        x=Test.execute();
        if(x.has_value()){
            Test.post_check(x);
            cout<<"Test"<<setfill('0')<<setw(3)<<i+1<<"Passed."<<endl;
        }else{
            cout<<"Test"<<setfill('0')<<setw(3)<<i+1<<"Passed.(No exact solution)."<<endl;
        }
    }
    cout<<"All Test Passed."<<endl;
}




