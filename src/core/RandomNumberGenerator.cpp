#include "RandomNumberGenerator.h"

#include "NumberClassifier.h"

namespace numbers {

RandomNumberGenerator::RandomNumberGenerator()
    : RandomNumberGenerator(std::random_device{}())
{
}

RandomNumberGenerator::RandomNumberGenerator(std::uint32_t seed)
    : engine_(seed)
    , distribution_(kMinNumber, kMaxNumber)
{
}

int RandomNumberGenerator::next()
{
    return distribution_(engine_);
}

std::vector<int> RandomNumberGenerator::generate(std::size_t count)
{
    std::vector<int> result;
    result.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        result.push_back(next());
    }
    return result;
}

} // namespace numbers
