#pragma once
#include <string>
#include <chrono>
#include <iostream>

namespace NBenchmark
{

class CTimer
{
public:
    CTimer(const std::string& label);
    ~CTimer();

private:
    std::string m_label;
    std::chrono::steady_clock::time_point m_startTime;
};

}