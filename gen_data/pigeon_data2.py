import random
import numpy as np
import pandas as pd
from tqdm import tqdm, trange

from create_data import save_to_text_file


def generate_priority(size, high_ratio=0.5, medium_ratio=0.25, low_ratio=0.25):
    """
    生成遵循特定分布的优先级数据
    :param size: 总任务数量
    :param high_ratio: 高优先级任务比例
    :param medium_ratio: 中优先级任务比例
    :param low_ratio: 低优先级任务比例
    :return: 优先级列表
    """
    high_size = int(size * high_ratio)
    medium_size = int(size * medium_ratio)
    low_size = size - high_size - medium_size

    # 高优先级任务，正态分布
    high_priorities = np.random.normal(loc=9, scale=0.5, size=high_size)
    high_priorities = np.clip(high_priorities, 8, 10)

    # 中优先级任务，均匀分布
    medium_priorities = np.random.uniform(low=5, high=7, size=medium_size)

    # 低优先级任务，指数分布
    low_priorities = np.random.exponential(scale=2, size=low_size)
    low_priorities = np.clip(low_priorities, 1, 4)

    # 合并并打乱优先级
    all_priorities = np.concatenate([high_priorities, medium_priorities, low_priorities])
    np.random.shuffle(all_priorities)

    # 四舍五入并转换为整数
    all_priorities_rounded = np.round(all_priorities).astype(int)

    return all_priorities_rounded


# 生成泊松到达过程的作业到达时间
def generate_arrival_times(lamda, num_jobs):
    arrival_times = []
    time = 0
    for _ in range(num_jobs):
        inter_arrival_time = random.expovariate(lamda)
        time += inter_arrival_time
        arrival_times.append(time)
    return arrival_times


# 生成单个作业的任务数量
def generate_task_count(Ng):
    return random.randint(1, Ng)


def generate_task_count_exp(Ng):
    fanout = round(random.expovariate(1 / Ng))
    if fanout == 0:
        fanout = 1
    return fanout


def generate_task_count_normal(min_value=1, max_value=51834, mean_value=272.93, std=800, size=100000):
    random_data = np.random.normal(loc=mean_value, scale=(max_value - min_value) / std, size=size)
    random_data = np.clip(random_data, min_value, max_value)
    # 四舍五入为整数
    rounded_data = np.round(random_data).astype(int)
    return rounded_data


# 生成单个作业的任务执行时间
def generate_task_execution_times(F, Te):
    task_execution_times = [random.expovariate(1 / Te) for _ in range(F)]
    return task_execution_times


def generate_task_execution_times_zero(F, Te):
    task_execution_times = [Te for _ in range(F)]
    return task_execution_times


# 生成指定作业数量的数据
def generate_dataset(lamda, Ng, Te, num_jobs):
    dataset = []
    arrival_times = generate_arrival_times(lamda, num_jobs)  # lambda任务到达率以及num_jobs作业数量
    priorities = generate_priority(num_jobs)  # 生成优先级数据
    for i, arrival_time in enumerate(arrival_times):
        F = generate_task_count_exp(Ng)  # 该方法会随机生成(1,Ng)之间一个数作为任务展开程度
        # F = Ng
        task_execution_times = generate_task_execution_times(F, Te)  # 根据任务展开程度F和平均任务执行时间生成指数分布的任务执行时间
        average_execution_time = sum(task_execution_times) / F
        priority = priorities[i]  # 获取当前作业的优先级
        data_row = [arrival_time, F, average_execution_time, priority] + task_execution_times
        dataset.append(data_row)
    return dataset


def generate_dataset_zero(lamda, Ng, Te, num_jobs):
    dataset = []
    arrival_times = generate_arrival_times(lamda, num_jobs)  # lambda任务到达率以及num_jobs作业数量
    for arrival_time in arrival_times:
        F = generate_task_count_exp(Ng)  # 该方法会随机生成(1,Ng)之间一个数作为任务展开程度
        # F = Ng
        task_execution_times = generate_task_execution_times_zero(F, Te)  # 根据任务展开程度F和平均任务执行时间生成指数分布的任务执行时间
        average_execution_time = sum(task_execution_times) / F
        data_row = [arrival_time, F, average_execution_time] + task_execution_times
        dataset.append(data_row)
    return dataset


def generate_dataset_normal(lamda, Ng, Te, num_jobs, std):
    dataset = []
    arrival_times = generate_arrival_times(lamda, num_jobs)  # lambda任务到达率以及num_jobs作业数量
    Fs = generate_task_count_normal(1, num_jobs, Ng, std, len(arrival_times))
    priorities = generate_priority(num_jobs)  # 生成优先级数据
    for idx, arrival_time in enumerate(arrival_times):
        F = Fs[idx]  # 该方法会随机生成(1,Ng)之间一个数作为任务展开程度
        # F = Ng
        task_execution_times = generate_task_execution_times(F, Te)  # 根据任务展开程度F和平均任务执行时间生成指数分布的任务执行时间
        average_execution_time = sum(task_execution_times) / F
        priority = priorities[idx]  # 获取当前作业的优先级
        data_row = [arrival_time, F, priority, average_execution_time] + task_execution_times
        dataset.append(data_row)
    return dataset


def generate_same_time_dataset(lamda, num_jobs, dataset):
    arrival_times = generate_arrival_times(lamda, num_jobs)  # lambda任务到达率以及num_jobs作业数量
    for idx, arrival_time in enumerate(arrival_times):
        dataset[idx][0] = arrival_time
    return dataset


# 保存数据到文本文件和Excel文件（与之前的代码相同）
def save_to_excel(data, filename):
    # 获取数据中最长的一行，计算任务数量的范围
    max_row_length = max(data, key=len)
    max_task_count = len(max_row_length) - 3  # 减去前三列的作业到达时间和任务数量和平均任务执行时间
    # 生成Excel列名
    columns = ["arrival time", "fanout degree", "priority", "average task execution time"] + [f"task{i + 1}" for i in
                                                                                  range(max_task_count)]
    # 创建DataFrame并保存到Excel
    df = pd.DataFrame(data, columns=columns)
    df.to_excel(filename, index=False)

    # print(df)


if __name__ == "__main__":
    # lamda = float(input("请输入平均到达率 (lambda)："))
    # lamda = 0.5  # 默认设置为0.5   越大则预估负载load越高
    # Te = float(input("请输入平均执行时间 (Te)："))
    # num_jobs = int(input("请输入要生成的作业数量："))

    # data = generate_dataset(lamda, 30, Te, num_jobs)  # Ng 默认设置为30
    # data = generate_dataset(0.05, 50, 118.78, 5900)  # Ng 默认设置为30
    split_points = [i * 0.01 for i in range(31)][1:]
    lambdas = split_points + [0.35, 0.4, 0.45, 0.5,
                              0.6, 0.7, 0.8, 0.9, 1, 1.05, 1.1, 1.15, 1.2, 1.25, 1.5, 2]
    # lambdas = []
    Fs = [39.91, 272.93, 35.32]
    Tes = [118.78, 162.19, 661.74]
    num_jobs = 20000
    # num_jobs = [5900, 5183, 4996]
    trace_name = ["yahoo", "cloudera", "google"]
    stds = [800, 800, 6000]

    progress_bar = tqdm(total=len(Fs) * len(lambdas), desc="Generating process")
    '''
    同一traces类型数据具有相同执行时间但不同lambda
    '''
    for idx, F in enumerate(Fs):
        data = generate_dataset_normal(0.5, F, Tes[idx], num_jobs, stds[idx])  # Ng 默认设置为30
        for lambdaa in lambdas:
            dataset = generate_same_time_dataset(lambdaa, num_jobs, data)
            # data = generate_dataset_zero(lambdaa, F, 100, 10000)  # Ng 默认设置为30
            txt_filename = f"/Users/aureate7/Documents/Data/Pigeon/traces/normal_same_trace_latest/new/{trace_name[idx]}/{trace_name[idx]}_lambda{lambdaa}F{F}.txt"
            save_to_text_file(dataset, txt_filename)
            # print(f"数据已保存到 {txt_filename}")
            # progress_bar.update(0.5)  # 更新进度条的位置
            # excel_filename = f"traces/normal_same_exe_traces/{trace_name[idx]}/{trace_name[idx]}_lambda{lambdaa}F{F}.xlsx"
            # save_to_excel(dataset, excel_filename)
            # # print(f"数据已保存到 {excel_filename}")

            # 更新进度条的描述和附加信息
            progress_bar.set_postfix(F=F, lambdaa=lambdaa)
            progress_bar.update(1)  # 更新进度条的位置

    '''
    每次生成的执行时间均不一致
    '''
    # for idx, F in enumerate(Fs):
    #     for lambdaa in lambdas:
    #         data = generate_dataset_normal(lambdaa, F, Tes[idx], num_jobs[idx], stds[idx])  # Ng 默认设置为30
    #         # data = generate_dataset_zero(lambdaa, F, 100, 10000)  # Ng 默认设置为30
    #         #txt_filename = f"traces/normal_traces/{trace_name[idx]}/{trace_name[idx]}_lambda{lambdaa}F{F}.txt"
    #         #save_to_text_file(data, txt_filename)
    #         # print(f"数据已保存到 {txt_filename}")
    #
    #         #excel_filename = f"traces/normal_traces/{trace_name[idx]}/{trace_name[idx]}_lambda{lambdaa}F{F}.xlsx"
    #         #save_to_excel(data, excel_filename)
    #         # print(f"数据已保存到 {excel_filename}")
    #
    #         # 更新进度条的描述和附加信息
    #         progress_bar.set_postfix(F=F, lambdaa=lambdaa)
    #         progress_bar.update(1)  # 更新进度条的位置

    # 关闭进度条
    progress_bar.close()
