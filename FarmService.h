#pragma once
#include "IStorage.h"
#include <memory>
#include <iostream>

class FarmService {
private:
    std::shared_ptr<IStorage> storage;
    std::map<std::string, int> inventory;

public:
    FarmService(std::shared_ptr<IStorage> storage)
        : storage(storage) {
        inventory = storage->load();
    }

    void addProduct(const std::string& name, int qty) {
        inventory[name] += qty;
    }

    void removeProduct(const std::string& name, int qty) {
        if (inventory[name] < qty) {
            throw std::runtime_error("Not enough product");
        }
        inventory[name] -= qty;
    }

    void showInventory() {
        for (auto& [name, qty] : inventory) {
            std::cout << name << ": " << qty << "\n";
        }
    }

    void save() {
        storage->save(inventory);
    }
};