///////////////////////////////////Falcon simulation code/////////////
//////////////////////////////////Defintion head file////////////////
//////////////////////////////////Setup parameters defined//////////

#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <iostream>
#include "List.cpp"
#include <string.h>
#include <assert.h>

using namespace std;

// system parameters         系统参数
// 注：若要调整主结点工人数量MNW，则必须要随之调整主结点数量NM，使其满足 「 MNW * NM === NW 」
#define ND 10                // Number of job distributers (schedulers)                                             作业调度器数
#define NW 19000              // Number of workers (total number of workers in the cluster)                          工人数量（在一个簇中所有的工人数量
#define NM 30                // Number of masters (i.e., the total number of groups/masters in the cluster)         master的数量（在一个簇中所有的master/group的数量）
#define MNW 100              // number of workers per group/master                           每个主节点master的工人数量(Group size)
#define short_cutoff 90.5811 // the short job cutoff time (in seconds)                       短作业截止时间 Yahoo(90.5811s) Cloudera(272.783s) Google(1129.532s)
#define DNUM 2               // number of workers in a group reservered for short jobs only    每个组（master）仅为短作业而�?�留的工人数量（预留工人池）
#define MNUM (0.48 * MNW)  // 中优先级工人的计算方法：中优先级工人池预期占比 = 中优先级工人占比 * 每个master的工人总数 设置中优先级工人占比总数为18% 预留工人为2% 低优先级工人占比80%
#define FQW 100000           // fair queue weight (strick priority queuing with infinite FQW)  加权�?平队列（具有无穷大的�?平队列权重FQW的严格优先级队列�?
// #define FQW 20


// propagation delay in seconds  传播延迟（单位：秒）
#define net_delay 0.0005 // network propagation time between a distributer and a master or a worker (second)     调度器和主节点master或工人之�?
#define loc_delay 0.0005 // network propagation time between a master and  a worker  (second)                    主节点和工人之间

/// the following two parameters are simulation parameters    以下两个参数为仿真参数
#define NL 100           // number of timing lists for workers (used to speed up simulation, not defined in the paper)     工人时间表的数量
#define UN NW / NL       // number of workers per timing list, (used to speed up simulation, not defined in the paper)     每张时间表的工人数量
#define epsilon 10E-8    // infinity small number   无穷小数
#define INF 2000000000   // infinity big number     无穷大数
#define endtime 10000000 // max simulation time     最大仿真时间

/************global parameters ******/
long jnumber; // total number of jobs arrived       已到达的总作业数

/****************************************************************
define struct of job  (a task is also uses the same struct)
ID: job ID;                         fan: job fanout (number of tasks in a job)
etim: job executing time;           deadline: job deadline
ltime: longest execution time of tasks in a job
nowtime: current time;              stime: job start time;
dis: ID of distributor handling the job;    wrk: worker ID
msid: master ID for handing the job;
type: job status type (used in a master or worker);   jb_type: short or long or median job;
priority: the priority of every job
******************************************************************/
struct job
{
  int ID;
  int fan;
  double etim;
  double ltime;
  double deadline;
  double nowtime;
  double stime;
  int dis;
  int wrk;
  int msid;
  int type;  // 作业状态类型 0:调度任务==接收任务 1:完成任务==任务已完成
  int jb_type;
  int priority;
  double fitness; // 适应度
};

/*****************************************************************
record job jb, wk: list of worker executing/probing workers (some parameters may not be used )
type:  1 executing job
nump: number of tasks, nume: number of executing workers, numc: number of completed workers
*****************************************************************/
struct jobworker
{
  job jb;
  List<int> plst;
  List<double> let;
  int numt;  // number of tasks
  int nume;  // number of executing workers
  int numc;  // number of completed workers
};

/****************************************************
Random double number generator Function between 0 and 1.
***************************************************/
double get_random()
{
  unsigned int xx;
  double y;

  y = (double)rand() / (double)RAND_MAX;
  if (y == 1.0)
  {
    y -= epsilon;
  }

  return y;
}

/*****************************************
A function to print job information
*******************************************/
void print_job(job j)
{
  cout << " Job ID: " << j.ID << " Fan: " << j.fan << " Eexcution time: " << j.etim << " deadline: " << j.deadline << " worker: "
       << " Longest task time: " << j.ltime << j.wrk << endl;
  cout << "Nowtime: " << j.nowtime << " start time: " << j.stime << " distributor: " << j.dis << " Master ID: " << j.msid << " type: " << j.type << " priority: " 
       << j.priority << " jb_type: " << j.jb_type << " fitness: " << j.fitness << endl;
}

/*****************************************
A function to print jobworker information
*******************************************/
void print_jobworker(jobworker xk)
{
  print_job(xk.jb);
  cout << " numt:" << xk.numt << " executing: " << xk.nume << " complete " << xk.numc << " List: " << endl;
  if (!xk.plst.Empty())
  {
    xk.plst.SetToHead();
    cout << *xk.plst.Access() << " ";
    while (xk.plst.Fore())
    {
      cout << *xk.plst.Access() << " ";
    }
  }
  cout << endl;
}

// 假�?? DType (job) 有一�?方法 toString() 返回信息字�?�串
template <class DType>
void printJobQueue(List<DType>& queue, const std::string& queueName) {
  int count = 0;
    std::cout << "队列 " << queueName << " 的内容：" << std::endl;
    if (queue.Empty()) {
        std::cout << "  (空)" << std::endl;
    } else {
        queue.SetToHead();  // 设置到队列头�?
        do {
            job item = *queue.Access();  // 访问当前元素
            if (count++>10)
            {
              break;
            }
            
            print_job(item);
        } while (queue.Fore());  // 移动到下一�?元素
    }
}