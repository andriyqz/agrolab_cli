#pragma once
#include "IStorage.h"
#include <fstream>

class FileStorage : public IStorage {
private:
    std::string filename;

public:
    FileStorage(const std::string& file) : filename(file) {}

    void save(const std::map<std::string, int>& data) override {
        std::ofstream out(filename);
        for (auto& [name, qty] : data) {
            out << name << " " << qty << "\n";
        }
    }

    std::map<std::string, int> load() override {
        std::ifstream in(filename);
        std::map<std::string, int> data;
        std::string name;
        int qty;

        while (in >> name >> qty) {
            data[name] = qty;
        }

        return data;
    }
};