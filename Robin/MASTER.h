// 单队列任务调度器的MASTER类实现

#define threshold 100
#include "DIST.h"
#include <functional>
#include <vector>
#include <map>
#include <utility>
#include <cmath>
#include <random>
#include <limits>
#include <algorithm>

template <class DType>
class master {
public:
    master();
    ~master();
    void Set_ID(int n); // set the ID of the master
    int Get_ID();       // Get the ID of master
    void SetWorker(List<int> workers); // Set workers as idle workers in the master
    double NextTime();        // return next event time;
    void AddTimeList(job jb); // add job into event list
    int Run_Master(job &jb);  // Run Master event
    void Show_Data();         // show all data in the master

private:
    int id;          // ID of the master
    double nexttime; // time for next event of the master
    List<int> IW;    // list of idle workers
    List<job> TQ;    // global task queue
    List<job> TM;    // List all events of the  master
};

template <class DType>
master<DType>::master() {
    id = -1;
    nexttime = INF;
}

template <class DType>
master<DType>::~master() {
    id = -1;
    IW.kill();
    TQ.kill();
    TM.kill();
}

// set up master ID
template <class DType>
void master<DType>::Set_ID(int n) { id = n; }

// return master ID
template <class DType>
int master<DType>::Get_ID() { return id; }

// return next event time
template <class DType>
double master<DType>::NextTime() { return nexttime; }

// Set up workers in the master
// Initially, all workers are idle workers
template <class DType>
void master<DType>::SetWorker(List<int> workers) {
    IW = workers;
}

// add a new event into time list (sorted by event time)
template <class DType>
void master<DType>::AddTimeList(job jb) {
    double tm, tim; // declare two double variables tm and tim to store time

    tm = jb.nowtime; // store the job time into tm

    // if the time list TM is empty
    if (TM.Empty()) {
        TM.EnQueue(jb); // directly add the job to the queue
        nexttime = tm;  // set the next time point to the job time
        return;         // exit function
    }

    // set the current position of TM to the head to traverse from the beginning
    TM.SetToHead();
    tim = TM.Access()->nowtime; // get the execution time of the head job (the earliest execution time)
    TM.SetToTail();             // set the current position of TM to the tail
    // if the incoming job time is greater than or equal to the execution time of the last job in the time list
    if (tm >= TM.Access()->nowtime) {
        TM.Insert(jb);  // insert the new job after the current position
        nexttime = tim; // update the next time point to the head element
        return;         // exit function
    }
    // if the new job time is earlier than the execution time of the last job in the time list, traverse the list from the tail
    while (TM.Back()) {
        // if a job is found whose execution time is earlier than the new job time
        if (tm > TM.Access()->nowtime) {
            TM.Insert(jb);  // insert the new job after this position
            nexttime = tim; // update the next time point to the head element
            return;         // exit function
        }
    }

    // if no suitable insertion position is found after traversing the entire list, add the new job to the head
    TM.EnQueue(jb);
    nexttime = tm; // update the next time point
}

/*********************************************************************************************************
run leaf node events (main master funtion):
0: receive a task from a distributor
1: receive an idle worker notice from a worker

return
20: send a task to a worker
0: otherwise

The function implements the core logic of a scheduler, handling two main events:
receiving a task from a distributor and receiving an idle notice from a worker.
Based on the received event type, the scheduler decides whether to directly send the task to an idle worker or add the task to the corresponding queue.
The return value indicates the result of the operation, such as sending a task or no specific action.
***********************************************************************************************************/
template <class DType>
int master<DType>::Run_Master(job &jb) {
    int ii, et, tp;
    job jj;
    double tm;

    et = 0;

    if (TM.Empty()) {
        nexttime = INF;
        return et;
    }

    TM.SetToHead();
    jj = *TM.Access();
    TM.Remove();

    tp = jj.type;
    tm = jj.nowtime;
    jb = jj;

    if (tp == 0) { // receive a task from a distributor
        if (!IW.Empty()) { // idle worker list is not empty
            IW.SetToTail();
            ii = *IW.Access(); // get worker ii from the list
            IW.Remove();
            jb.wrk = ii;
            et = 20; // directly send the task to worker ii
        } else { // the task is not sent to an idle worker, add to the global task queue
            TQ.EnQueue(jj);
        }
    } else if (tp == 1) { // receive an idle worker notice
        ii = jb.wrk;      // get worker id
        if (TQ.Empty()) { // No task in the global queue
            IW.EnQueue(ii); // add worker back to idle list
        } else { // task queue is not empty, send a task to the worker
            TQ.SetToHead();
            jb = *TQ.Access();
            TQ.Remove();
            et = 20;
        }
        jb.nowtime = tm;
        jb.type = 0;
        jb.wrk = ii;
    }

    // update nexttime
    if (TM.Empty()) {
        nexttime = INF;
    } else {
        TM.SetToHead();
        jj = *TM.Access();
        nexttime = jj.nowtime;
    }

    return et;
}


// show master information
template <class DType>
void master<DType>::Show_Data() {
    int i = 0;
    job ts;

    std::cout << "Parameters in Master:"
              << " ID: " << id << " Nexttime: " << nexttime << std::endl;

    std::cout << "List all Event: " << std::endl;
    if (!TM.Empty()) {
        TM.SetToHead();
        ts = *TM.Access();
        print_job(ts);
        while (TM.Fore()) {
            ts = *TM.Access();
            print_job(ts);
        }
    } else {
        std::cout << " No event for the master." << std::endl;
    }

    std::cout << "List all tasks in the global queue:" << std::endl;
    if (TQ.Empty()) {
        std::cout << " No task in the queue." << std::endl;
    } else {
        TQ.SetToHead();
        ts = *TQ.Access();
        print_job(ts);
        while (TQ.Fore()) {
            ts = *TQ.Access();
            print_job(ts);
        }
    }

    std::cout << "List all idle workers under the master:" << std::endl;
    if (IW.Empty()) {
        std::cout << " No idle workers." << std::endl;
    } else {
        IW.SetToHead();
        i = *IW.Access();
        std::cout << " Idle worker(s): " << i << " -";
        while (IW.Fore()) {
            i = *IW.Access();
            std::cout << i << " - ";
        }
    }
    std::cout << std::endl
              << "%%%%%%%%%%%%%%%%%%%%%%%%%%End of show data in master%%%%%%%%%%%%%%%%%%%%%%%" << std::endl;

    return;
}
