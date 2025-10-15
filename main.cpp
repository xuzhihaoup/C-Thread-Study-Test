#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <cmath>
#include <mutex>

std::mutex m;
void hello(int id, long long end = 100000000) {
    double s = 0;
    for(long long i = 0; i < end; ++i){
        s += std::sin(i) * std::cos(i); // 模拟CPU计算
    }
    std::cout << "Worker thread " << id << " is over\n";
}
int counter = 0;
int counter_no_protect = 0;
// 互斥量实验
void lock_test(int id){
    //锁粒度实验  临界区
    double s,q = 0;
    std::lock_guard<std::mutex> lock(m);
    for(int i = 0; i < 10000000; ++i){
        {
            // std::lock_guard<std::mutex> lock(m);
            ++counter;     
        }
        double tmp = 0;
        for(int j=0;j<10;++j){
            tmp += std::sin(i+j) * std::cos(i+j);
            s += std::sin(i) * std::cos(i) * s; // 模拟CPU计算
            q += std::sin(i) * std::cos(i) * s; // 模拟CPU计算
        }
        
        ++counter_no_protect; 
    }
    std::cout << "Worker thread: " << id << " is over\n";
}

int main() {
    int cpu_num = std::thread::hardware_concurrency();
    std::cout << "CPU 核心数: " << cpu_num << std::endl;

  //线程时间测试
   auto start = std::chrono::high_resolution_clock::now();
   //多线程
//    std::thread t1(hello, 1, 20000000);
//    std::thread t2(hello, 2, 5000000);
//    t1.join(); // Wait for thread 1 to finish
//    t2.join();
    // t1.detach();
    // t2.detach();
   //单线程
//    hello(1, 20000000);
//    hello(2, 5000000);
   auto end = std::chrono::high_resolution_clock::now();
   std::chrono::duration<double> elapsed = end - start;
   std::cout << "thread time: " << std::fixed << std::setprecision(6)<< elapsed.count() << " seconds\n"<< std::endl;
   //线程共享数据-互斥量
   auto start_lock = std::chrono::high_resolution_clock::now();
   std::thread t3(lock_test, 1);
   std::thread t4(lock_test, 2);
   t3.join();
   t4.join();
   auto end_lock = std::chrono::high_resolution_clock::now();
   std::chrono::duration<double> elapsed_lock = end_lock - start_lock;
   std::cout << "lock time: " << std::fixed << std::setprecision(6)<< elapsed_lock.count() << " seconds\n"<< std::endl;
   std::cout << "Expected counter value: 20000000" << std::endl;
   std::cout << "Final counter value: " << counter << std::endl;
   std::cout << "Final counter value: " << counter_no_protect << std::endl;

   std::cout << "all threads finished.\n" << std::endl;
    return 0;
}

