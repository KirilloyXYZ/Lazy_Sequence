#include "core/Exceptions.hpp"

SequenceException::SequenceException(const std::string& message)
    : std::runtime_error(message)
{
}

IndexOutOfRangeException::IndexOutOfRangeException(const std::string& message)
    : SequenceException(message)
{
}

EmptySequenceException::EmptySequenceException(const std::string& message)
    : SequenceException(message)
{
}

InvalidOperationException::InvalidOperationException(const std::string& message)
    : SequenceException(message)
{
}

EndOfStreamException::EndOfStreamException(const std::string& message)
    : SequenceException(message)
{
}
