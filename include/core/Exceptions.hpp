#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <stdexcept>
#include <string>


class SequenceException : public std::runtime_error 
{
public:
    explicit SequenceException(const std::string& message); // без explicit : SequenceException error = std::string("Bad index");
};
// SequenceException error("Bad index"); - только так

class IndexOutOfRangeException : public SequenceException
{
public:
    explicit IndexOutOfRangeException(const std::string& message);
};

class EmptySequenceException : public SequenceException
{
public:
    explicit EmptySequenceException(const std::string& message);
};

class InvalidOperationException : public SequenceException
{
public:
    explicit InvalidOperationException(const std::string& message);
};

class EndOfStreamException : public SequenceException
{
public:
    explicit EndOfStreamException(const std::string& message);
};

#endif

