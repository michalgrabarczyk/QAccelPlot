//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QAccelPlot/data/LockFreeQueue.hpp>

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <thread>
#include <vector>

namespace QAccelPlotExample {

/// \brief Simulated input device whose driver calls back on its own thread with each new block of samples.
///
/// The callback pushes the samples into a \c LockFreeQueue as time in seconds and value. When the queue is
/// full, the refused samples are lost and time goes on, so the curve crosses their place in a straight line.
///
/// Float times are exact for the first 68 minutes (2^24 samples). After that, neighboring samples start to share
/// a time; a device that runs longer needs a queue of doubles.
class SimulatedDevice {
public:
    using Queue = QAccelPlot::LockFreeQueue<float>;

    /// \brief Samples per second. A power of two, so that a float holds the time of every sample exactly.
    static constexpr int kSampleRate = 4096;

    /// \brief Constructs a stopped device that pushes its samples into \a queue.
    explicit SimulatedDevice(std::shared_ptr<Queue> queue);
    /// \brief Stops the device.
    ~SimulatedDevice();
    SimulatedDevice(const SimulatedDevice&) = delete;
    SimulatedDevice& operator=(const SimulatedDevice&) = delete;

    /// \brief Returns the next \a count samples as interleaved time and value. Call it only while the device is stopped.
    std::vector<float> takeSamples(int count);
    /// \brief Starts the callbacks.
    void start();
    /// \brief Stops the callbacks and waits for the last one to return.
    void stop();

private:
    // Samples per callback, which is one callback every 7.8 ms.
    static constexpr int kBlockSize = 32;

    // Calls the callback at the pace of the samples.
    void run();
    // The time-critical part: it doesn't wait, lock, or allocate.
    void deviceCallback() noexcept;
    void writeSamples(float* values, int count) noexcept;

    std::shared_ptr<Queue> queue_;
    std::array<float, static_cast<std::size_t>(kBlockSize) * 2> block_{};
    std::int64_t sampleIndex_{0};
    std::atomic<bool> running_{false};
    std::thread thread_;
};

} // namespace QAccelPlotExample
