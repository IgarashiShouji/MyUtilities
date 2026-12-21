/**
 * utilities of C++ language for a PC (threads and timers of the C++ library)
 *
 * @file EntityPC.hpp
 * @brief C++ Entity Utilitis for a PC
 * @author Shouji, Igarashi
 *
 * (c) 2018 Shouji, Igarashi.
 */

#ifndef __EntityPC_hpp__
#define __EntityPC_hpp__

#include "Entity.hpp"

#include <functional>
#include <vector>
#include <algorithm>
#include <chrono>
#include <thread>
#include <mutex>

namespace MyEntity
{
    class OneShotTimerEventer
    {
    protected:
        std::function<void(size_t)> act;
        std::vector<size_t>         list;
        volatile unsigned int       id;
        volatile unsigned int       idx;
        std::thread                 task;       /*! thread object               */
        std::mutex                  mtx;        /*! mutex object                */
        std::chrono::system_clock::time_point start;

    public:
        inline OneShotTimerEventer(std::vector<size_t> & timer_list, std::function<void(size_t)> callback);
        inline ~OneShotTimerEventer(void);
        inline void run(unsigned int id);
        inline void restart(void);
        inline unsigned long int interval(std::chrono::system_clock::time_point now) const;
        inline bool isTimeout(void) const;
    };
    OneShotTimerEventer::OneShotTimerEventer(std::vector<size_t> & timer_list, std::function<void(size_t)> callback)
      : act(callback), list(timer_list), id(0), idx(0)
    {
        start = std::chrono::system_clock::now();
        std::sort(list.begin(), list.end());
        std::thread temp(&OneShotTimerEventer::run, this, id);
        task.swap(temp);
    }
    OneShotTimerEventer::~OneShotTimerEventer(void)
    {
        task.join();
    }
    unsigned long int OneShotTimerEventer::interval(std::chrono::system_clock::time_point now) const
    {
        if(idx < list.size())
        {
            auto interval = std::chrono::duration_cast<std::chrono::milliseconds>( now - start ).count();
            auto timeout_value = list[idx];
            if(interval < timeout_value) { return (timeout_value - interval); }
        }
        return 0;
    }
    bool OneShotTimerEventer::isTimeout(void) const
    {
        auto now = std::chrono::system_clock::now();
        if(0 < this->interval(now)) { return false; }
        else                        { return true; }
    }
    void OneShotTimerEventer::run(unsigned int id)
    {
        auto max = list.size();
        while(idx < max)
        {
            auto val = this->interval( std::chrono::system_clock::now() );
            if(200 < val) { std::this_thread::sleep_for(std::chrono::milliseconds(200)); }
            else          { std::this_thread::sleep_for(std::chrono::milliseconds(val)); }
            {
                std::lock_guard<std::mutex> lock(mtx);
                if(this->id == id)
                {
                    if( isTimeout() )
                    {
                        act(idx);
                        idx ++;
                    }
                }
                else { break; }
            }
        }
    }
    void OneShotTimerEventer::restart(void)
    {
        auto now = std::chrono::system_clock::now();
        std::lock_guard<std::mutex> lock(mtx);
        start = now;
        id ++;
        task.detach();
        std::thread temp(&OneShotTimerEventer::run, this, id);
        task.swap(temp);
        idx = 0;
    }
};

#endif
