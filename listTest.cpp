#include <iostream>
#include <stdio.h>
#include "List.cpp"
struct job
{
    int id;
    int pri;
    int stime;
    int etim;
    int nowtime;
    job(int id,int pri, int stime, int etim, int nowtime):id(id), pri(pri), stime(stime), etim(etim), nowtime(nowtime) {}
    job(){}
};

using namespace std;

template <class DType>
void printQueue(List<DType> Q){
    Q.SetToHead();
    DType t = *Q.Access();
    printf("%d(%.2f), ", t.id, Q.calculateWeight(t));
    while (Q.Fore())
    {
        t = *Q.Access();
        printf("%d(%.2f), ", t.id, Q.calculateWeight(t));
    }
    cout << endl;
}



int main(){
    List<job> Queue;
    //          id pri stime etim nowtime
    job j1 = job(1 ,3, 0, 5, 0);
    job j2 = job(2, 6, 1, 4, 2);
    job j3 = job(3, 8, 2, 1, 3);
    job j4 = job(4, 9, 3, 8, 10);
    job j5 = job(5,2,10,1, 11);
    // Queue;

    Queue.EnQueue(j1);
    cout << "before" << endl;
    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    printQueue(Queue);
    Queue.SetToLoc(1);
    cout << "after moving to 1" << endl;

    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    // printQueue(Queue);

    Queue.EnQueue(j2);
    cout << "before" << endl;
    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    // printQueue(Queue);
    Queue.SetToLoc(1);
    cout << "after moving to 1" << endl;

    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    // printQueue(Queue);

    Queue.EnQueue(j3);
    cout << "before" << endl;
    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    // printQueue(Queue);
    Queue.SetToLoc(2);
    cout << "after moving to 2" << endl;

    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    // printQueue(Queue);

    Queue.EnQueue(j4);
    cout << "before" << endl;
    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    // printQueue(Queue);
    Queue.SetToLoc(3);
    cout << "after moving to 3" << endl;

    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    printQueue(Queue);
    
    cout << "往中间插入一个元素4,3,2,1(now cur=2, loc=3,eg. the pointer is at element 2)"<<endl;
    // Queue.Insert(j5);
    Queue.Insert_pri(j5);
    printQueue(Queue);
    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
    // Queue.Remove();
    Queue.RemoveBestTask();
    printQueue(Queue);
    cout << "id: " << Queue.Access()->id << endl;
    cout << "Where: " << Queue.Where() << endl;
}