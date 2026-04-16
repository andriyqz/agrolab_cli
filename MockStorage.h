#pragma once
#include "IStorage.h"

class MockStorage : public IStorage {
public:
    std::map<std::string, int> fakeData;

    void save(const std::map<std::string, int>& data) override {
        fakeData = data;
    }

    std::map<std::string, int> load() override {
        return fakeData;
    }
};