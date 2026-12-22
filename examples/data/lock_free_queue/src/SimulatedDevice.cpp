//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "SimulatedDevice.hpp"

#include <chrono>
#include <cmath>
#include <utility>

namespace QAccelPlotExample {

namespace {

constexpr auto kPi = 3.14159265358979323846;

// A string plucked twice per second, each time at the next of a few pitches, and fading out.
double pluckedString(const double time)
{
    constexpr auto kPluckSeconds = 0.5;
    constexpr auto kPitchCount = 4;
    const auto pluck = std::floor(time / kPluckSeconds);
    const auto elapsed = time - pluck * kPluckSeconds;
    const auto frequency = 24.0 + 6.0 * std::fmod(pluck, kPitchCount);
    const auto phase = 2.0 * kPi * frequency * elapsed;
    return std::exp(-6.0 * elapsed) * (0.7 * std::sin(phase) + 0.3 * std::sin(3.0 * phase));
}

} // namespace

SimulatedDevice::SimulatedDevice(std::shared_ptr<Queue> queue)
    : queue_(std::move(queue))
{
}

SimulatedDevice::~SimulatedDevice()
{
    stop();
}

std::vector<float> SimulatedDevice::takeSamples(const int count)
{
    auto samples = std::vector<float>(static_cast<std::size_t>(count) * 2);
    writeSamples(samples.data(), count);
    return samples;
}

void SimulatedDevice::start()
{
    if (!thread_.joinable()) {
        running_ = true;
        thread_ = std::thread{&SimulatedDevice::run, this};
    }
}

void SimulatedDevice::stop()
{
    running_ = false;
    if (thread_.joinable()) {
        thread_.join();
    }
}

void SimulatedDevice::run()
{
    using Clock = std::chrono::steady_clock;
    constexpr auto kBlockDuration = std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>{static_cast<double>(kBlockSize) / kSampleRate});
    auto nextCallback = Clock::now();
    while (running_) {
        nextCallback += kBlockDuration;
        std::this_thread::sleep_until(nextCallback);
        deviceCallback();
    }
}

void SimulatedDevice::deviceCallback() noexcept
{
    writeSamples(block_.data(), kBlockSize);
    // The queue counts the samples it refuses.
    queue_->tryPush(block_.data(), kBlockSize);
}

void SimulatedDevice::writeSamples(float* values, const int count) noexcept
{
    for (auto i = 0; i < count; ++i) {
        const auto time = static_cast<double>(sampleIndex_++) / kSampleRate;
        *values++ = static_cast<float>(time);
        *values++ = static_cast<float>(pluckedString(time));
    }
}

} // namespace QAccelPlotExample
