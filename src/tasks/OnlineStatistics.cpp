#include "tasks/OnlineStatistics.hpp"

#include <sstream>

void OnlineStatistics::Add(double value)
{
    ++count;
    sum += value;

    if (!minimum.HasValue() || value < minimum.Value())
    {
        minimum = Optional<double>::Some(value);
    }

    if (!maximum.HasValue() || value > maximum.Value())
    {
        maximum = Optional<double>::Some(value);
    }

    const double delta = value - mean;
    mean += delta / (double)count;
    const double deltaAfterMeanUpdate = value - mean;
    varianceAccumulator += delta * deltaAfterMeanUpdate;
}

void OnlineStatistics::ProcessStream(ReadOnlyStream<double>& stream)
{
    stream.Open();
    try
    {
        while (!stream.IsEndOfStream())
        {
            Add(stream.Read());
        }
    }
    catch (...)
    {
        stream.Close();
        throw;
    }
    stream.Close();
}

std::size_t OnlineStatistics::GetCount() const
{
    return count;
}

double OnlineStatistics::GetSum() const
{
    return sum;
}

Optional<double> OnlineStatistics::GetMin() const
{
    return minimum;
}

Optional<double> OnlineStatistics::GetMax() const
{
    return maximum;
}

Optional<double> OnlineStatistics::GetMean() const
{
    if (count == 0)
    {
        return Optional<double>::None();
    }
    return Optional<double>::Some(mean);
}

Optional<double> OnlineStatistics::GetVariance() const
{
    if (count == 0)
    {
        return Optional<double>::None();
    }
    return Optional<double>::Some(varianceAccumulator / (double)count);
}

std::string OnlineStatistics::ToString() const
{
    std::ostringstream output;
    output << "count=" << count
           << ", sum=" << sum;

    if (count == 0)
    {
        output << ", min=None, max=None, mean=None, variance=None";
        return output.str();
    }

    output << ", min=" << minimum.Value()
           << ", max=" << maximum.Value()
           << ", mean=" << mean
           << ", variance=" << GetVariance().Value();
    return output.str();
}
