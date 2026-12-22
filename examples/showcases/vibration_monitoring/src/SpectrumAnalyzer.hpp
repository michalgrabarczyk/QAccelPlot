//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <complex>
#include <vector>

namespace QAccelPlotExample {

/// \brief Amplitude spectra of real signals from a Hann-windowed radix-2 FFT.
///
/// A sine of amplitude A centered on a bin reads A in that bin. Not thread-safe: use one analyzer per thread.
class SpectrumAnalyzer {
public:
    /// \brief Creates an analyzer for \a fftSize samples, which must be a power of two of at least 2.
    explicit SpectrumAnalyzer(int fftSize);

    /// \brief Returns the number of samples per transform.
    int fftSize() const;

    /// \brief Writes the levels of the first \a binCount bins of the \c fftSize() samples at \a samples, in decibels relative to amplitude 1.
    ///
    /// Levels below -100 dB are raised to it.
    void levels(const float* samples, int binCount, float* levels);

    /// \brief Writes the amplitudes of the first \a binCount bins, averaged over the segments that start every \a hop samples within \a count samples.
    ///
    /// Averages power, as Welch's method does, which smooths the noise floor.
    void averagedAmplitudes(const float* samples, int count, int hop, int binCount, float* amplitudes);

private:
    void transform(const float* samples);

    int fftSize_;
    std::vector<float> window_;
    std::vector<int> bitReversed_;
    std::vector<std::complex<float>> twiddles_;
    std::vector<std::complex<float>> buffer_;
    std::vector<float> power_;
    float amplitudeScale_;
};

} // namespace QAccelPlotExample
