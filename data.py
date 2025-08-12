import random
import sys

def main():
    # 设置随机种子，确保每次运行生成不同的数据
    random.seed()
    
    # 生成序列长度 N，范围在 [1, 400000]
    n = random.randint(1, 400000)
    # 生成序列 A，包含 n 个随机整数，每个整数范围在 [0, 2^31-1]
    A = [random.randint(0, (1 << 31) - 1) for _ in range(n)]
    
    # 输出到标准输出
    print(n)
    # 将序列 A 的元素转换为字符串并用空格连接
    print(" ".join(map(str, A)))

if __name__ == "__main__":
    main()