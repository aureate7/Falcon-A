#include <iostream>
#include <random>
#include "listTest.cpp"
using namespace std;
extern int testA;
int main(){
    // srand(time(nullptr));
    // define random num basic device
    random_device rd;
    mt19937 gen(rd());

    // define specific range
    normal_distribution<> dist(0,1.0);
    int count = 100;
    for (size_t i = 0; i< count; i++)
    {
        double Num = dist(gen);
        cout << "Random Number is : " << Num << endl;
        cout << "floor Random Number is : " << floor(Num) << endl;
        cout << "round Random Number is : " << round(Num) << endl;
    }
    
    cout << "testA: " << testA << endl;
    
}