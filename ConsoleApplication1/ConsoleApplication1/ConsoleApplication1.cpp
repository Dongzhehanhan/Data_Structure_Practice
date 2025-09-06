#include <iostream>
#include <windows.h>
#include <tchar.h>
#include <cmath>

// 计算两个FILETIME之间的差值（毫秒）
double FileTimeToMilliseconds(const FILETIME& start, const FILETIME& end) {
    ULARGE_INTEGER startInt, endInt;
    startInt.LowPart = start.dwLowDateTime;
    startInt.HighPart = start.dwHighDateTime;
    endInt.LowPart = end.dwLowDateTime;
    endInt.HighPart = end.dwHighDateTime;

    // 100纳秒为单位，转换为毫秒需要除以10000
    return (endInt.QuadPart - startInt.QuadPart) / 10000.0;
}

int _tmain(int argc, TCHAR* argv[]) {
    if (argc < 2) {
        std::cerr << "用法: " << argv[0] << " <要运行的程序路径> [程序参数...]\n";
        return 1;
    }

    // 准备启动信息
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    // 构建命令行
    TCHAR* commandLine = GetCommandLine();

    // 启动外部程序
    if (!CreateProcess(
        argv[1],        // 程序路径
        commandLine + _tcslen(argv[0]) + 1,  // 命令行参数
        NULL,           // 进程安全属性
        NULL,           // 线程安全属性
        FALSE,          // 不继承句柄
        0,              // 创建标志
        NULL,           // 环境变量
        NULL,           // 当前目录
        &si,            // 启动信息
        &pi             // 进程信息
    )) {
        std::cerr << "创建进程失败，错误代码: " << GetLastError() << std::endl;
        return 1;
    }

    // 记录开始时间
    FILETIME startCreationTime, startExitTime, startKernelTime, startUserTime;
    GetProcessTimes(pi.hProcess, &startCreationTime, &startExitTime, &startKernelTime, &startUserTime);

    std::cout << "程序已启动，进程ID: " << pi.dwProcessId << std::endl;
    std::cout << "等待程序结束..." << std::endl;

    // 等待程序结束
    WaitForSingleObject(pi.hProcess, INFINITE);

    // 记录结束时间
    FILETIME endCreationTime, endExitTime, endKernelTime, endUserTime;
    GetProcessTimes(pi.hProcess, &endCreationTime, &endExitTime, &endKernelTime, &endUserTime);

    // 计算运行时间
    double totalTime = FileTimeToMilliseconds(startCreationTime, endExitTime);
    double kernelTime = FileTimeToMilliseconds(startKernelTime, endKernelTime);
    double userTime = FileTimeToMilliseconds(startUserTime, endUserTime);

    // 输出结果
    std::cout << "\n程序运行时间统计:\n";
    std::cout << "总运行时间: " << totalTime << " 毫秒 (" << totalTime / 1000 << " 秒)\n";
    std::cout << "内核模式时间: " << kernelTime << " 毫秒\n";
    std::cout << "用户模式时间: " << userTime << " 毫秒\n";

    // 关闭句柄
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}
