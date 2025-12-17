import os
import numpy as np
import pandas as pd
import pigeon_data as pg


def add_priority_to_csv_files(directory_path):
    """
    在给定目录中的每个文件中添加优先级列
    :param directory_path: 包含数据文件的目录路径
    """
    # 遍历目录中的所有文件
    for filename in os.listdir(directory_path):
        file_path = os.path.join(directory_path, filename)

        # 确保是文件而不是目录
        if os.path.isfile(file_path):
            # 读取文件
            data = pd.read_csv(file_path, header=None, sep=' ')

            # 生成优先级
            priority = pg.generate_priority(len(data), high_ratio=0.4, medium_ratio=0.3, low_ratio=0.3)

            # 在fanout之后，平均任务执行时间之前插入优先级列
            # 假设 fanout 在第二列（索引为 1），平均任务执行时间在第三列（索引为 2）
            data.insert(2, 'Priority', priority)

            # 保存修改后的文件
            data.to_csv(file_path, header=None, sep=' ', index=False)


# 示例目录路径
# directory_path = 'path/to/your/directory'

# 注意：由于是示例，确保将 'path/to/your/directory' 替换为实际的文件目录路径
# add_priority_to_files(directory_path)
from tqdm import tqdm  # 导入tqdm库

def add_priority_to_txt_files(directory_path, out_path):
    """
    在给定目录中的每个txt文件中添加优先级列
    :param directory_path: 包含数据文件的目录路径
    :param out_path: 输出文件路径
    """
    files = [f for f in os.listdir(directory_path) if f.endswith('.txt')]  # 只处理.txt文件
    # 使用tqdm创建进度条
    for filename in tqdm(files, desc='processor bar: '):
        file_path = os.path.join(directory_path, filename)
        output_file_path = os.path.join(out_path, filename)

        if os.path.isfile(file_path):
            modify_file(file_path, output_file_path)


# 注意：由于是示例，确保将 'path/to/your/directory' 替换为实际的文件目录路径
# 此函数已经被调整为处理.txt文件，并且在保存文件时不包含表头
# add_priority_to_txt_files(directory_path)
def save_to_text_file(data, filename):
    with open(filename, "w") as file:
        for row in data:
            row_str = ' '.join(map(str, row))
            file.write(row_str + '\n')

def process_file(file_path):
    """
    处理单个文件，为每行添加优先级
    """
    with open(file_path, 'r') as file:
        lines = file.readlines()

    new_lines = []
    # 生成优先级
    priority = pg.generate_priority(len(lines), high_ratio=0.1, medium_ratio=0.3, low_ratio=0.6)

    # 使用tqdm显示处理行的进度
    for index, line in enumerate(lines):
        parts = line.strip().split(' ')
        new_line = parts[:2] + [str(priority[index])] + parts[2:]
        new_lines.append(' '.join(new_line))

    # 保存修改后的文件
    with open(file_path, 'w') as file:
        for line in new_lines:
            file.write(line + '\n')


from tqdm import tqdm

def modify_file(file_path, output_path):
    """
    修改单个文件中每行的优先级
    """
    with open(file_path, 'r') as file:
        lines = file.readlines()

    new_lines = []
    # 假设优先级原本在第三列
    priority_column_index = 2  # 列索引从0开始，这需要根据实际情况调整

    # 生成新的优先级
    priority = pg.generate_priority(len(lines), high_ratio=0.2, medium_ratio=0.3, low_ratio=0.5)

    # 使用tqdm进度条监控行处理进度
    for index, line in enumerate(lines):
        parts = line.strip().split(' ')
        # 更新原有的优先级值
        parts[priority_column_index] = str(priority[index])
        new_lines.append(' '.join(parts))

    # 保存修改后的文件
    with open(output_path, 'w') as file:
        for line in new_lines:
            file.write(line + '\n')


if __name__ == '__main__':
    trace_name = ["yahoo", "cloudera", "google"]

    for i in trace_name:
    # 示例目录路径
        directory_path_in = f'/Users/aureate7/Documents/Data/Pigeon/traces/normal_same_trace_latest/new2/' + i # 被修改文件路径
        directory_path_out = f'/Users/aureate7/Documents/Data/Pigeon/traces/normal_same_trace_latest/new3/' + i # 输出路径
        add_priority_to_txt_files(directory_path_in, directory_path_out)

    print("completed!")