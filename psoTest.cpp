#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <random>
#include <algorithm>
#include <chrono>

enum JobType { LOW = 0, MEDIUM = 2, HIGH = 1 };

// 定义作业结构体
struct job {
    int ID;
    double fitness;
    double nowtime, stime, waittime, etim;
    int fan;
    JobType jb_type; // 0: low priority, 1: high priority, 2: median priority
    int wrk;
};

// 定义粒子结构
struct Particle {
    std::vector<int> position;     // 任务的排列顺序
    std::vector<int> velocity;     // 速度
    double fitness;                // 适应度
    std::vector<int> bestPosition; // 个人最佳位置
    double bestFitness;            // 个人最佳适应度
};

// 计算任务适应度的函数
double calculateFitness(const job &jb) {
    double waitWeight = 0.4;
    double execWeight = 0.4;
    double fanoutWeight = 0.2;

    double waitTime = jb.waittime;
    double execTime = jb.etim;
    int fanout = jb.fan;

    execTime = execTime > 0 ? execTime : 1.0;
    fanout = fanout > 0 ? fanout : 1;

    double waitScore = waitTime > 0 ? std::pow(waitTime, 1.2) : 0;
    double execScore = 1.0 / execTime;
    double fanoutScore = 1.0 / fanout;

    return (waitWeight * waitScore) + (execWeight * execScore) + (fanoutWeight * fanoutScore);
}

// 计算粒子适应度的函数
double calculateParticleFitness(const std::vector<job> &jobs, const std::vector<int> &position) {
    double fitness = 0.0;
    for (int i : position) {
        fitness += calculateFitness(jobs[i]);
    }
    return fitness;
}

// PSO 优化队列中任务的函数
void optimizeQueuePSO(std::vector<job> &jobs) {
    int numParticles = 10;
    int maxIterations = 100;
    double w = 0.5;
    double c1 = 1.5;
    double c2 = 1.0;
    
    std::vector<Particle> particles(numParticles);
    std::vector<int> globalBestPosition;
    double globalBestFitness = std::numeric_limits<double>::max();

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0, 1);
    std::uniform_int_distribution<> intDis(0, jobs.size() - 1);

    // 初始化粒子
    for (int i = 0; i < numParticles; ++i) {
        particles[i].position.resize(jobs.size());
        particles[i].velocity.resize(jobs.size());
        for (int j = 0; j < jobs.size(); ++j) {
            particles[i].position[j] = j;
            particles[i].velocity[j] = intDis(gen);
        }
        std::shuffle(particles[i].position.begin(), particles[i].position.end(), gen);
        particles[i].fitness = calculateParticleFitness(jobs, particles[i].position);
        particles[i].bestPosition = particles[i].position;
        particles[i].bestFitness = particles[i].fitness;
        if (particles[i].fitness < globalBestFitness) {
            globalBestFitness = particles[i].fitness;
            globalBestPosition = particles[i].position;
        }
    }

    // PSO 迭代
    for (int iter = 0; iter < maxIterations; ++iter) {
        for (int i = 0; i < numParticles; ++i) {
            for (int j = 0; j < jobs.size(); ++j) {
                double r1 = dis(gen);
                double r2 = dis(gen);
                particles[i].velocity[j] = w * particles[i].velocity[j] + c1 * r1 * (particles[i].bestPosition[j] - particles[i].position[j]) + c2 * r2 * (globalBestPosition[j] - particles[i].position[j]);
                particles[i].position[j] += particles[i].velocity[j];
                if (particles[i].position[j] < 0) particles[i].position[j] = 0;
                if (particles[i].position[j] >= jobs.size()) particles[i].position[j] = jobs.size() - 1;
            }
            particles[i].fitness = calculateParticleFitness(jobs, particles[i].position);
            if (particles[i].fitness < particles[i].bestFitness) {
                particles[i].bestFitness = particles[i].fitness;
                particles[i].bestPosition = particles[i].position;
            }
            if (particles[i].fitness < globalBestFitness) {
                globalBestFitness = particles[i].fitness;
                globalBestPosition = particles[i].position;
            }
        }
    }

    // 更新队列中的任务顺序
    std::vector<job> optimizedJobs(jobs.size());
    for (int i = 0; i < jobs.size(); ++i) {
        optimizedJobs[i] = jobs[globalBestPosition[i]];
    }
    jobs = optimizedJobs;
}

// 随机生成作业数据
std::vector<job> generateRandomJobs(int numJobs) {
    std::vector<job> jobs(numJobs);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> disTime(0, 100);
    std::uniform_int_distribution<> disType(0, 2);
    std::uniform_real_distribution<> disExec(1, 1000);
    std::uniform_int_distribution<> disFanout(1, 30);

    for (int i = 0; i < numJobs; ++i) {
        jobs[i].ID = i;
        jobs[i].nowtime = disTime(gen);
        jobs[i].stime = disTime(gen);
        jobs[i].waittime = disTime(gen);
        jobs[i].etim = disExec(gen);
        jobs[i].fan = disFanout(gen);
        jobs[i].jb_type = static_cast<JobType>(disType(gen));
        jobs[i].fitness = 0;
    }
    return jobs;
}

// 打印作业队列
void printJobs(const std::vector<job>& jobs) {
    for (const auto& jb : jobs) {
        std::cout << "Job ID: " << jb.ID << ", Fitness: " << jb.fitness << ", Type: " << jb.jb_type << "\n";
    }
}

int main() {
    int numJobs = 10; // 随机生成10个作业
    std::vector<job> jobs = generateRandomJobs(numJobs);

    std::cout << "Before Optimization:\n";
    printJobs(jobs);

    optimizeQueuePSO(jobs);

    std::cout << "\nAfter Optimization:\n";
    printJobs(jobs);

    return 0;
}
