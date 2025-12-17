
// class file for master class

#include "DIST.h"

template <class DType>
class master
{
public:
        master();
        ~master();
        void Set_ID(int n); // set the ID of the master
        int Get_ID();       // Get the ID of master
        // Initially Set up low (sw) and high (hsw) workers  as idle workers in the master
        void SetWorker(List<int> sw, List<int> hsw);
        double NextTime();        // return next event time;
        void AddTimeList(job jb); // add job into event list
        int Run_Master(job &jb);  // Run Master event
        void Show_Data();         // show all data in the master

private:
        int id;          // ID of the master
        int wfq;         // weight of fair queue
        double nexttime; // time for next event of the master
        List<int> IW;    // list of low priority ideal workers
        List<int> MIW;   // list of median priority workers(master结点中的中优先级工人队列)
        List<int> HIW;   // list of high priority workers (only for short jobs)
        List<job> LTQ;   // queue for low priority tasks
        List<job> HTQ;   // queue for high priority tasks
        List<job> MTQ;   // queue for median priority tasks
        List<job> TM;    // List all events of the  master
};

template <class DType>
master<DType>::master()
{
        id = -1;
        wfq = 0;
        LTQ;
        HTQ;
        MTQ;
        TM;
        IW;
        HIW;
        nexttime = INF;
}

template <class DType>
master<DType>::~master()
{
        id = -1;
        LTQ.kill();
        HTQ.kill();
        MTQ.kill();
        TM.kill();
        IW.kill();
        HIW.kill();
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

// Set up high and low priority workers in the master
// Initially, all workers are idle workers
template <class DType>
void master<DType>::SetWorker(List<int> sw, List<int> hsw)
{
        IW = sw;
        HIW = hsw;
}

// add a new event into time list (sorted by event time)
template <class DType>
// 定义一个成员函数AddTimeList，用于向master的时间列表中添加一个新的作业
void master<DType>::AddTimeList(job jb)
{
        double tm, tim; // 声明两个double类型的变量tm和tim，用于存储时间

        tm = jb.nowtime; // 将传入作业的时间存储在tm中

        // 如果时间列表TM为空
        if (TM.Empty())
        {
                TM.EnQueue(jb); // 直接将作业加入到队列中
                nexttime = tm; // 设置下一个时间点为作业的时间
                return; // 退出函数
        }

        // 设置TM的当前位置为头部，以便从头开始遍历
        TM.SetToHead();
        tim = TM.Access()->nowtime; // 获取头部作业的执行时间（头部作业为最早的执行时间）
        TM.SetToTail(); // 将TM的当前位置设置为尾部
        // 如果传入的作业时间大于或等于时间列表中最后一个作业的执行时间
        if (tm >= TM.Access()->nowtime)
        {
                TM.Insert(jb); // 在当前位置之后插入新作业
                nexttime = tim; // 更新下一个时间点为表头元素
                return; // 退出函数
        }
        // 如果新作业的时间早于时间列表中最后一个作业的执行时间，则从尾部向前遍历列表
        while (TM.Back())
        {
                // 如果找到一个作业，其执行时间早于新作业的执行时间
                if (tm > TM.Access()->nowtime)
                {
                        TM.Insert(jb); // 在该位置之后插入新作业
                        nexttime = tim; // 更新下一个时间点为表头元素
                        return; // 退出函数
                }
        }

        // 如果遍历完整个列表都没有找到合适的插入位置，则将新作业加入到表头
        TM.EnQueue(jb);
        nexttime = tm; // 更新下一个时间点
}


/*********************************************************************************************************
run leaf node events (main master funtion):
0: receive a task from a distributor
1: receive an idle worker notice from a worker

return
20: send a task to a worker
0: otherwise

函数实现了一个调度器的核心逻辑，用于处理两种主要事件：
接收来自分发器的任务和接收来自工作节点(worker)的空闲通知。
基于接收的事件类型，调度器决定是直接将任务发送给空闲的工作节点，还是将任务放入相应的等待队列中。
函数的返回值指示了操作的结果，比如发送任务或者没有特别的操作。
***********************************************************************************************************/
template <class DType>
int master<DType>::Run_Master(job &jb)
{
        int ii, kk, et, tp, pri; // pri:short(1) median(2) long(0)
        job jj;
        double tm;
        int key;

        et = 0;

        if (TM.Empty())
        {
                nexttime = INF;
                return et;
        }

        TM.SetToHead();
        jj = *TM.Access();
        TM.Remove();

        tp = jj.type;
        tm = jj.nowtime;
        jb = jj;
        pri = jb.jb_type; // short(1) median(2) long(0)

        if (tp == 0)
        { // receive a task from a distributor
                if (!IW.Empty())
                { // Low priority idle worker list is not empty
                // master结点中留有专门为低优先级任务服务的低优先级工人 以避免阻塞时发生饥饿现象
                        IW.SetToTail();
                        ii = *IW.Access(); // get worker ii from the list
                        IW.Remove();
                        jb.wrk = ii;
                        et = 20; // directly send the task to worker ii
                }
                // Low priority idle worker list is empty, but high priority idle worker list is not empty
                // if the task is a short job task, get one worker from high priority worker idle list
                // send the task to the worker
                // 若低优先级工人列表为空（无空闲工人）但高优先级空闲工人队列不为空
                // 若该任务是短作业任务，从高优先级空闲工人队列中获取一个工人去完成该任务
                else if (!HIW.Empty() && pri == 1)
                {
                        HIW.SetToTail();
                        ii = *HIW.Access(); // get worker ii from the list
                        HIW.Remove();
                        jb.wrk = ii;
                        et = 20; // directly send the task to worker ii
                }
                else
                { // the task is not sent to an idle worker, add to corresponding task queue
                        if (pri == 0)
                        { // low priority job, put to the low priority task queue (FIFO queue)
                                if (!LTQ.Empty())
                                {
                                        LTQ.SetToTail();
                                        LTQ.Insert(jj);
                                }
                                else
                                {
                                        LTQ.EnQueue(jj);
                                }
                        }
                        else if(pri == 2){
                                // new code at 3.18
                                // median priority job, put to the median priority task queue (FIFO queue)
                                if (!MTQ.Empty())
                                {
                                        MTQ.SetToTail();
                                        MTQ.Insert(jj);
                                }
                                else
                                {
                                        MTQ.EnQueue(jj);
                                }
                        }
                        else
                        { // high priorty job, put to high priority task queue (FIFO queue)
                                if (!HTQ.Empty())
                                {
                                        HTQ.SetToTail();
                                        HTQ.Insert(jj);
                                } // put the task to the low priority task queue
                                else
                                {
                                        HTQ.EnQueue(jj);
                                }
                        }
                }
        } // end if(tp==0)
        else if (tp == 1)
        { // receive an idle worker notice 收到一个工人空闲的通知
                ii = jb.wrk;
                kk = ii % MNW;
                if (HTQ.Empty() && LTQ.Empty()) // No task in the both task queue, add the worker to the corresponding idle list
                {
                        if (kk < DNUM)
                        {
                                HIW.EnQueue(ii);
                        } // high prirotiy worker, the first DNUM workers in a master are high priority (reserved) workers
                        else
                        {
                                IW.EnQueue(ii);
                        } // low priority worker
                }
                else
                { // task queue is not empty, send a task to the worker
                        key = 0;
                        if (!HTQ.Empty()) // first check high priority task queue
                        {
                                HTQ.SetToHead();
                                jb = *HTQ.Access();
                                if (kk < DNUM || wfq <= FQW || LTQ.Empty())
                                {
                                        HTQ.Remove();
                                        wfq++;
                                        key = 1;
                                        et = 20;
                                }
                        }

                        if (key == 0)
                        { // no high priroty task, send a low priority task to the worker
                                if (kk >= DNUM)
                                {
                                        LTQ.SetToHead();
                                        jb = *LTQ.Access();
                                        LTQ.Remove();
                                        wfq = 0;
                                        et = 20;
                                } // send a task to an idle worker
                                else
                                {
                                        HIW.EnQueue(ii);
                                }
                        }
                        jb.nowtime = tm;
                        jb.type = 0;
                        jb.wrk = ii;
                }
        }

        if (TM.Empty())
        {
                nexttime = INF;
        }
        else
        {
                TM.SetToHead();
                jj = *TM.Access();
                nexttime = jj.nowtime;
        }
        // if(id==0) { Show_Data();}

        return et;
}

// show worker information
template <class DType>
void master<DType>::Show_Data()
{
        int i = 0;
        job ts;

        cout << "Parameters in Master:"
             << " ID: " << id << " Nexttime: " << nexttime << endl;

        cout << "List all Event: " << endl;
        if (!TM.Empty())
        {
                TM.SetToHead();
                ts = *TM.Access();
                print_job(ts);
                while (TM.Fore())
                {
                        ts = *TM.Access();
                        print_job(ts);
                }
        }
        else
        {
                cout << " No event for the master." << endl;
        }

        cout << "List all tasks in the high prioirty queue:" << endl;
        if (HTQ.Empty())
        {
                cout << " No task in the queue." << endl;
        }
        else
        {
                HTQ.SetToHead();
                ts = *HTQ.Access();
                print_job(ts);
                while (HTQ.Fore())
                {
                        ts = *HTQ.Access();
                        print_job(ts);
                }
        }

        cout << "List all tasks in the low prioirty queue:" << endl;
        if (LTQ.Empty())
        {
                cout << " No task in the queue." << endl;
        }
        else
        {
                LTQ.SetToHead();
                ts = *LTQ.Access();
                print_job(ts);
                while (LTQ.Fore())
                {
                        ts = *LTQ.Access();
                        print_job(ts);
                }
        }

        cout << endl
             << "List all idle workers under the master:" << endl;
        if (IW.Empty())
        {
                cout << " No idle workers." << endl;
        }
        else
        {
                IW.SetToHead();
                i = *IW.Access();
                cout << " Idle worker(s): " << i << " -";
                while (IW.Fore())
                {
                        i = *IW.Access();
                        cout << i << " - ";
                }
        }
        cout << endl
             << "%%%%%%%%%%%%%%%%%%%%%%%%%%End of show data in master%%%%%%%%%%%%%%%%%%%%%%%" << endl;

        return;
}
