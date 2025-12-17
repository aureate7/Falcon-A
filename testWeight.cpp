#include <iostream>
#include <stdexcept>
#include <fstream>
#include "job.h"
using namespace std;

// 测试函数
void testRemoveBestTask() {
    // 创建一个 List 对象来存储 job 类型的任务
    List<job> jobList;
    jobList;
     // infile.open("path/input_file_name"); // input trace file path and name;
        string Nw = "Nw100";
        string HML = "433";
        // string filename = "/Users/aureate7/Documents/Data/Falcon/traces/normal_same_trace_latest/new2/google/google_Ng100/google_Ng100_lambda0.12F100.txt"; // 修改traces数据集类型时记得修改短作业截止时间
        string filename = "/Users/aureate7/Documents/Data/Falcon/traces/normal_same_trace_latest/google/" + HML + "/google_lambda0.15F35.32.txt";
        // new2: 4:3:3   |  new3: 2:3:5
        // filename = "/Volumes/FORWORK/traces/re1/1010/yahoo/yahoo_lambda0.05F100_1.txt";
        ifstream infile;
        int runtime,xx,i;
        job jb;
        infile.open(filename, ios::in);

 // read the first job arrival time from the input file
        infile >> runtime; // 第一次读取 任务到达时间arrival time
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
                                       while (!infile.eof())
                        {
                                infile >> xx; // 第四次读取 单个任务执行时间 individual task execution time  至此一行数据读取完毕
                                // ltm.EnQueue(xx);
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



    
    jobList.InsertWithWFQ(job1);
    jobList.InsertWithWFQ(job2);
    jobList.InsertWithWFQ(job3);

    // 使用 RemoveBestTask 函数删除权重最小的任务（按权重升序排列）
    job bestTask = jobList.RemoveBestTask();
    
    // 打印删除的任务的 ID 以确认删除的是正确的任务
    std::cout << "Best task removed: ID = " << bestTask.ID << ", Weight = " << jobList.calculateWeight(bestTask) << std::endl;
}

// 主函数
int main() {
    testRemoveBestTask();
    return 0;
}