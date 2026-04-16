#include "FarmService.h"
#include "FileStorage.h"
#include <memory>

int main() {
    std::shared_ptr<IStorage> storage =
        std::make_shared<FileStorage>("farm.txt");

    FarmService farm(storage);

    farm.addProduct("Wheat", 100);
    farm.addProduct("Corn", 50);

    farm.removeProduct("Wheat", 20);

    farm.showInventory();

    farm.save();

    return 0;
}