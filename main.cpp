#include <cstdlib>
#include <string>
#include <filesystem> // 跨平台文件系统操作
#include <iostream>

// 配置宏定义
#define _PREFIX "data"       // 文件名前缀
#define _DATA_SIZE 10        // 执行次数

namespace fs = std::filesystem;

// 创建目录（如果不存在）
void createDir(const std::string& path) {
    fs::path dir(path);
    if (!fs::exists(dir)) {
        if (!fs::create_directory(dir)) {
            std::cerr << "Error creating directory: " << path << std::endl;
            exit(EXIT_FAILURE);
        }
    }
}

// 执行核心操作
void solve(int x) {
    // 生成输入文件名（当前目录）
    std::string inFile = std::string(_PREFIX) + "_" + std::to_string(x) + ".in";
    
    // 1. 运行data.py生成输入文件
    std::string pyCmd = "python data.py > " + inFile;
    if (std::system(pyCmd.c_str())) {
        std::cerr << "Error running data.py for x=" << x << std::endl;
        return;
    }

    // 生成输出文件名（outFile目录）
    std::string outFile = "outFile/" + std::string(_PREFIX) + "_" + std::to_string(x) + ".out";
    
    // 2. 运行code.exe处理数据
    std::string exeCmd = "bin/code.exe < " + inFile + " > " + outFile;
    if (std::system(exeCmd.c_str())) {
        std::cerr << "Error running code.exe for x=" << x << std::endl;
    }
}

int main() {
    // 创建必要目录
    createDir("bin");
    createDir("outFile");

    // 编译code.cpp
    std::cout << "Compiling code.cpp...\n";
    if (std::system("g++ code.cpp -o bin/code.exe")) {
        std::cerr << "Compilation failed!" << std::endl;
        return EXIT_FAILURE;
    }

    // 分批执行
    std::cout << "Running " << _DATA_SIZE << " tests...\n";
    for (int i = 1; i <= _DATA_SIZE; ++i) {
        std::cout << "Test " << i << "/" << _DATA_SIZE << "\n";
        solve(i);
    }

    std::cout << "All operations completed successfully!\n";
    return EXIT_SUCCESS;
}