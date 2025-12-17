#include <iostream>
#include <math.h>

#define MAX 99999
using namespace std;
int calDistance(int a, int b, int c){
    return abs(a-b)+abs(b-c)+abs(c-a);
}

int main(){
    int S1[3] = {-1,0,9};
    int S2[4] = {-25,-10,10,11};
    int S3[5] = {2,9,17,30,41};
    int s[3] = {-1,-1,-1};

    int min = MAX;

    for(int i = 0;i<3;i++){
        for (int j = 0; j < 4; j++)
        {
            for(int k =0;k<5;k++){
                int d = calDistance(S1[i],S2[j],S3[k]);
                if (d<min)
                {
                    min = d;
                    s[0]=S1[i];
                    s[1]=S2[j];
                    s[2]=S3[k];
                }
                
            }
        }
        
    }

    cout<<"min is: "<<min<<endl;

    for (size_t i = 0; i < 3; i++)
    {
        cout<<s[i]<<" ";
    }
    
}
