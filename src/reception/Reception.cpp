/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Reception.cpp
*/

#include "reception/Reception.hpp"
#include "reception/Parser.hpp"
#include "kitchen/Kitchen.hpp"
#include "ipc/Message.hpp"

#include <algorithm>
#include <csignal>
#include <iostream>
#include <sys/select.h>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>

Reception::Reception(double multiplier, int cookCount,
                     std::chrono::milliseconds restockInterval)
    : _multiplier(multiplier)
    , _cookCount(cookCount)
    , _restockInterval(restockInterval)
{
    _listener = Thread([this] { listenerLoop(); });
}

Reception::~Reception()
{
    _stop = true;
    {
        ScopedLock lk(_kitchensMtx);
        for (auto& k : _kitchens) {
            try {
                Message close;
                close.type = MessageType::Close;
                k.channel << close;
            } catch (...) {}
        }
    }
}

void Reception::run()
{
    std::cout << "Plazza - type an order, 'status', or 'exit'\n";
    std::string line;

    while (!_stop && std::getline(std::cin, line)) {
        if (line.empty())
            continue;
        if (line == "exit" || line == "quit")
            break;
        if (line == "status") {
            printStatus();
            continue;
        }
        try {
            processOrder(line);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
    _stop = true;
}

void Reception::processOrder(const std::string& line)
{
    Parser parser;
    auto orders = parser.parse(line);

    std::cout << "[Reception] " << orders.size() << " pizza(s) ordered\n";
    ScopedLock lk(_kitchensMtx);
    for (auto& order : orders)
        dispatchOrder(order);
}

void Reception::dispatchOrder(PizzaOrder order)
{
    std::size_t bestIdx = _kitchens.size();
    int minLoad = std::numeric_limits<int>::max();

    for (std::size_t i = 0; i < _kitchens.size(); ++i) {
        auto& k = _kitchens[i];
        if (!k.isFull() && k.process->isRunning() && k.pending < minLoad) {
            bestIdx = i;
            minLoad = k.pending;
        }
    }
    if (bestIdx == _kitchens.size()) {
        spawnKitchen();
        bestIdx = _kitchens.size() - 1;
    }

    Message msg;
    msg.type = MessageType::Order;
    msg.order = order;
    _kitchens[bestIdx].channel << msg;
    ++_kitchens[bestIdx].pending;
}

void Reception::spawnKitchen()
{
    std::vector<int> parentFds;

    for (auto& k : _kitchens) {
        parentFds.push_back(k.channel.readFd());
        parentFds.push_back(k.channel.writeFd());
    }

    auto [receptionSide, kitchenSide] = Channel::create();
    parentFds.push_back(receptionSide.readFd());
    parentFds.push_back(receptionSide.writeFd());
    std::cout.flush();
    std::cerr.flush();
    pid_t pid = fork();

    if (pid < 0)
        throw std::runtime_error("fork() failed");
    if (pid == 0) {
        for (int fd : parentFds)
            ::close(fd);
        Kitchen kitchen(_cookCount, _restockInterval, _multiplier,
                        std::move(kitchenSide));
        kitchen.run();
        std::exit(0);
    }
    _kitchens.push_back({
        std::make_unique<Process>(pid),
        std::move(receptionSide),
        _cookCount
    });
    std::cout << "[Reception] Kitchen " << _kitchens.size()
              << " opened (pid " << pid << ")\n";
}

void Reception::printStatus() const
{
    ScopedLock lk(_kitchensMtx);
    std::cout << "Active kitchens: " << _kitchens.size() << "\n";
    for (std::size_t i = 0; i < _kitchens.size(); ++i) {
        auto& k = _kitchens[i];
        std::cout << " Kitchen " << i + 1
                  << " (pid " << k.process->pid() << "): "
                  << k.pending << "/" << k.capacity() << " pizzas\n";
    }
}

std::vector<int> Reception::collectReadFds() const
{
    std::vector<int> fds;
    ScopedLock lk(_kitchensMtx);

    for (auto& k : _kitchens)
        if (k.channel.readFd() >= 0)
            fds.push_back(k.channel.readFd());
    return fds;
}

std::vector<int> Reception::waitForActivity(const std::vector<int>& fds) const
{
    fd_set rfds;
    FD_ZERO(&rfds);
    int maxFd = -1;

    for (int fd : fds) {
        FD_SET(fd, &rfds);
        maxFd = std::max(maxFd, fd);
    }
    timeval tv{0, 100'000};
    if (::select(maxFd + 1, &rfds, nullptr, nullptr, &tv) <= 0)
        return {};
    std::vector<int> ready;
    for (int fd : fds)
        if (FD_ISSET(fd, &rfds))
            ready.push_back(fd);
    return ready;
}

std::vector<PizzaOrder> Reception::processIncomingMessages(const std::vector<int>& readyFds)
{
    std::vector<PizzaOrder> toRedispatch;

    for (auto& k : _kitchens) {
        int fd = k.channel.readFd();
        if (fd < 0 || std::find(readyFds.begin(), readyFds.end(), fd) == readyFds.end())
            continue;
        Message msg;
        try {
            k.channel >> msg;
        } catch (...) {
            continue;
        }
        if (msg.type == MessageType::OrderComplete) {
            --k.pending;
            std::cout << "\n[Done] Pizza #" << msg.order.id()
                      << " (" << msg.order.typeName()
                      << " " << msg.order.sizeName() << ") ready!\n";
        } else if (msg.type == MessageType::Refuse) {
            toRedispatch.push_back(msg.order);
        }
    }
    return toRedispatch;
}

void Reception::killDeadKitchens()
{
    _kitchens.erase(
        std::remove_if(_kitchens.begin(), _kitchens.end(),
            [](const KitchenInfo& k) {
                return !k.process->isRunning() && k.pending == 0;
            }),
        _kitchens.end());
}

void Reception::listenerLoop()
{
    while (!_stop) {
        auto fds = collectReadFds();
        if (fds.empty()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }
        auto readyFds = waitForActivity(fds);
        if (readyFds.empty())
            continue;
        ScopedLock lk(_kitchensMtx);
        auto toRedispatch = processIncomingMessages(readyFds);
        killDeadKitchens();
        for (auto& order : toRedispatch)
            dispatchOrder(order);
    }
}
