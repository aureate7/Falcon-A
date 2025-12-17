
/*#########################################################################################
The simulator of pigeon------The University of Texas at Arlongton
Group members: Zhijun Wang, Huiyang Li, Zhongwei Li, Xiaocui Sun, Jia Rao, Hao Che and Hong Jiang
The man program of pigeon: pigeon.cpp

Encoding = UTF-8

The preparing schedule is sliding windows like the course of Computer Network.
eg. Different worker will be labeled different tag, and they will enlist base on the current jobs circumstance.
        For example, there are a group including 10 low priority workers, 3 median priority workers and a high priority worker.
        Then low and median worker will enlist idle worker list each other one by one after they finish their job by modifying the priority tag respectively.
        Meanwhile, they will also retain the least number of worker list respectively.
###########################################################################################*/

#include <iomanip>
#include <math.h>
#include <fstream>
#include <iostream>
#include "global.h"
#include <vector>
#include <algorithm>
#include <numeric>
#include "customCompute.h"
using namespace std;
#define GAP 2000
#define MAX_COUNT 30000

int main(int argc, char **argv)
{
        /*
1. **整型变量**:
   - `int i, ii, j, k, kk, n, nn, dis, code, key, ll, lll, run;`：这些是通用的整型变量，用作循环计数器、索引或存储特定值（如`dis`可能代表分配者或调度者的ID，`code`用于存储函数返回的状态码，`key`可能用于存储当前处理的元素的关键字或ID，`run`可能表示当前执行的仿真阶段）。

2. **双精度浮点型变量**:
   - `double xx, tt, ttt, tm, runtime, now_time;`：这些变量通常用于存储时间（如`runtime`, `now_time`）或其他需要高精度的数值（如`xx`可能用于存储任务执行时间）。
        tt - be supported to total time
3. **完成时间和等待时间数组**:
   - `int finish_time[5000], wait_time[5000];`：用于记录在5000个时间间隔内的作业完成时间和等待时间。

4. **性能指标统计变量**:
   - `int n99, n999, w99, w999;`：分别用于存储99百分位和999百分位的完成时间和等待时间统计。
   - `double total_act, total_cnt, cnt_act, cnt_cnt, total_time, t_time, w_time;`：用于存储总活动时间、总计数、当前活动时间、当前计数、总完成时间、当前周期完成时间、等待时间等统计信息。
   - `double temp_sum, temp_z, qload, qload_t, RTM, NJT;`：用于存储临时求和值、队列负载、时间标记等。

5. **作业和作业工作者对象**:
   - `job jb, jbb;`：可能用于表示当前处理的作业对象。
   - `jobworker jw;`：可能表示处理作业的工作者或节点。

6. **列表和流对象**:
   - `List<int> lt, lst;` 和 `List<double> ltm;`：可能用于存储整型和浮点型数据的列表，如任务ID列表或任务执行时间列表。
   - `ofstream myfile;` 和 `ifstream infile;`：分别用于输出和输入文件操作。
   - `vector<double> avg_load;`：用于存储平均负载数据。

7. **其他计数器和索引**:
   - `long total_job, total_fin, job_num, zerow, jj;`：用于计数总作业数、完成作业数、周期内作业数、零等待作业数等。
   - `int ms_idle, ms_cnt[NM];`：`ms_idle` 可能表示空闲的主节点数，`ms_cnt` 数组可能用于计数每个主节点的空闲状态。
   - `double cntms, idms;`：用于计算主节点的总计数和空闲时间统计。
        */
        int i, ii, j, k, kk, n, nn, dis, code, key, ll, lll, run;
        double xx, tt, ttt, tm, runtime, now_time;
        int finish_time[MAX_COUNT], wait_time[MAX_COUNT]; // reord job completion time in 5000 interval
        int n99, n999, w99, w999;
        double total_act, total_cnt, cnt_act, cnt_cnt, total_time, t_time, w_time;
        double temp_sum, temp_z, qload, qload_t, RTM, NJT; // NJT:next job time RTM:the time to periodical calculate the load percentage of workers, +10 means 1st calculate load at runtime+10 second
        long total_job, total_fin, job_num, zerow, jj;
        int ms_idle, ms_cnt[NM];
        double cntms, idms;
        int priority;   // 设置优先级
        int hjob, mjob; // 统计已到达的中高优先级作业数量
        // 定义一个变量来记录上次执行的 total_fin 值
        static double lastTime = 0;
        int cnt_dy = 0, cnt_master = 0;
        job jb, jbb;
        jobworker jw;
        List<int> lt, lst; // lt：被选中的master调度器
        List<double> ltm;  // 读取到的单个任务执行时间
        // ofstream myfile;
        ifstream infile;
        vector<double> avg_load;

        // 新增存储不同优先级作业的执行时间和等待时间的容器
        std::vector<double> highPriorityExecTimes;
        std::vector<double> highPriorityWaitTimes;
        std::vector<double> midPriorityExecTimes;
        std::vector<double> midPriorityWaitTimes;
        std::vector<double> lowPriorityExecTimes;
        std::vector<double> lowPriorityWaitTimes;
        // open output file, store the results in format: Job ID; job type (short or long);
        //  fanout (number of tasks); job completion time;  job waiting time (queue plus communication time);
        // myfile.open("/Users/aureate7/Documents/Data/Falcon/traces/output/new_output_file_name1.txt");
        // 输出表头
        // myfile << "jb.ID" << "," << "jb.priority" << "," << "jb.type" << "," << "jb.fan" << "," << "jb.completedTime" << "," << "jb.waitTime" << endl;
        // open the input file(tace file), specify the path and file name
        // input file format: arrival time; fanout degree; average task execution time; individual task execution time 到达时间；任务个数；任务平均执行时间；单个任务执行时间

        // infile.open("path/input_file_name"); // input trace file path and name;
        string Nw = "Nw100";  // 输出文件名 每个主结点的工人数量
        string HML = "226";  // 输入文件夹名
        // string filename = "/Users/aureate7/Documents/Data/Falcon/traces/normal_same_trace_latest/new2/google/google_Ng100/google_Ng100_lambda0.12F100.txt"; // 修改traces数据集类型时记得修改短作业截止时间
        string filename = "/Users/aureate7/Documents/Data/Falcon/traces/normal_same_trace_latest/google/" + HML + "/google_lambda0.15F35.32.txt";
        // string filename = "/Users/aureate7/Documents/Data/Falcon/traces/normal_same_trace_latest/google/" + HML + "/google_Ng50_lambda0.12F50.txt";
        // new2: 4:3:3   |  new3: 2:3:5
        // filename = "/Volumes/FORWORK/traces/re1/1010/yahoo/yahoo_lambda0.05F100_1.txt";
        infile.open(filename, ios::in);

        // Initial parameters to 0
        n99 = n999 = w99 = w999 = 0;
        total_act = total_cnt = 0;
        total_job = total_fin = job_num = zerow = hjob = mjob = 0;

        cnt_act = cnt_cnt = total_time = t_time = w_time = 0;
        cntms = idms = 0;
        priority = 0;
        // highPriorityWaitTimes.reserve(100000); // 假设你不超过 10 万个数据

        // Set current time as random seed
        srand(time(NULL));

        // set up system parameters
        Setup();

        // Initiate performance metrics
        for (i = 0; i < MAX_COUNT; i++)
        {
                finish_time[i] = wait_time[i] = 0;
        }

        // read the first job arrival time from the input file
        infile >> runtime; // 第一次读取 任务到达时间arrival time

        // run=1, start a new job
        run = 1;

        // RTM is the time to peridoical calculate the load percentage of workers, +10 means 1st calculate load at runtime+10 second
        RTM = runtime + 10;

        // NJT: next job time
        NJT = 0;
        key = 0;

        // Initial values of jj, ll and lll
        jj = 0;
        ll = lll = 0;

        // main process for pigeon****
        while (runtime < endtime) // #最大模拟仿真时间10000000*********************结束时间一千万秒 需注意数据中的时间不要过大 以免超出该范畴
        {
                switch (run)
                {
                        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                case (1):           // Start a new job
                        ltm.kill(); // clean list

                        // read job information from file
                        //  job type is set to 0, msid is set to 0
                        infile >> jb.fan; // 第二次读取 任务数量 fanout degree
                        jb.ID = jnumber;  // 第jnumber個job
                        jnumber++;
                        jb.nowtime = jb.stime = runtime;
                        jb.deadline = 0;
                        jb.msid = 0;
                        jb.type = 0;
                        jb.fitness = 0;
                        infile >> jb.priority; // 新增读取:优先级

                        // xx the average task execution time for a job, job type is set based on xx and job type cutoff time
                        infile >> xx; // 第三次读取 平均任务时间 average task execution time
                        // if (xx <= short_cutoff) // 平均任务执行时间小于等于short_cutoff指标则为短任务short 否则为长任务long
                        // {
                        //         jb.jb_type = 1;
                        // } // set job to be short (1) or long (0)
                        // else
                        // {
                        //         jb.jb_type = 0;
                        // }
                        // 新的代码 判断三种优先级类型 set job to be short(1) or long(0) or median(2)
                        // 1-4 低优先级  5-7 中优先级 8-10 高优先级
                        if (jb.priority >= 8)
                        {
                                jb.jb_type = 1; // 高优先级  短作业
                        }
                        else if (jb.priority >= 5)
                        {
                                jb.jb_type = 2; // 中优先级  中作业
                        }
                        else
                        {
                                jb.jb_type = 0; // 低优先级  长作业
                        }

                        // random select a job distributor (i.e., job scheduler) to handle the job 随机选择一个作业调度器来处理作业
                        jb.dis = (int)(ND * get_random());
                        // Initial set 0 as task execion time, number of task, longest task exection time
                        jb.etim = 0;  // task execution time
                        i = 0;        // number of task
                        jb.ltime = 0; // longest task execution time

                        // check if there are  more jobs in the trace or not, if no, set next job arrival time to infinite, break from reading a new job 即检查下一行是否还有数据
                        if (infile.eof()) // 检查文件指针当前指向的行是否是最后一行 用于判断文件指针是否处于最后
                        {
                                NJT = INF; // infinite number
                                break;
                        }

                        // read the task execution times of the job and store in the list ltm, record the longest task execution time
                        // 读取作业中的任务执行时间并存储在list列表ltm中，记录最长的任务执行时间
                        while (!infile.eof())
                        {
                                infile >> xx; // 第四次读取 单个任务执行时间 individual task execution time  至此一行数据读取完毕
                                ltm.EnQueue(xx);
                                if (xx > jb.ltime)
                                {
                                        jb.ltime = xx; // 获取单个任务最长执行时间
                                }
                                i++;
                                if (i >= jb.fan)
                                {
                                        break;
                                }
                        }

                        // The selected job distributor initiates the job
                        // 指定的作业调度器初始化作业
                        dis = jb.dis;
                        total_job++;
                        if (jb.jb_type == 1)
                        {
                                hjob++;
                        }
                        else if (jb.jb_type == 2)
                        {
                                mjob++;
                        }

                        jb.type = 0; // 设置该作业状态为接收任务
                        lt.kill();
                        DS[dis].Initial_Job(jb, lt); // lt: a list of selected masters to execute task of the job 被选择去执行任务的masters列表

                        if (lt.Empty())
                        {
                                cout << "Wrong: fanout is 0!" << endl;
                                exit(0);
                        }
                        else
                        { // send a task to selected master from lt list 发送一个任务给lt表中被选中的master
                                jb.nowtime = runtime + net_delay;
                                xx = *ltm.Access(); // 访问位于ltm表头的任务执行时间并记录在变量xx中 访问第一个插入的结点
                                ltm.Remove();       // 移除第一个插入的结点（取决于curr指针）
                                jb.etim = xx;       // 任务执行时间
                                // cout<<jb.etim;
                                lt.SetToHead();   // 设置curr指针为表头
                                k = *lt.Access(); // 访问lt表表头的master id并记录在变量k中
                                jb.msid = k;
                                tt = MS[k].NextTime(); // 下一个事件的到达时间
                                MS[k].AddTimeList(jb); // send task to master k (group k) 发送作业job给master k 记录一个作业时间（在master表中）

                                if (tt > INF - epsilon) // master中没有以前的事件（即master中的事件为空），将事件（从调度器中接收任务）添加到时间列表
                                {
                                        AddMasterTime(k);
                                } // no previous event in the master, add the event (to receive task from distributor to timeng list)
                                else if (tt > MS[k].NextTime()) // 下一个到达的事件时间大于k master下一个事件时间时
                                {                               // some event in timnge list and add the new events in the list, sort the list in ascending order
                                                                // 时间表中有一些事件则添加新事件进表中，升序排序该表
                                        if (T_MS.Empty())
                                        {
                                                AddMasterTime(k);
                                        }
                                        else
                                        {
                                                T_MS.SetToHead();   // 设置cur指针为表头（T_MS表头部为时间最近的结点，数据内容为master id） 备注：设置当前位置为表头（双向链表）
                                                j = *T_MS.Access(); // j为时间最近的结点
                                                ii = 0;             // 用于判断是否在表中找到master结点
                                                if (j == k)
                                                {
                                                        // 若最早要执行的master和lt表中的一致
                                                        T_MS.Remove();
                                                        AddMasterTime(k);
                                                        ii++;
                                                }
                                                else
                                                {
                                                        while (T_MS.Fore())
                                                        {
                                                                // cur指针后移寻找，直到找到为止
                                                                j = *T_MS.Access();
                                                                if (j == k)
                                                                {
                                                                        T_MS.Remove();
                                                                        AddMasterTime(k);
                                                                        ii++;
                                                                        break;
                                                                }
                                                        }
                                                }
                                                if (ii == 0)
                                                {
                                                        // 表中没有master结点事件则为该结点新增事件
                                                        AddMasterTime(k);
                                                }
                                        } // end 3rd else
                                }

                                while (lt.Fore())
                                {
                                        // 对每一个任务进行回复（回复之前发送到master节点的任务）
                                        // repeat the previous task delivery to a master for each task
                                        k = *lt.Access();   // 访问master列表，获取第一个执行的master id
                                        xx = *ltm.Access(); // 访问任务执行时间列表，获取读取到的第一个任务执行时间
                                        jb.etim = xx;
                                        ltm.Remove();
                                        tt = MS[k].NextTime(); // 获取下一个事件执行时间
                                        jb.msid = k;
                                        MS[k].AddTimeList(jb); // 把该作业交予k号master处理，此时nexttime会更改为TM表的表头（最早的下一作业，即若新加入的job比表中所有job都早，则nexttime会改变，否则不改变）
                                        if (tt > INF - epsilon)
                                        {
                                                AddMasterTime(k);
                                        }
                                        else if (tt > MS[k].NextTime()) // event is indicated that the next job execution time
                                        {
                                                // 通过AddTimeList方法可能导致时间列表的变化和nexttime的更新，使得else if条件有可能成立，这取决于添加的新作业如何影响整个时间列表。
                                                // 如果tt大于当前master下一任务的执行时间，但没有超出最大阈值，这表示存在比当前任务执行时间更长的任务。
                                                if (T_MS.Empty())
                                                {
                                                        // 检查是否还有其他master任务需要处理。如果没有，直接为当前master添加新事件
                                                        AddMasterTime(k);
                                                }
                                                else
                                                {
                                                        // 如果还有其他任务，会遍历这些任务，检查是否有相同的master ID。如果找到，会从任务列表中移除这个任务，并为其添加事件，通过AddMasterTime(k)实现。
                                                        T_MS.SetToHead(); // 将cur指针指向头结点
                                                        j = *T_MS.Access();
                                                        ii = 0;
                                                        if (j == k)
                                                        {
                                                                T_MS.Remove();
                                                                AddMasterTime(k);
                                                                ii++;
                                                        }
                                                        else
                                                        {
                                                                while (T_MS.Fore())
                                                                {
                                                                        j = *T_MS.Access();
                                                                        if (j == k)
                                                                        {
                                                                                T_MS.Remove();
                                                                                AddMasterTime(k);
                                                                                ii++;
                                                                                break;
                                                                        }
                                                                }
                                                        }
                                                        if (ii == 0)
                                                        {
                                                                AddMasterTime(k);
                                                        }
                                                } // end  last else
                                        } // end else
                                }
                        } // end 1st else

                        if (infile.eof())
                        {
                                NJT = INF;
                        } // End of file, set next time to be infinit
                        else
                        {
                                infile >> NJT;
                        } // read the nest job arrive time from the file

                        break;
                        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                case (2): // Distributor Event
                          //  return code: 22 complete a job, and 0 otherwise
                        code = DS[key].Run_Dist(jw);
                        // 有作业被完成时执行本分支
                        if (code == 22)
                        { // complete a job, count the complete time
                                jb = jw.jb;
                                total_fin++;
                                tt = runtime - jb.stime; // 完成作业所需时间（从开始排队到执行完毕）
                                total_time += tt;
                                job_num++;
                                t_time += tt;
                                ttt = tt - jb.ltime; // 完成作业所需时间 - 最长任务执行时间 = 等待排队时间
                                w_time += ttt;
                                if (ttt <= 2 * net_delay + loc_delay + epsilon) // 计算零排队
                                {
                                        zerow++;
                                }
                                n = (int)(tt / 100);
                                if (n > MAX_COUNT - 1)
                                {
                                        n = MAX_COUNT - 1;
                                }
                                finish_time[n]++;
                                n = (int)(ttt / 10);
                                if (n > MAX_COUNT - 1)
                                {
                                        n = MAX_COUNT - 1;
                                }
                                wait_time[n]++;
                                // myfile << jb.ID << "," << jb.priority << "," << jb.jb_type << "," << jb.fan << "," << tt << "," << ttt << endl;

                                double execTime = tt;  // 执行时间
                                double waitTime = ttt > 0.0 ? ttt : 0.0; // 等待时间
                                if (jb.jb_type == 1)
                                { // 高优先级
                                        highPriorityExecTimes.push_back(execTime);
                                        highPriorityWaitTimes.push_back(waitTime);
                                }
                                else if (jb.jb_type == 2)
                                { // 中优先级
                                        midPriorityExecTimes.push_back(execTime);
                                        midPriorityWaitTimes.push_back(waitTime);
                                }
                                else
                                { // 低优先级
                                        lowPriorityExecTimes.push_back(execTime);
                                        lowPriorityWaitTimes.push_back(waitTime);
                                }

                                // 检查 total_fin 是否超过上次记录的值2000或更多
                                if (runtime - lastTime >= GAP)
                                {
                                        calculateAndPrintStatistics(highPriorityExecTimes, lowPriorityExecTimes, midPriorityExecTimes, highPriorityWaitTimes, lowPriorityWaitTimes, midPriorityWaitTimes, runtime, total_job, total_fin, "falconOutput/226/" + Nw + "/" + getFilename(filename) + ".csv", hjob, mjob); // 计算并输出统计数据

                                        // 更新记录的 total_fin 值
                                        lastTime = runtime;
                                }

                        } // end if(code==22)

                        tm = DS[key].NextTime();
                        if (tm < INF - epsilon)
                        {
                                AddDistTime(key);
                        } // add next event for Distributor
                        break;
                        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                // case (3): // Master Event
                //           //  return code: 20 send a task to a worker, and 0 otherwise
                //         code = MS[key].Run_Master(jb);
                //         if (code == 20)
                //         { // send a task to a worker
                //                 k = jb.wrk;
                //                 jb.nowtime = runtime + loc_delay;
                //                 jb.type = 0;
                //                 tt = WK[k].NextTime();
                //                 WK[k].AddTimeList(jb);
                //                 // update tor timing list
                //                 if (tt == INF)
                //                 {
                //                         AddWorkerTime(k);
                //                 } // new event is the only event
                //                 else if (tt > WK[k].NextTime())
                //                 {
                //                         nn = k / UN; // new event happens eariler than old event
                //                         if (T_WK[nn].Empty())
                //                         {
                //                                 AddWorkerTime(k);
                //                         } // should not happen
                //                         else
                //                         {
                //                                 T_WK[nn].SetToHead();
                //                                 j = *T_WK[nn].Access();
                //                                 ii = 0;
                //                                 if (j == k)
                //                                 {
                //                                         T_WK[nn].Remove();
                //                                         AddWorkerTime(k);
                //                                         ii++;
                //                                 }
                //                                 else
                //                                 {
                //                                         while (T_WK[nn].Fore())
                //                                         {
                //                                                 j = *T_WK[nn].Access();
                //                                                 if (j == k)
                //                                                 {
                //                                                         T_WK[nn].Remove();
                //                                                         AddWorkerTime(k);
                //                                                         ii++;
                //                                                         break;
                //                                                 }
                //                                         }
                //                                 }
                //                                 if (ii == 0)
                //                                 {
                //                                         AddWorkerTime(k);
                //                                 }
                //                         } // end else
                //                 } // end else if
                //         } // end if(code==20)
                //         tm = MS[key].NextTime();
                //         if (tm < INF - epsilon)
                //         {
                //                 AddMasterTime(key);
                //         } // add next event for the worker
                //         break;

                case (3): // Master Event
                        code = MS[key].Run_Master(jb); 
                        // 当 Run_Master 返回 21 时，表示当前调度采用了中优工人并且中优工人仍有空闲，
                        // 此时我们希望继续调度低优任务给中优工人，直到条件不满足。
                        // while (code == 21)
                        // {
                        //         // 发送任务给中优工人（jb.wrk 已设置为中优工人的编号）
                        //         k = jb.wrk;
                        //         jb.nowtime = runtime + loc_delay;
                        //         jb.type = 0;
                        //         tt = WK[k].NextTime(); // 记录第k号工人下一个需要执行的任务时间
                        //         WK[k].AddTimeList(jb); // 记录第k号工人需要执行的任务
                        //         if (tt == INF)
                        //         {
                        //                 AddWorkerTime(k);
                        //         }
                        //         else if (tt > WK[k].NextTime())
                        //         {
                        //                 nn = k / UN;
                        //                 if (T_WK[nn].Empty())
                        //                 {
                        //                         AddWorkerTime(k);
                        //                 }
                        //                 else
                        //                 {
                        //                         T_WK[nn].SetToHead();
                        //                         j = *T_WK[nn].Access();
                        //                         ii = 0;
                        //                         if (j == k)
                        //                         {
                        //                                 T_WK[nn].Remove();
                        //                                 AddWorkerTime(k);
                        //                                 ii++;
                        //                         }
                        //                         else
                        //                         {
                        //                                 while (T_WK[nn].Fore())
                        //                                 {
                        //                                         j = *T_WK[nn].Access();
                        //                                         if (j == k)
                        //                                         {
                        //                                                 T_WK[nn].Remove();
                        //                                                 AddWorkerTime(k);
                        //                                                 ii++;
                        //                                                 break;
                        //                                         }
                        //                                 }
                        //                         }
                        //                         if (ii == 0)
                        //                         {
                        //                                 AddWorkerTime(k);
                        //                         }
                        //                 }
                        //         }
                                
                        //         // 重新调用 Run_Master 继续调度
                        //         code = MS[key].Dynamic_sdl(jb, runtime); // 当动态调度结束时（即中优先级工人不足以分配时，程序返回20，然后接上下面的code==20判断条件
                                
                        // }
                        // 如果本次返回 20，则处理该任务（正常情况）
                        if (code == 20)
                        {
                                k = jb.wrk;
                                jb.nowtime = runtime + loc_delay;
                                jb.type = 0;
                                tt = WK[k].NextTime();
                                WK[k].AddTimeList(jb);
                                if (tt == INF)
                                {
                                        AddWorkerTime(k);
                                }
                                else if (tt > WK[k].NextTime())
                                {
                                        nn = k / UN;
                                        if (T_WK[nn].Empty())
                                        {
                                                AddWorkerTime(k);
                                        }
                                        else
                                        {
                                                T_WK[nn].SetToHead();
                                                j = *T_WK[nn].Access();
                                                ii = 0;
                                                if (j == k)
                                                {
                                                        T_WK[nn].Remove();
                                                        AddWorkerTime(k);
                                                        ii++;
                                                }
                                                else
                                                {
                                                        while (T_WK[nn].Fore())
                                                        {
                                                                j = *T_WK[nn].Access();
                                                                if (j == k)
                                                                {
                                                                        T_WK[nn].Remove();
                                                                        AddWorkerTime(k);
                                                                        ii++;
                                                                        break;
                                                                }
                                                        }
                                                }
                                                if (ii == 0)
                                                {
                                                        AddWorkerTime(k);
                                                }
                                        }
                                }
                        }
                        // cout << "Run_Master: " << cnt_master << "; Dynamic_sdl: " << cnt_dy << endl;
                        tm = MS[key].NextTime();
                        if (tm < INF - epsilon)
                        {
                                AddMasterTime(key);
                        }
                        break;

                        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                case (4): // worker event
                          // return code: 10 send a completed task to a distributor and a idle worker notice to its master
                        code = WK[key].Run_Worker(jb, jbb);

                        if (code == 10)
                        { // send a task complete message to its distributor
                                k = jb.dis;
                                jb.type = 0;
                                jb.nowtime = runtime + net_delay;
                                tt = DS[k].NextTime(); // record the orginal nexttime
                                DS[k].AddTimeList(jb);

                                // update distributor timing list
                                if (tt > INF - epsilon)
                                {
                                        AddDistTime(k);
                                } // new event is the only event
                                else if (tt > DS[k].NextTime())
                                { // new event happens eariler than old even
                                        if (T_DS.Empty())
                                        {
                                                AddDistTime(k);
                                        } // should not happen
                                        else
                                        {
                                                T_DS.SetToHead();
                                                j = *T_DS.Access();
                                                ii = 0;
                                                if (j == k)
                                                {
                                                        T_DS.Remove();
                                                        AddDistTime(k);
                                                        ii++;
                                                }
                                                else
                                                {
                                                        while (T_DS.Fore())
                                                        {
                                                                j = *T_DS.Access();
                                                                if (j == k)
                                                                {
                                                                        T_DS.Remove();
                                                                        AddDistTime(k);
                                                                        ii++;
                                                                        break;
                                                                }
                                                        }
                                                }
                                                if (ii == 0)
                                                {
                                                        AddDistTime(k);
                                                }
                                        } // end else
                                }

                                // send a idle notice to its master
                                kk = jbb.msid;
                                jbb.nowtime = runtime + loc_delay;
                                jbb.type = 1;
                                jbb.wrk = key;
                                tt = MS[kk].NextTime(); // record the MS orginal nexttime
                                MS[kk].AddTimeList(jbb);

                                // update master timing list
                                if (tt > INF - epsilon)
                                {
                                        AddMasterTime(kk);
                                } // new event is the only event
                                else if (tt > MS[kk].NextTime())
                                { // new event happens eariler than old even
                                        if (T_MS.Empty())
                                        {
                                                AddMasterTime(kk);
                                        } // should not happen
                                        else
                                        {
                                                T_MS.SetToHead();
                                                j = *T_MS.Access();
                                                ii = 0;
                                                if (j == kk)
                                                {
                                                        T_MS.Remove();
                                                        AddMasterTime(kk);
                                                        ii++;
                                                }
                                                else
                                                {
                                                        while (T_MS.Fore())
                                                        {
                                                                j = *T_MS.Access();
                                                                if (j == kk)
                                                                {
                                                                        T_MS.Remove();
                                                                        AddMasterTime(kk);
                                                                        ii++;
                                                                        break;
                                                                }
                                                        }
                                                }
                                                if (ii == 0)
                                                {
                                                        AddMasterTime(kk);
                                                }
                                        } // end else
                                }

                        } // end if(code==10 ||

                        tm = WK[key].NextTime();
                        if (tm < INF - epsilon) // 只要任务到达时间不为无穷大即可
                        {
                                AddWorkerTime(key);
                        } // add next event for spine
                        break;
                        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                case (5): // calculate the load percentage, every 1000 s
                        ms_idle = 0;
                        for (i = 0; i < NM; i++)
                        {
                                ms_cnt[i] = 0;
                        }
                        for (i = 0; i < NW; i++)
                        {
                                total_cnt += 1.0;
                                cnt_cnt += 1.0;
                                if (WK[i].IsActive())
                                {
                                        total_act += 1.0;
                                        cnt_act += 1.0;
                                }
                                else
                                {
                                        ii = i / MNW;
                                        ms_cnt[ii]++;
                                }
                        }
                        for (i = 0; i < NM; i++)
                        {
                                if (ms_cnt[i])
                                {
                                        ms_idle++;
                                }
                        }
                        cntms += NM;
                        idms += ms_idle;
                        // cout<<" Idle MS: "<<ms_idle<<" time: "<<runtime<<" idle ratio: "<<idms/cntms<<endl;
                        RTM += 1000;
                        break;
                        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                } // end switch

                now_time = runtime;
                run = 5;
                runtime = RTM; // initial set up event for load calculation
                // find the nearnest event for next job arrival, distributor, master or worker
                if (runtime > NJT)
                {
                        runtime = NJT;
                        run = 1;
                } // if true set to next job arrival time
                if (!T_DS.Empty())
                { // if true, set to next distributr event
                        T_DS.SetToHead();
                        key = *T_DS.Access();
                        if (runtime > DS[key].NextTime())
                        {
                                runtime = DS[key].NextTime();
                                run = 2;
                        }
                }

                if (!T_MS.Empty())
                { // if true, set to next master event
                        T_MS.SetToHead();
                        kk = *T_MS.Access();
                        if (runtime > MS[kk].NextTime())
                        {
                                runtime = MS[kk].NextTime();
                                run = 3;
                                key = kk;
                        }
                }

                for (i = 0; i < NL; i++)
                { // set to next worker event for a worker
                        if (!T_WK[i].Empty())
                        {
                                T_WK[i].SetToHead();
                                kk = *T_WK[i].Access();
                                if (runtime > WK[kk].NextTime())
                                {
                                        runtime = WK[kk].NextTime();
                                        run = 4;
                                        key = kk;
                                }
                        }
                }

                // find the correpsonding ID for distributor, kaster or worker
                if (run == 2)
                {
                        T_DS.SetToHead();
                        T_DS.Remove();
                }
                else if (run == 3)
                {
                        T_MS.SetToHead();
                        T_MS.Remove();
                }
                else if (run == 4)
                {
                        nn = key / UN;
                        T_WK[nn].SetToHead();
                        T_WK[nn].Remove();
                }

                if (now_time > runtime)
                {
                        cout << " wrong: now time " << now_time << " runtime: " << runtime << " code: " << run << " Key: " << key << endl;
                        break;
                }

                jj++; // print out statistic results periodically
                if (jj % 900000 == 0 && job_num != 0)
                {
                        cout << endl
                             << "runtime: " << runtime << "  "
                             << " Total jobs: " << total_job << endl;
                        cout << " Total completed jobs: " << total_fin << endl;
                        cout << " Average job complete time: " << total_time / total_fin << endl;
                        cout << " waiting time: " << w_time / total_fin << endl;
                        cout << "Period job #: " << job_num << " Period average complete time: " << t_time / job_num << endl;
                        cout << " Zero wait ratio: " << zerow * 1.0 / total_fin << " zero wait #: " << zerow << endl
                             << endl;
                        cout << "MS idle ratio: " << idms / cntms << endl;

                        // MS[0].Show_Queue();

                        n99 = n999 = 0;
                        temp_sum = temp_z = 0;
                        w99 = w999 = 0;
                        for (i = 0; i < MAX_COUNT; i++)
                        {
                                if (finish_time[i] != 0)
                                {
                                        temp_sum += finish_time[i];
                                        if (temp_sum * 1.0 / total_fin >= 0.99 && n99 == 0)
                                        {
                                                n99 = i;
                                        }
                                        if (temp_sum * 1.0 / total_fin >= 0.999 && n999 == 0)
                                        {
                                                n999 = i;
                                        }
                                }
                                if (wait_time[i] != 0)
                                {
                                        temp_z += wait_time[i];
                                        if (temp_z * 1.0 / total_fin >= 0.99 && w99 == 0)
                                        {
                                                w99 = i;
                                        }
                                        if (temp_z * 1.0 / total_fin >= 0.999 && w999 == 0)
                                        {
                                                w999 = i;
                                        }
                                }
                                // if(w999==0) { w999=5000;}
                        }
                        // calculateAndPrintStatistics(highPriorityExecTimes, lowPriorityExecTimes, midPriorityExecTimes, highPriorityWaitTimes, lowPriorityWaitTimes, midPriorityWaitTimes, runtime, total_job, total_fin, "falconOutput/" + HML + "/" + getFilename(filename) + ".csv", hjob, mjob); // 计算并输出统计数据
                        cout << " 99th percentile of job complete time: " << n99 * 10 << " and 999th: " << n999 * 10 << endl;
                        cout << " 99th percentile of job wait time: " << w99 << " and 999th: " << w999 << endl;
                        qload_t = total_act / total_cnt;
                        qload = cnt_act / cnt_cnt;
                        avg_load.push_back(qload);
                        cout << "queue load percentage: " << qload_t << " load in this period: " << qload << endl;
                        double avg_qload = compute_avg(avg_load);
                        cout << " average load: " << avg_qload;
                        double median_qload = compute_median(avg_load);
                        cout << " median load: " << median_qload << endl;
                        cout << "&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&" << endl;
                        t_time = 0;
                        job_num = 0;
                        cnt_act = 0;
                        cnt_cnt = 0;
                }
        } // end while

        n99 = n999 = w99 = w999 = 0;
        temp_sum = temp_z = 0;
        for (i = 0; i < MAX_COUNT; i++)
        {
                if (finish_time[i] != 0)
                {
                        temp_sum += finish_time[i];
                        if (temp_sum / total_fin >= 0.99 && n99 == 0)
                        {
                                n99 = i;
                        }
                        if (temp_sum / total_fin >= 0.999 && n999 == 0)
                        {
                                n999 = i;
                        }
                }
                if (wait_time[i] != 0)
                {
                        temp_z += wait_time[i];
                        if (temp_z / total_fin >= 0.99 && w99 == 0)
                        {
                                w99 = i;
                        }
                        if (temp_z / total_fin >= 0.999 && w999 == 0)
                        {
                                w999 = i;
                        }
                }
        }
        // print out the final statitical results
        cout << endl
             << "Falcon-A Scheduler" << endl
             << " filename: " << filename << endl
             << " The total number of finished jobs: " << total_fin << ", high: " << highPriorityExecTimes.size() << ", median: " << midPriorityExecTimes.size() << ", low: " << lowPriorityExecTimes.size() << endl;
        cout << " Average job complete time: " << total_time / total_fin << " zero wait ratio: " << zerow * 1.0 / total_fin << endl;
        cout << " queue load percentage: " << total_act / total_cnt << " load in last period: " << cnt_act / cnt_cnt << endl;
        cout << " 99th percentile of job complete time: " << n99 * 10 << " and 999th: " << n999 * 10 << endl;
        cout << " 99th percentile of wait time: " << w99 << " and 999th: " << w999 << endl;
        calculateAndPrintStatistics(highPriorityExecTimes, lowPriorityExecTimes, midPriorityExecTimes, highPriorityWaitTimes, lowPriorityWaitTimes, midPriorityWaitTimes, runtime, total_job, total_fin, "falconOutput/226/" + Nw + "/" + getFilename(filename) + ".csv", hjob, mjob); // 计算并输出统计数据
        std::cout << std::endl;

        for (const auto &temp : avg_load)
        {
                cout << temp << " ";
        }
        cout << endl;
        double avg_qload = compute_avg(avg_load);
        cout << " average load: " << avg_qload;
        // myfile << "average load: " << avg_qload;
        std::cout << std::endl;
        double median_qload = compute_median(avg_load);
        cout << " median load: " << median_qload;
        // myfile << "median load: " << median_qload;
        std::cout << std::endl;
        cout << "Falcon-A Nc = " << NW << endl;
        double zeroWait = zerow * 1.0 / total_fin;
        recordCommonInfo("/Users/aureate7/Code/Falcon/output/falconOutput/226/" + Nw + "/Record.csv", avg_qload, median_qload, zeroWait);

        // cout << "SAFE EXIT REACHED" << endl;
 
        return 0;
        // exit(0);
}
