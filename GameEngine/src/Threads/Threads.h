#pragma once
#include <forward_list>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <iostream>

std::forward_list<ThreadPool> threadList;

void run_wrapper(ThreadPool* fe);
void start();