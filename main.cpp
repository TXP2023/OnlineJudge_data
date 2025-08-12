#include <cstdlib>
#include <string>
#include <filesystem>
#include <iostream>
#include <fstream>

// 配置宏定义
#define _PREFIX "data"       // 文件名前缀
#define _DATA_SIZE 20        // 执行次数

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
    // 生成输入文件名（在outFile目录中）
    std::string inFile = "outFile/" + std::string(_PREFIX) + "_" + std::to_string(x) + ".in";
    std::string outFile = "outFile/" + std::string(_PREFIX) + "_" + std::to_string(x) + ".out";
    
    // 1. 运行data.py生成输入文件
    std::string pyCmd = "python data.py > " + inFile;
    std::cout << "Executing: " << pyCmd << std::endl;
    if (std::system(pyCmd.c_str())) {
        std::cerr << "Error running data.py for x=" << x << std::endl;
        return;
    }
    
    // 检查输入文件是否生成
    if (!fs::exists(inFile)) {
        std::cerr << "Input file not created: " << inFile << std::endl;
        return;
    }
    
    // 2. 运行code.exe处理数据（使用绝对路径确保正确执行）
    std::string exePath = fs::absolute("bin/code.exe").string();
    std::string exeCmd = exePath + " < " + inFile + " > " + outFile;
    std::cout << "Executing: " << exeCmd << std::endl;
    
    if (std::system(exeCmd.c_str())) {
        std::cerr << "Error running code.exe for x=" << x << std::endl;
    }
    
    // 检查输出文件是否生成
    if (!fs::exists(outFile)) {
        std::cerr << "Output file not created: " << outFile << std::endl;
    } else if (fs::file_size(outFile) == 0) {
        std::cerr << "Warning: Output file is empty: " << outFile << std::endl;
    }
}

int main() {
    // 创建必要目录
    createDir("bin");
    createDir("outFile");
    
    // 获取当前路径（用于调试）
    std::cout << "Current working directory: " << fs::current_path() << std::endl;

    // 编译code.cpp
    std::cout << "Compiling code.cpp...\n";
    if (std::system("g++ code.cpp -o bin/code.exe")) {
        std::cerr << "Compilation failed!" << std::endl;
        return EXIT_FAILURE;
    }
    
    // 检查可执行文件是否生成
    if (!fs::exists("bin/code.exe")) {
        std::cerr << "Executable not created: bin/code.exe" << std::endl;
        return EXIT_FAILURE;
    }

    // 分批执行
    std::cout << "Running " << _DATA_SIZE << " tests...\n";
    for (int i = 1; i <= _DATA_SIZE; ++i) {
        std::cout << "\n=== Test " << i << "/" << _DATA_SIZE << " ===\n";
        solve(i);
    }

    std::cout << "\nAll operations completed!\n";
    return EXIT_SUCCESS;
}