// Copyright 2025 Volvo Car Corporation
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "dispatcher.hpp"

struct AnEvent {
    using parameters_t = std::tuple<std::string>;
};

struct OtherNetwork {};

struct AnotherNetwork {};

int main()
{
    dispatcher::post<OtherNetwork>([] {
        auto future = dispatcher::expect<AnEvent>(

            [](auto s) { std::cout << "Received an event on DefaultNetwork: " << s << std::endl; });
        auto future_2 = dispatcher::expect<AnEvent, AnotherNetwork>(
            [](auto s) { std::cout << "Received an event on AnotherNetwork: " << s << std::endl; });
        dispatcher::publish<AnEvent>("Hello world");
        // Will block until event is received
        future.wait();
        dispatcher::publish<AnEvent, AnotherNetwork>("Hello world for the second time");
        future_2.wait();
        std::cout << "All expectation done" << std::endl;
    });
    std::this_thread::sleep_for(std::chrono::seconds{1});
}
