// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// steady_clock must step finer than 1 us, never go back, and agree with the timed waits.
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <future>
#include <mutex>
#include <thread>
using namespace std::chrono;
static int failed;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL: %s\n", what), failed = 1;
}
template <class F> static void waits(const char* what, F wait) {
    auto start = steady_clock::now(), until = start + milliseconds{30};
    wait(until);
    auto end = steady_clock::now();
    check(end >= until, what);
    check(end - start < seconds{5}, what);
    // Deadlines up to 2 us away: a wait that counts on a coarser clock ends early here.
    int early = 0;
    for (int i = 0; i < 5000; i++) {
        until = steady_clock::now() + nanoseconds{i % 2000};
        wait(until);
        early += steady_clock::now() < until;
    }
    if (early) std::printf("FAIL: %s ended early %d times\n", what, early), failed = 1;
}
int main() {
    auto step = nanoseconds::max();
    auto last = steady_clock::now();
    for (int i = 0; i < 1000000; i++) {
        auto t = steady_clock::now();
        check(t >= last, "monotonic");
        if (t > last && t - last < step) step = t - last;
        last = t;
    }
    check(step < microseconds{1}, "steps finer than 1 us");
    std::mutex m;
    std::condition_variable cv;
    std::timed_mutex tm;
    std::promise<void> p;
    auto f = p.get_future();
    waits("sleep_until", [&](auto t) { std::this_thread::sleep_until(t); });
    waits("condition_variable::wait_until", [&](auto t) {
        std::unique_lock l(m);
        cv.wait_until(l, t, [] { return false; });
    });
    waits("future::wait_until", [&](auto t) { check(f.wait_until(t) == std::future_status::timeout, "timeout"); });
    tm.lock();
    std::thread([&] { waits("timed_mutex::try_lock_until", [&](auto t) { check(!tm.try_lock_until(t), "locked"); }); }).join();
    tm.unlock();
    return failed;
}
