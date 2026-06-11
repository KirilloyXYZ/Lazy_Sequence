#ifndef ONLINESTATISTICS_HPP
#define ONLINESTATISTICS_HPP

#include <cstddef>
#include <string>

#include "core/Optional.hpp"
#include "stream/ReadOnlyStream.hpp"


class OnlineStatistics
{
private:
    std::size_t count = 0;
    double sum = 0.0;
    Optional<double> minimum = Optional<double>::None();
    Optional<double> maximum = Optional<double>::None();
    double mean = 0.0;
    double varianceAccumulator = 0.0;

public:
    void Add(double value);
    void ProcessStream(ReadOnlyStream<double>& stream);

    std::size_t GetCount() const;
    double GetSum() const;
    Optional<double> GetMin() const;
    Optional<double> GetMax() const;
    Optional<double> GetMean() const;
    Optional<double> GetVariance() const;
    std::string ToString() const;
};

#endif

