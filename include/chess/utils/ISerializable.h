#ifndef CHESS_UTILS_ISERIALIZABLE_H
#define CHESS_UTILS_ISERIALIZABLE_H

#include <string>

namespace chess
{
    class ISerializable
    {
    public:
        virtual ~ISerializable() = default;
        virtual std::string serialize() const = 0;
        virtual void deserialize(const std::string& data) = 0;
    };
}

#endif
