#pragma once

#include <stdexcept>

namespace runner
{
class GameException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};
} // namespace runner
