// This is falcon statistics generator
#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>
#include <limits>
#include <map>
#include <numeric> // 包含 std::accumulate
#include <cmath>   // 包含 std::isnan
using namespace std;

template <typename T>
T compute_avg(vector<T> &iss)
{
    T sum = accumulate(iss.begin(), iss.end(), T());

    T average = sum / iss.size();

    return average;
}

template <typename T>
T compute_median(vector<T> &iss)
{
    if (iss.empty())
    {
        return T();
    }

    vector<T> numbers = iss;

    sort(numbers.begin(), numbers.end());

    T median;
    size_t size = numbers.size();

    if (size % 2 == 0)
    {
        median = (numbers[size / 2 - 1] + numbers[size / 2]) / 2;
    }
    else
    {
        median = numbers[size / 2];
    }

    return median;
}

template <typename T>
void Map_insert(map<T, T> &Maps, T v1, T v2)
{
    Maps.insert(pair<T, T>(v1, v2));
}

double calculatePercentile(std::vector<double> &times, double percentile)
{
    if (times.empty())
        return 0.0;
    std::sort(times.begin(), times.end());
    size_t index = static_cast<size_t>(percentile * times.size());
    if (index >= times.size())
        index = times.size() - 1;
    return times[index];
}

void printHighPriorityWaitTimes(const std::vector<double>& highPriorityWaitTimes) {
    std::cout << "High Priority Wait Times:" << std::endl;
    for (size_t i = 0; i < highPriorityWaitTimes.size(); ++i) {
        std::cout << std::fixed << std::setprecision(2)
                  << "[" << i << "] = " << highPriorityWaitTimes[i] << std::endl;
                  std::cout << "vector addr: " << &highPriorityWaitTimes << std::endl;
                    std::cout << "data addr: " << &highPriorityWaitTimes[0] << std::endl;
    }
}

void calculateAndPrintStatistics(std::vector<double> highPriorityExecTimes, std::vector<double> lowPriorityExecTimes, std::vector<double> midPriorityExecTimes, std::vector<double> highPriorityWaitTimes, std::vector<double> lowPriorityWaitTimes, std::vector<double> midPriorityWaitTimes, double now, int arr_job, int total_fin, string fname, int hjob, int mjob)
{
    double avgHighExecTime = std::accumulate(highPriorityExecTimes.begin(), highPriorityExecTimes.end(), 0.0) / highPriorityExecTimes.size();
    double p50HighExecTime = calculatePercentile(highPriorityExecTimes, 0.5);
    double p90HighExecTime = calculatePercentile(highPriorityExecTimes, 0.9);
    double p99HighExecTime = calculatePercentile(highPriorityExecTimes, 0.99);
    double p999HighExecTime = calculatePercentile(highPriorityExecTimes, 0.999);
    double avgHighWaitTime = std::accumulate(highPriorityWaitTimes.begin(), highPriorityWaitTimes.end(), 0.0) / highPriorityWaitTimes.size();
    double p50HighWaitTime = calculatePercentile(highPriorityWaitTimes, 0.5);
    double p90HighWaitTime = calculatePercentile(highPriorityWaitTimes, 0.9);
    double p99HighWaitTime = calculatePercentile(highPriorityWaitTimes, 0.99);
    double p999HighWaitTime = calculatePercentile(highPriorityWaitTimes, 0.999);

    double avgLowExecTime = std::accumulate(lowPriorityExecTimes.begin(), lowPriorityExecTimes.end(), 0.0) / lowPriorityExecTimes.size();
    double p50LowExecTime = calculatePercentile(lowPriorityExecTimes, 0.5);
    double p90LowExecTime = calculatePercentile(lowPriorityExecTimes, 0.9);
    double p99LowExecTime = calculatePercentile(lowPriorityExecTimes, 0.99);
    double p999LowExecTime = calculatePercentile(lowPriorityExecTimes, 0.999);
    double avgLowWaitTime = std::accumulate(lowPriorityWaitTimes.begin(), lowPriorityWaitTimes.end(), 0.0) / lowPriorityWaitTimes.size();
    double p50LowWaitTime = calculatePercentile(lowPriorityWaitTimes, 0.5);
    double p90LowWaitTime = calculatePercentile(lowPriorityWaitTimes, 0.9);
    double p99LowWaitTime = calculatePercentile(lowPriorityWaitTimes, 0.99);
    double p999LowWaitTime = calculatePercentile(lowPriorityWaitTimes, 0.999);

    double avgMidExecTime = std::accumulate(midPriorityExecTimes.begin(), midPriorityExecTimes.end(), 0.0) / midPriorityExecTimes.size();
    double p50MidExecTime = calculatePercentile(midPriorityExecTimes, 0.5);
    double p90MidExecTime = calculatePercentile(midPriorityExecTimes, 0.9);
    double p99MidExecTime = calculatePercentile(midPriorityExecTimes, 0.99);
    double p999MidExecTime = calculatePercentile(midPriorityExecTimes, 0.999);
    double avgMidWaitTime = std::accumulate(midPriorityWaitTimes.begin(), midPriorityWaitTimes.end(), 0.0) / midPriorityWaitTimes.size();
    double p50MidWaitTime = calculatePercentile(midPriorityWaitTimes, 0.5);
    double p90MidWaitTime = calculatePercentile(midPriorityWaitTimes, 0.9);
    double p99MidWaitTime = calculatePercentile(midPriorityWaitTimes, 0.99);
    double p999MidWaitTime = calculatePercentile(midPriorityWaitTimes, 0.999);

    std::cout << "&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&" << endl;
    std::cout << "High Priority Average Execution Time: " << avgHighExecTime << std::endl;
    std::cout << "High Priority 50% Execution Time: " << p50HighExecTime << std::endl;
    std::cout << "High Priority 90% Execution Time: " << p90HighExecTime << std::endl;
    std::cout << "High Priority 99% Execution Time: " << p99HighExecTime << std::endl;
    std::cout << "High Priority 99.9% Execution Time: " << p999HighExecTime << std::endl;
    std::cout << "High Priority Average Wait Time: " << avgHighWaitTime << std::endl;
    std::cout << "High Priority 50% Wait Time: " << p50HighWaitTime << std::endl;
    std::cout << "High Priority 90% Wait Time: " << p90HighWaitTime << std::endl;
    std::cout << "High Priority 99% Wait Time: " << p99HighWaitTime << std::endl;
    std::cout << "High Priority 99.9% Wait Time: " << p999HighWaitTime << std::endl;

    std::cout << "Mid Priority Average Execution Time: " << avgMidExecTime << std::endl;
    std::cout << "Mid Priority 50% Execution Time: " << p50MidExecTime << std::endl;
    std::cout << "Mid Priority 90% Execution Time: " << p90MidExecTime << std::endl;
    std::cout << "Mid Priority 99% Execution Time: " << p99MidExecTime << std::endl;
    std::cout << "Mid Priority 99.9% Execution Time: " << p999MidExecTime << std::endl;
    std::cout << "Mid Priority Average Wait Time: " << avgMidWaitTime << std::endl;
    std::cout << "Mid Priority 50% Wait Time: " << p50MidWaitTime << std::endl;
    std::cout << "Mid Priority 90% Wait Time: " << p90MidWaitTime << std::endl;
    std::cout << "Mid Priority 99% Wait Time: " << p99MidWaitTime << std::endl;
    std::cout << "Mid Priority 99.9% Wait Time: " << p999MidWaitTime << std::endl;

    std::cout << "Low Priority Average Execution Time: " << avgLowExecTime << std::endl;
    std::cout << "Low Priority 50% Execution Time: " << p50LowExecTime << std::endl;
    std::cout << "Low Priority 90% Execution Time: " << p90LowExecTime << std::endl;
    std::cout << "Low Priority 99% Execution Time: " << p99LowExecTime << std::endl;
    std::cout << "Low Priority 99.9% Execution Time: " << p999LowExecTime << std::endl;
    std::cout << "Low Priority Average Wait Time: " << avgLowWaitTime << std::endl;
    std::cout << "Low Priority 50% Wait Time: " << p50LowWaitTime << std::endl;
    std::cout << "Low Priority 90% Wait Time: " << p90LowWaitTime << std::endl;
    std::cout << "Low Priority 99% Wait Time: " << p99LowWaitTime << std::endl;
    std::cout << "Low Priority 99.9% Wait Time: " << p999LowWaitTime << std::endl;

    // printHighPriorityWaitTimes(highPriorityWaitTimes);

    std::cout << "&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&" << endl;
    

    bool writeHeader = false;

    // 检查文件是否存在和是否为空
    std::ifstream inFile(fname);
    if (!inFile.good())
    {
        writeHeader = true;
    }
    else
    {
        inFile.seekg(0, std::ios::end);
        if (inFile.tellg() == 0)
        {
            writeHeader = true;
        }
    }
    inFile.close();
    // 打开CSV文件写入数据
    std::ofstream outFile(fname, std::ios_base::app); // 追加模式
    if (outFile.is_open())
    {

        if (writeHeader)
        {
            // 写入表头
            outFile << "now,arr_job,total_fin,high_arr,high_fin,mid_arr,mid_fin,"
            << "high_avg_completed,high_50th_completed,high_90th_completed,high_99th_completed,high_999th_completed,high_avg_wait,high_50th_wait,high_90th_wait,high_99th_wait,high_999th_wait,"
            << "median_avg_completed,median_50th_completed,median_90th_completed,median_99th_completed,median_999th_completed,median_avg_wait,median_50th_wait,median_90th_wait,median_99th_wait,median_999th_wait,"
            << "low_avg_completed,low_50th_completed,low_90th_completed,low_99th_completed,low_999th_completed,low_avg_wait,low_50th_wait,low_90th_wait,low_99th_wait,low_999th_wait,valid\n"

            << "0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1\n"; // 写入初始数据
        }

        // 写入数据
        outFile << now << "," << arr_job << "," << total_fin << "," << hjob << ","<< highPriorityExecTimes.size() << "," << mjob << "," << midPriorityExecTimes.size() << ","
                << avgHighExecTime << "," << p50HighExecTime << "," << p90HighExecTime << "," << p99HighExecTime << "," << p999HighExecTime << ","
                << avgHighWaitTime << "," << p50HighWaitTime << "," << p90HighWaitTime << "," << p99HighWaitTime << "," << p999HighWaitTime << ","
                << avgMidExecTime << "," << p50MidExecTime << "," << p90MidExecTime << "," << p99MidExecTime << "," << p999MidExecTime << ","
                << avgMidWaitTime << "," << p50MidWaitTime << "," << p90MidWaitTime << "," << p99MidWaitTime << "," << p999MidWaitTime << "," 
                << avgLowExecTime << "," << p50LowExecTime << "," << p90LowExecTime << "," << p99LowExecTime << "," << p999LowExecTime << ","
                << avgLowWaitTime << "," << p50LowWaitTime << "," << p90LowWaitTime << "," << p99LowWaitTime << "," << p999LowWaitTime << "," << "1" <<"\n";
        // 最后的1是数据有效位，用于剔除坏点，默认为1（有效）
        outFile.close();
    }
    else
    {
        std::cerr << "Unable to open file for writing\n";
    }
}

// 记录零排队等信息
void recordCommonInfo(string fileName, double avg, double mid, double zerow){
    bool writeHeader = false;

    // 检查文件是否存在和是否为空
    std::ifstream inFile(fileName);
    if (!inFile.good())
    {
        writeHeader = true;
    }
    else
    {
        inFile.seekg(0, std::ios::end);
        if (inFile.tellg() == 0)
        {
            writeHeader = true;
        }
    }
    inFile.close();
    // 打开CSV文件写入数据
    std::ofstream outFile(fileName, std::ios_base::app); // 追加模式
    if (outFile.is_open())
    {

        if (writeHeader)
        {
            // 写入表头
            outFile << "avg_load,mid_load,zerow,valid\n";
        }

        // 写入数据
        outFile << avg << "," << mid << "," << zerow << "," << "0" << endl;
        // 最后的1是数据有效位，用于剔除坏点，默认为1（有效）
        outFile.close();
    }
    else
    {
        std::cerr << "Unable to open file for writing\n";
    }
}

