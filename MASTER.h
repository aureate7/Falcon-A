// class file for falcon master class
#define threshold 100
#define MIN_THRESHOLD 0.1
#define MAX_THRESHOLD 0.7
#include "DIST.h"
#include <functional>

#include <vector>
#include <map>
#include <utility>
#include <cmath>
#include <random>
#include <limits>
#include <algorithm>
#include "RBTree.h"
// 添加红黑树用于处理三个优先级队列
struct JobKey
{
        double fitness;
        int jobID;

        bool operator<(const JobKey &other) const
        {
                if (fitness != other.fitness)
                        return fitness > other.fitness;
                return jobID < other.jobID;
        }

        bool operator>(const JobKey &other) const
        {
                if (fitness != other.fitness)
                        return fitness < other.fitness;
                return jobID > other.jobID;
        }

        bool operator==(const JobKey &other) const
        {
                return fitness == other.fitness && jobID == other.jobID;
        }
};

template <class DType>
class master
{
public:
        master();
        ~master();
        void Set_ID(int n); // set the ID of the master
        int Get_ID();       // Get the ID of master
        // Initially Set up low (sw) and high (hsw) and median (msw) workers  as idle workers in the master
        void SetWorker(List<int> sw, List<int> hsw, List<int> msw);
        double NextTime();        // return next event time;
        void AddTimeList(job jb); // add job into event list
        int Run_Master(job &jb);  // Run Master event
        void Show_Data();         // show all data in the master
        void Show_Queue();
        void AddPriorityJob(job jb);
        void optimizeQueues();
        double calculateFitness(job &jb);
        void update_all_fitnesses();
        void InsertTaskToHTQ(job &jb);
        void InsertTaskToLTQ(job &jb);
        void InsertMTQ(job &jb);
        int Dynamic_sdl(job &jb, const double tm);

private:
        int id;                       // ID of the master
        int wfq;                      // weight of fair queue
        double nexttime;              // time for next event of the master
        double lastCheckTime;         // 上次检查时间
        int task_arr, high, mid, low; // 任务分配数，高，中，低     用于计算占用率
        double I_mid, I_mworker;      // 中优先级任务占所有任务的比例 / 中优先级工人占总任务数的比例
        double threshold_MIW;         // 设置中优先级空闲工人阈值
        int consecutiveLowCount;
        bool emergency; // 设置紧急模式
        List<int> IW;   // list of low priority ideal workers
        List<int> MIW;  // list of median priority workers(master结点中的中优先级工人队列)
        List<int> HIW;  // list of high priority workers (only for short jobs)
        List<job> LTQ;  // queue for low priority tasks
        List<job> HTQ;  // queue for high priority tasks
        List<job> MTQ;  // queue for median priority tasks
        List<job> TM;   // List all events of the  master

        // RBTree<JobKey, job> LTQ; // red-black tree for low priority tasks
        // RBTree<JobKey, job> HTQ; // red-black tree for high priority tasks
        // RBTree<JobKey, job> MTQ; // red-black tree for median priority tasks
};

// 记录阈值变化
void logThreshold(double currentTime, double thre)
{
        std::ofstream logFile("falconOutput/threshold_log.txt", std::ios::app); // 追加模式打开文件
        if (logFile.is_open())
        {
                logFile << "Time: " << currentTime << ", Threshold: " << thre << std::endl;
                logFile.close();
        }
        else
        {
                std::cerr << "Error: Unable to open file for logging!" << std::endl;
        }
}

template <class DType>
master<DType>::master()
{
        id = -1;
        wfq = 0;
        lastCheckTime = 0;
        task_arr = high = mid = low = 0;
        I_mid = I_mworker = 0;
        threshold_MIW = 0.5;
        consecutiveLowCount = 0;
        emergency = false;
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
        MIW.kill();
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
void master<DType>::SetWorker(List<int> sw, List<int> hsw, List<int> msw)
{
        IW = sw;
        HIW = hsw;
        MIW = msw;
}

// 等待时间每增加10秒，优先级提升0.5
// double calculatePriorityBoost(double waitTime)
// {
//         return 0.05 * waitTime; // 每多等待1秒优先级便提高0.05
// }

// template <class DType>
// void master<DType>::AddPriorityJob(job jb, List<job> &queue)
// {
//         double priority = jb.fitness; // 获取任务的优先级
//         // 如果队列为空
//         if (queue.Empty())
//         {
//                 queue.EnQueue(jb); // 直接将任务加入到队列中
//                 return;            // 退出函数
//         }
//         // 设置队列的当前位置为头部，以便从头开始遍历
//         queue.SetToHead();
//         // 如果传入的任务优先级高于队列中第一个任务的优先级（队列为空时不执行此操作）
//         if (priority > queue.Access()->priority)
//         {
//                 queue.EnQueue(jb); // 将任务插入到队列头部
//                 return;            // 退出函数
//         }
//         // 将队列的当前位置设置为尾部
//         queue.SetToTail();
//         // 如果传入的任务优先级低于或等于队列中最后一个任务的优先级
//         if (priority <= queue.Access()->priority)
//         {
//                 queue.Insert(jb); // 在当前位置之后插入新任务
//                 return;           // 退出函数
//         }
//         // 如果新任务的优先级介于队列中任务的优先级之间，则从尾部向前遍历队列
//         while (queue.Back())
//         {
//                 // 如果找到一个任务，其优先级低于新任务的优先级
//                 if (priority > queue.Access()->priority)
//                 {
//                         queue.Insert(jb); // 在该位置之后插入新任务
//                         return;           // 退出函数
//                 }
//         }
//         // 如果遍历完整个队列都没有找到合适的插入位置，则将新任务加入到队列头部
//         queue.EnQueue(jb);
// }

// 插入带优先级的作业到相应队列
// template <class DType>
// void master<DType>::AddPriorityJob(job jb) {
//     jb.fitness = calculateFitness(jb);
//     JobKey key{jb.fitness, jb.ID};

//     if (jb.jb_type == 0) {
//         LTQ.insert(key, jb);
//     } else if (jb.jb_type == 2) {
//         MTQ.insert(key, jb);
//     } else {
//         HTQ.insert(key, jb);
//     }
// }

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
                nexttime = tm;  // 设置下一个时间点为作业的时间
                return;         // 退出函数
        }

        // 设置TM的当前位置为头部，以便从头开始遍历
        TM.SetToHead();
        tim = TM.Access()->nowtime; // 获取头部作业的执行时间（头部作业为最早的执行时间）
        TM.SetToTail();             // 将TM的当前位置设置为尾部
        // 如果传入的作业时间大于或等于时间列表中最后一个作业的执行时间
        if (tm >= TM.Access()->nowtime)
        {
                TM.Insert(jb);  // 在当前位置之后插入新作业
                nexttime = tim; // 更新下一个时间点为表头元素
                return;         // 退出函数
        }
        // 如果新作业的时间早于时间列表中最后一个作业的执行时间，则从尾部向前遍历列表
        while (TM.Back())
        {
                // 如果找到一个作业，其执行时间早于新作业的执行时间
                if (tm > TM.Access()->nowtime)
                {
                        TM.Insert(jb);  // 在该位置之后插入新作业
                        nexttime = tim; // 更新下一个时间点为表头元素
                        return;         // 退出函数
                }
        }

        // 如果遍历完整个列表都没有找到合适的插入位置，则将新作业加入到表头
        TM.EnQueue(jb);
        nexttime = tm; // 更新下一个时间点    tm为nexttime
}

/*********************************************************************************************************
run leaf node events (main master funtion):
0: receive a task from a distributor
1: receive an idle worker notice from a worker

return
20: send a task to a worker
0: otherwise
21: send a task to a mid worker by looping execute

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
        // double lastCheckTime = 0;
        double currentTime = 0;
        // double waitTime;      // 计算等待时间
        // double priorityBoost; // 计算基于等待时间的优先级提升
        // cout << "Run_Master" << endl;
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
        currentTime = jb.nowtime;

        // 参数设置
        const double targetIdle = 0.1; // 目标空闲率
        const double delta = 0.05;     // 容忍范围
        const double inc = 0.1;        // 阈值步长
        // const double MIN_THRESHOLD = 0.2;    // 最低阈值
        // const double MAX_THRESHOLD = 1.0;    // 最高阈值
        const double defaultThreshold = 0.5; // 默认中间值

        // 每200秒检测一次
        if (currentTime - lastCheckTime >= 200.0)
        {
                lastCheckTime = currentTime;
                double idleRate = MIW.Size() * 1.0 / MNUM; // 计算当前中优先级工人空闲率

                if (idleRate > targetIdle + delta)
                {
                        // 如果空闲率较高，则降低阈值
                        threshold_MIW = std::max(threshold_MIW - inc, MIN_THRESHOLD);
                        consecutiveLowCount = 0; // 重置连续低空闲计数
                }
                else if (idleRate < targetIdle - delta)
                {
                        // 如果空闲率过低，增加连续计数
                        consecutiveLowCount++;
                        if (consecutiveLowCount >= 3)
                        {
                                // 连续3次空闲率过低，重置阈值为默认值
                                threshold_MIW = defaultThreshold;
                                consecutiveLowCount = 0;
                        }
                        else
                        {
                                threshold_MIW = std::min(threshold_MIW + inc, MAX_THRESHOLD);
                        }
                }
                else
                {
                        // 在容忍范围内，不调整
                        consecutiveLowCount = 0;
                }
                // logThreshold(currentTime, threshold_MIW); // 记录当前阈值到文件
        }

        if (tp == 0) // receive a task from a distributor 主结点收到一个任务
        {
                task_arr++;
                if (pri == 1)
                {
                        high++;
                }
                else if (pri == 2)
                {
                        mid++;
                }
                else
                {
                        low++;
                }
                if (high * 1.0 / task_arr >= 0.4 && !emergency) // 紧急模式开启条件：高优先级任务占总数大于40%
                {
                        emergency = true;
                }

                if (emergency)
                {
                        if (high / task_arr <= 0.25) // 紧急模式关闭条件：高优先级任务总数占总数少于30%
                        {
                                emergency = false;
                        }
                        // 此部分为紧急模式时执行的代码
                        // 紧急模式下所有工人用于调度高优先级任务
                        if (pri == 1)
                        { // 若为高优先级任务
                                if (!IW.Empty())
                                { // Low priority idle worker list is not empty
                                        // master结点中留有专门为低优先级任务服务的低优先级工人 以避免阻塞时发生饥饿现象
                                        // 非空则执行该语句，表示存在低优先级工人处理任务
                                        IW.SetToTail();
                                        ii = *IW.Access(); // get worker ii from the list
                                        IW.Remove();
                                        jb.wrk = ii;
                                        et = 20; // directly send the task to worker ii
                                }
                                else if (!MIW.Empty())
                                {
                                        MIW.SetToTail();
                                        ii = *MIW.Access(); // get worker ii from the list
                                        MIW.Remove();
                                        jb.wrk = ii;
                                        et = 20; // directly send the task to worker ii
                                }
                                else if (!HIW.Empty())
                                {
                                        HIW.SetToTail();
                                        ii = *HIW.Access(); // get worker ii from the list
                                        HIW.Remove();
                                        jb.wrk = ii;
                                        et = 20; // directly send the task to worker ii
                                }
                                else
                                {
                                        // 若无空闲工人则直接进入高优先级队列
                                        if (!HTQ.Empty())
                                        {
                                                // HTQ.circleList();
                                                HTQ.SetToTail();
                                                HTQ.Insert(jj);
                                                // HTQ.Insert_pri(jj);
                                                // InsertTaskToHTQ(jj);

                                        } // put the task to the high priority task queue
                                        else
                                        {
                                                HTQ.EnQueue(jj);
                                        }
                                }
                        } // end if(pri==1)
                        else
                        { // 若为中、低优先级任务
                                if (pri == 2)
                                {
                                        // 若为中优先级任务
                                        if (!MTQ.Empty())
                                        {
                                                // HTQ.circleList();
                                                MTQ.SetToTail();
                                                MTQ.Insert(jj);
                                                // HTQ.Insert_pri(jj);
                                                // InsertTaskToHTQ(jj);

                                        } // put the task to the high priority task queue
                                        else
                                        {
                                                MTQ.EnQueue(jj);
                                        }
                                }
                                else
                                {
                                        // 若为低优先级任务
                                        if (!LTQ.Empty())
                                        {
                                                // HTQ.circleList();
                                                LTQ.SetToTail();
                                                LTQ.Insert(jj);
                                                // HTQ.Insert_pri(jj);
                                                // InsertTaskToHTQ(jj);

                                        } // put the task to the high priority task queue
                                        else
                                        {
                                                LTQ.EnQueue(jj);
                                        }
                                }
                        }
                } // end if(emergence)
                else
                { // 非紧急模式则正常调度
                        // printf("Master id: %d, task_arr: %d, high: %d, mid: %d, low: %d\n", id, task_arr, high, mid, low);
                        if (!IW.Empty())
                        { // Low priority idle worker list is not empty
                                // master结点中留有专门为低优先级任务服务的低优先级工人 以避免阻塞时发生饥饿现象
                                // 非空则执行该语句，表示存在低优先级工人处理任务
                                IW.SetToTail();
                                ii = *IW.Access(); // get worker ii from the list
                                IW.Remove();
                                jb.wrk = ii;
                                et = 20; // directly send the task to worker ii
                        }
                        // 修改策略：在此处再加一个elif语句 处理中优先级任务/工人情况
                        // 策略说明：一个低优先级任务按以下顺序来抽取工人处理：低优先级工人 -> 中优先级工人 -> 高优先级工人
                        // 若低优先级工人列表为空（无空闲工人）但中优先级空闲工人队列不为空
                        // 若该任务是短作业任务，从中优先级空闲工人队列中获取一个工人去完成该任务
                        else if (!MIW.Empty() && ((pri == 2 && MIW.Size() * 1.0 / MNW > 0.05) || pri == 1 || (pri == 0 && MIW.Size() * 1.0 / MNUM > threshold_MIW)))
                        // else if (!MIW.Empty() && ((pri == 1 && MIW.Size() * 1.0 / MNW > 0.05) || pri == 2))
                        { // 为确保中优先级工人不完全被高优先级作业阻塞，故每个MASTER会预留5%的中优先级工人专门处理中优先级作业
                                // 为确保低优先级工人不足而中优先级工人过多空闲的情况，当空闲的中优先级工人大于threshold_MIW时可被分配执行低优先级任务，后续可从时间段空闲考虑
                                // 中优先级空闲工人表中非空，且满足以下任一条件可执行：1. 若为高优先级任务，则中优先级空闲工人率大于5%即可分配 2. 中优先级任务直接分配（可以从这里入手优化高优先级任务） 3. 若为低优先级任务，则中优先级空闲工人率大于threshold_MIW即可分配
                                MIW.SetToTail();
                                ii = *MIW.Access(); // get worker ii from the list
                                MIW.Remove();
                                jb.wrk = ii;
                                et = 20; // directly send the task to worker ii
                        }
                        // Low priority idle worker list is empty, but high priority idle worker list is not empty
                        // if the task is a short job task, get one worker from high priority worker idle list
                        // send the task to the worker
                        // 若低、中优先级工人列表为空（无空闲工人）但高优先级空闲工人队列不为空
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
                                // Queue Event
                                // 若三张工人列表均无人执行任务，则表明所有工人均忙碌 故把该任务放入对应的队列中排队
                                // jj.fitness = calculateCost(jj);
                                if (pri == 0)
                                { // low priority job, put to the low priority task queue (SJF queue)
                                        // AddPriorityJob(jj);
                                        // 若为长任务 则放入低优先级队列排队
                                        if (!LTQ.Empty())
                                        {
                                                // LTQ.circleList();
                                                LTQ.SetToTail();
                                                LTQ.Insert(jj);
                                                // InsertTaskToLTQ(jj);
                                                // LTQ.InsertWithWFQ(jj);
                                                // LTQ.Insert_pri(jj);
                                        }
                                        else
                                        {
                                                LTQ.EnQueue(jj);
                                        }
                                        // LTQ.Insert_pri(jj);
                                        // AddPriorityJob(jj, LTQ);
                                }
                                else if (pri == 2)
                                {
                                        // 若为中任务，则放入中优先级队列排队
                                        // new code at 3.18
                                        // median priority job, put to the median priority task queue (WFQ queue)
                                        if (!MTQ.Empty())
                                        {
                                                // 若中优先级队列不为空 则插入到队尾排队
                                                MTQ.SetToTail();
                                                MTQ.Insert(jj);
                                                // InsertMTQ(jj);
                                                // MTQ.SetToHead();
                                                // MTQ.InsertWithWFQ(jj);
                                        }
                                        else
                                        {
                                                // 否则直接入队即可
                                                MTQ.EnQueue(jj);
                                        }
                                        // MTQ.Insert_pri(jj);
                                        // AddPriorityJob(jj, MTQ);
                                }
                                else
                                { // high priorty job, put to high priority task queue (FIFO queue)
                                        // 若为短任务，则放入高优先级队列排队
                                        if (!HTQ.Empty())
                                        {
                                                // HTQ.circleList();
                                                HTQ.SetToTail();
                                                HTQ.Insert(jj);
                                                // HTQ.Insert_pri(jj);
                                                // InsertTaskToHTQ(jj);

                                        } // put the task to the high priority task queue
                                        else
                                        {
                                                HTQ.EnQueue(jj);
                                        }
                                        // AddPriorityJob(jj, HTQ);
                                }
                        }
                }
        }// end if(tp==0)
        else if (tp == 1)
        {                      // receive an idle worker notice 收到一个工人空闲的通知
                // print_job(jb);
                ii = jb.wrk;   // 获取工人id
                kk = ii % MNW; // 判断工人类型(前2%为高优先级)
                task_arr--;
                if (pri == 1)
                {
                        high--;
                }
                else if (pri == 0)
                {
                        low--;
                }
                else
                {
                        mid--;
                }

                // update_all_fitnesses();
                // if (HTQ.is_empty() && MTQ.is_empty() && LTQ.is_empty())
                if (HTQ.Empty() && MTQ.Empty() && LTQ.Empty()) // No task in all three queues
                {
                        if (kk < DNUM)
                        {
                                HIW.EnQueue(ii); // high priority worker
                        }
                        else if (kk < DNUM + MNUM) // Check if the worker falls into the middle priority range
                        {
                                MIW.EnQueue(ii); // Add to middle priority idle worker list
                        }
                        else
                        {
                                IW.EnQueue(ii); // low priority worker
                        }
                }
                else
                { // task queue is not empty, send a task to the worker
                        // 此处处理队列任务调度问题  移除队列任务
                        // 关于公平队列权重wfq
                        /*
                        此处设置高、中优先级队列每出队一个任务则wfq++ 表示有一个（短作业或中作业）被处理
                        该值wfq越高，说明当前长作业（低优先级）越被搁置（同时也表明被处理的概率越高，当wfq>WQF后必然优先处理长作业）
                        而当低优先级队列有任务出队，则说明低优先级任务（长作业）得到处理，则将wfq置0，以重新开始计算权重
                        */
                        key = 0;
                        // if (!HTQ.is_empty()) // RBTree coded by 7.18
                        if (!HTQ.Empty()) // first check high priority task queue
                        {
                                HTQ.SetToHead();
                                jb = *HTQ.Access();
                                // jb = HTQ.get_min(); // RBTree coded by 7.18
                                // if (kk < DNUM || wfq <= FQW || (MTQ.is_empty() && LTQ.is_empty())) // RBTree coded by 7.18
                                if (kk < DNUM || wfq <= FQW || (MTQ.Empty() && LTQ.Empty()) || emergency)
                                {
                                        // 优化等待时间的核心 此处逻辑为判断工人属于哪一类优先级 然后将其分配进对应队列中处理作业
                                        // 本人想法是对于高优先级取消判断工人id或应用群体智能优化算法进行辅助判断（后果是低优先级可能会遇到更大的阻塞饥饿现象）
                                        HTQ.Remove();
                                        wfq++;
                                        key = 1;
                                        et = 20;
                                }
                        }
                        // if (key == 0 && !MTQ.is_empty()) // RBTree coded by 7.18
                        if (key == 0 && !MTQ.Empty()) // then check middle priority task queue
                        {
                                MTQ.SetToHead();
                                jb = *MTQ.Access();
                                // jb = MTQ.get_min(); // RBTree coded by 7.18
                                // if ((DNUM <= kk && kk < DNUM + MNUM) || wfq <= FQW || LTQ.is_empty())
                                if (DNUM <= kk && kk || wfq <= FQW || LTQ.Empty()) // Corrected condition for middle priority workers
                                {
                                        MTQ.Remove();
                                        // MTQ.remove({jb.fitness,jb.ID});
                                        wfq++;
                                        key = 1;
                                        et = 20;
                                }
                                // if ((DNUM <= kk && kk < DNUM + MNUM) || priorityBoost > threshold || LTQ.Empty() || wfq <= FQW)
                                // { // threshold为优先级阈值 (设置为100,则表示等待2000秒时达到阈值)
                                //         MTQ.Remove();
                                //         wfq++;
                                //         key = 1;
                                //         et = 20;
                                // }
                        }
                        // if (key == 0 && !LTQ.is_empty())
                        else if (key == 0 && !LTQ.Empty())
                        {
                                if (kk >= DNUM + MNUM) // 当前返回的工人为低优先级
                                {
                                        LTQ.SetToHead();
                                        jb = *LTQ.Access();
                                        LTQ.Remove();
                                        wfq = 0;
                                        et = 20;
                                } // end if (kk >= DNUM + MNUM)
                                else
                                {
                                        if (kk < DNUM)
                                        {
                                                // 完成任务的工人是高优先级工人 直接入队
                                                HIW.EnQueue(ii);
                                        }
                                        else
                                        {
                                                // mid worker 中优先级工人
                                                if ((MIW.Size() + 1) * 1.0 / MNUM > threshold_MIW)
                                                {
                                                        // 满足中优先级工人空闲条件
                                                        LTQ.SetToHead();
                                                        jb = *LTQ.Access();
                                                        LTQ.Remove();
                                                        wfq = 0;
                                                        et = 20;
                                                }
                                                else{
                                                        MIW.EnQueue(ii);
                                                }
                                                
                                        }
                                }
                        }
                        jb.nowtime = tm;
                        jb.type = 0;
                        jb.wrk = ii;
                }
        }

        // 更新nexttime （TM的头结点已被删除，因此新的头结点即表示下一个作业抵达时间nexttime）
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
        // cout << "master id: " << id << ", highWorker: " << HIW.Size() << ", highJob: " << high
        //      << ", midWorker: " << MIW.Size() << ", midJob: " << mid
        //      << ", lowWorker: " << IW.Size() << ", lowJob: " << low << endl;

        if (MIW.Size() * 1.0 / MNUM > threshold_MIW && !LTQ.Empty())
        {
                // et = 21;  // 判断中优先级工人空闲度是否在阈值内以及低优先级队列是否仍有任务排队，若在空闲阈值内则分配部分中优先级工人帮忙执行低优先级任务（et==21）
                // 满足动态调度条件时，把低优先级队列第一个任务取出并加入至TM表重新参与调度
                LTQ.SetToHead();
                jj = *LTQ.Access();
                LTQ.Remove();
                jj.nowtime = tm;
                AddTimeList(jj);
        }
        // cout << "Run_Master" << endl;
        return et;
}

template <class DType>
int master<DType>::Dynamic_sdl(job &jb, const double tm)
{ // 动态分配中优先级工人，以平衡空闲中优先级工人数量和正在排队的低优先级任务
        // 此处用于处理中优先级工人空闲度过高，分配中优先级工人去执行低优先级任务的核心调度逻辑
        int ii, kk, et, tp, pri; // pri:short(1) median(2) long(0)
        job jj;
        // double tm;
        // cout << "Dynamic_sdl" << endl;
        // double lastCheckTime = 0;
        // double currentTime = 0;
        // double waitTime;      // 计算等待时间
        // double priorityBoost; // 计算基于等待时间的优先级提升
        /*
        重难点函数： 任务出队的时间，可能无需访问时间表（或者无需移除时间表？）
                下一步：了解时间表TM的结构及其存放节点内容，然后可知是否需要移除对应代码
                本函数仅负责中优先级工人对低优先级任务的动态调度


                直至3.30 13:20 出现Segment Falut 11 即指针内存溢出问题，判断为此函数访问了空指针，此处需要进一步判断原因 原因：没有MIW.SetToTail()
                空指针应该出现在了第二个if判断逻辑上，TM表表头元素是活生生的任务，但我们却将其忽略了反而去引出低优先级队列表，从而导致内存溢出

        */
        et = 0; // 此处jb.nowtime为上一个jb的nowtime，动态调度中的nowtime均统一为上一个jb的nowtime
        // if (TM.Empty())
        // {
        //         nexttime = INF;
        //         return et;
        // }

        // TM.SetToHead();
        // jj = *TM.Access();
        // TM.Remove(); // 不移除TM节点，因为本次执行的是低优先级队列的任务而非TM表中的任务

        // tp = jj.type;
        // tm = jj.nowtime;
        // jb = jj;
        // pri = jb.jb_type; // short(1) median(2) long(0)
        // currentTime = jb.nowtime;

        if (!MIW.Empty() && !LTQ.Empty() && MIW.Size() * 1.0 / MNUM > threshold_MIW)
        {
                // if (id==0)
                // {
                //         Show_Data();
                // }
                
                // 中优先级工人表非空且低优先级任务队列非空 则分配一个中优先级工人去执行低优先级任务
                MIW.SetToTail();
                ii = *MIW.Access();
                MIW.Remove();
                jb.wrk = ii;
                LTQ.SetToHead();
                jb = *LTQ.Access();
                LTQ.Remove();
                jb.nowtime = tm;
                jb.type = 0;
                wfq = 0;
                et = 20;
        }
        else
        {
                return et;
        }

        // 更新nexttime
        // if (TM.Empty())
        // {
        //         nexttime = INF;
        // }
        // else
        // {
        //         TM.SetToHead();
        //         jj = *TM.Access();   
        //         nexttime = jj.nowtime;
        // }

        // int i = -1;
        // if (MIW.Size() * 1.0 / MNUM > threshold_MIW && !LTQ.Empty())
        // {
        //         if (MIW.Empty())
        // {
        //         cout << " No idle workers." << endl;
        // }
        // else
        // {
        //         MIW.SetToHead();
        //         i = *MIW.Access();
        //         cout << " Idle mid worker(s): " << i << " -";
        //         while (MIW.Fore())
        //         {
        //                 i = *MIW.Access();
        //                 cout << i << " - ";
        //         }
        //         cout << endl;
        // }
        //         et = 21;
        // }



        if (MIW.Size() * 1.0 / MNUM > threshold_MIW && !LTQ.Empty())
        {
                et = 21;  // 判断中优先级工人空闲度是否在阈值内以及低优先级队列是否仍有任务排队，若在空闲阈值内则分配部分中优先级工人帮忙执行低优先级任务（et==21）
        }
        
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

template <class DType>
void master<DType>::Show_Queue()
{
        if (!LTQ.Empty())
        {
                printJobQueue(LTQ, "低优先级");
        }

        if (!MTQ.Empty())
        {
                printJobQueue(MTQ, "中优先级");
        }

        if (!HTQ.Empty())
        {
                printJobQueue(HTQ, "高优先级");
        }
}

// 插入任务到高优先级队列HTQ，保持队列按任务执行时间从小到大的顺序
template <class DType>
void master<DType>::InsertTaskToHTQ(job &jb)
{
        double taskExecutionTime = jb.etim; // 获取任务执行时间
        if (HTQ.Empty())
        {
                HTQ.EnQueue(jb); // 队列为空时，直接插入
                return;
        }

        job currentJob;
        HTQ.SetToTail();

        // 遍历队列并按执行时间插入任务
        while (1)
        {
                currentJob = *HTQ.Access(); // 获取当前队列中的任务
                if (taskExecutionTime >= currentJob.etim)
                {
                        HTQ.Insert(jb); // 如果当前任务的执行时间大于等于队列中的任务执行时间，插入到队列
                        return;
                }

                if (!HTQ.Fore())
                {
                        break; // 如果队列已经遍历到最后，跳出循环
                }
        }

        // 如果队列末尾仍未插入，则插入到队尾
        HTQ.EnQueue(jb);
}

// 插入任务到低优先级队列LTQ，保持队列按任务执行时间从小到大的顺序
template <class DType>
void master<DType>::InsertTaskToLTQ(job &jb)
{
        double taskExecutionTime = jb.etim; // 获取任务执行时间
        if (LTQ.Empty())
        {
                LTQ.EnQueue(jb); // 队列为空时，直接插入
                return;
        }

        job currentJob;
        LTQ.SetToTail();

        // 遍历队列并按执行时间插入任务
        while (1)
        {
                currentJob = *LTQ.Access(); // 获取当前队列中的任务
                if (taskExecutionTime >= currentJob.etim)
                {
                        // 尾插法
                        LTQ.Insert(jb); // 如果当前任务的执行时间大于等于队列中的任务执行时间，插入到队列
                        return;
                }

                if (!LTQ.Fore())
                {
                        break; // 如果队列已经遍历到最后，跳出循环
                }
        }

        // 如果队列末尾仍未插入，则插入到队尾
        LTQ.EnQueue(jb);
}

template <class DType>
void master<DType>::InsertMTQ(job &jb)
{
        // 计算任务权重
        double weight = (1 / jb.etim) + (1 / (jb.nowtime - jb.stime + 1));

        // 如果队列为空，直接入队
        if (MTQ.Empty())
        {
                MTQ.EnQueue(jb);
                return;
        }

        // 否则，遍历队列找到合适的位置插入
        MTQ.SetToHead();
        while (1)
        {
                job temp = *MTQ.Access();
                double temp_weight = (1 / temp.etim) + (1 / (temp.nowtime - temp.stime + 1));

                if (weight >= temp_weight)
                {
                        // 插入当前任务
                        MTQ.Insert(jb);
                        return;
                }
                if (!HTQ.Fore())
                {
                        break; // 如果队列已经遍历到最后，跳出循环
                }
        }

        // 如果所有任务的权重都比当前任务低，则插入到队尾
        MTQ.EnQueue(jb);
}
