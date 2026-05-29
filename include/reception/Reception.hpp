/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Reception
*/

#ifndef RECEPTION_HPP
    #define RECEPTION_HPP

#include <atomic>
#include <chrono>
#include <memory>
#include <vector>

#include "core/Mutex.hpp"
#include "core/Process.hpp"
#include "core/Thread.hpp"
#include "ipc/Channel.hpp"
#include "pizza/Pizza.hpp"

class Reception {
public:
    Reception(double multiplier, int cookCount,
              std::chrono::milliseconds restockInterval);
    ~Reception();

    void run();

private:
    struct KitchenInfo {
        std::unique_ptr<Process> process;
        Channel channel;
        int cookCount;
        int pending{0};

        int capacity() const noexcept { return cookCount * 2; }
        bool isFull() const noexcept { return pending >= capacity(); }
    };

    void processOrder(const std::string& line);
    void dispatchOrder(PizzaOrder order);
    void spawnKitchen();
    void printStatus() const;
    void listenerLoop();

    std::vector<int> collectReadFds() const;
    std::vector<int> waitForActivity(const std::vector<int>& fds) const;
    std::vector<PizzaOrder> processIncomingMessages(const std::vector<int>& readyFds);
    void killDeadKitchens();

    double _multiplier;
    int _cookCount;
    std::chrono::milliseconds _restockInterval;
    mutable Mutex _kitchensMtx;
    std::vector<KitchenInfo> _kitchens;
    std::atomic<bool> _stop{false};
    Thread _listener;
};

#endif
