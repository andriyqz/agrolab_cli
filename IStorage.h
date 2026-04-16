#pragma once
#include <string>
#include <map>

class IStorage {
public:
    virtual void save(const std::map<std::string, int>& data) = 0;
    virtual std::map<std::string, int> load() = 0;
    virtual ~IStorage() = default;
};