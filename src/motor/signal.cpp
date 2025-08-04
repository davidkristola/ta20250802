#include "signal.hpp"
#include <atomic>

namespace ta {

namespace {
std::atomic<bool> g_stop{false};
}

bool time_to_stop() {
    return g_stop;
}

void set_time_to_stop() {
    g_stop = true;
}

}
