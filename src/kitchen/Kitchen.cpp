/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Kitchen
*/

#include "kitchen/Kitchen.hpp"
#include "ipc/Message.hpp"

#include <chrono>
#include <thread>

Kitchen::Kitchen(int cookCount, std::chrono::milliseconds restockInterval,
    double multiplier, Channel channel)
    : _multiplier(multiplier)
    , _channel(std::move(channel))
    , _ingredients(restockInterval)
    , _pool(static_cast<std::size_t>(cookCount))
{
}

void Kitchen::run()
{
    auto lastWork = std::chrono::steady_clock::now();

    while (true) {
        Message msg;
        if (!_channel.tryRead(msg, 100)) {
            auto idle = std::chrono::steady_clock::now() - lastWork;
            if (idle >= IdleTimeout && _pool.pending() == 0)
                break;
            continue;
        }
        lastWork = std::chrono::steady_clock::now();
        if (msg.type == MessageType::Close)
            break;
        if (msg.type == MessageType::StatusRequest) {
            Message reply;
            reply.type = MessageType::StatusReply;
            reply.status.cooksBusy = static_cast<int>(_pool.pending());
            reply.status.pizzasPending = static_cast<int>(_pool.pending());
            auto stockStr = _ingredients.status();
            ScopedLock lk(_writeMtx);
            _channel << reply;
            continue;
        }
        if (msg.type == MessageType::Order) {
            ThreadPool::Task task;
            task.order = msg.order;
            task.cook = [this](const PizzaOrder& order) { cookPizza(order); };
            if (!_pool.submit(std::move(task))) {
                Message refuse;
                refuse.type = MessageType::Refuse;
                refuse.order = msg.order;
                ScopedLock lk(_writeMtx);
                _channel << refuse;
            }
        }
    }
}

void Kitchen::cookPizza(const PizzaOrder& order)
{
    while (true) {
        if (_ingredients.consume(order.ingredients()))
            break;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    std::this_thread::sleep_for(order.cookingTime(_multiplier));
    Message done;
    done.type = MessageType::OrderComplete;
    done.order = order;
    ScopedLock lk(_writeMtx);
    _channel << done;
}
