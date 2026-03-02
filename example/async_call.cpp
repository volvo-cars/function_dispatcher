#include <boost/fiber/operations.hpp>
#include <chrono>
#include <string>
#include <thread>
#include <tuple>

#include "dispatcher.hpp"

struct Message {
    using args_t = std::tuple<std::string>;
    using return_t = std::string;
};

struct OtherNetwork {};
struct AnotherNetwork {};

int main()
{
    dispatcher::attach<Message>([](std::string message) -> std::string {
        std::cout << message << std::endl;
        dispatcher::sleep_for(std::chrono::milliseconds(2000));
        return "World";
    });
    dispatcher::post<AnotherNetwork>([] {
        auto value = dispatcher::async_call<Message, OtherNetwork>("Hello");
        std::cout << value.get() << std::endl;
    });
    std::this_thread::sleep_for(std::chrono::seconds(10));
}
