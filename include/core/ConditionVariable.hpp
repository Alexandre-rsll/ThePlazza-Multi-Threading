/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** ConditionVariable
*/

#ifndef CONDITIONVARIABLE_HPP
    #define CONDITIONVARIABLE_HPP

#include <condition_variable>
#include "core/Mutex.hpp"

class ConditionVariable {
public:
    template<typename Lock, typename Pred>
    void wait(Lock& lk, Pred pred)
    {
        _cv.wait(lk, std::move(pred));
    }
    template<typename Lock, typename Rep, typename Period, typename Pred>
    bool wait_for(Lock& lk, const std::chrono::duration<Rep, Period>& dur, Pred pred)
    {
        return _cv.wait_for(lk, dur, std::move(pred));
    }
    void notify_one() { _cv.notify_one(); }
    void notify_all() { _cv.notify_all(); }

private:
    std::condition_variable_any _cv;
};

#endif
