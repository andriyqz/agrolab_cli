#include "FarmService.h"
#include "FileStorage.h"
#include <boost/di.hpp>
#include <iostream>
#include <memory>

namespace di = boost::di;

void printMenu() {
    std::cout << "\n=== FARM MANAGEMENT ===\n";
    std::cout << "1. Add product\n";
    std::cout << "2. Remove product\n";
    std::cout << "3. Show inventory\n";
    std::cout << "4. Save\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose option: ";
}

int main() {
    // 🔥 DI контейнер
    auto injector = di::make_injector(
        di::bind<IStorage>.to<FileStorage>()
    );

    // Boost.DI сам створить FileStorage і прокине в FarmService
    auto farm = injector.create<FarmService>();

    int choice;

    do {
        printMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input!\n";
            continue;
        }

        if (choice == 1) {
            std::string name;
            int qty;

            std::cout << "Enter product name: ";
            std::cin >> name;

            std::cout << "Enter quantity: ";
            std::cin >> qty;

            farm.addProduct(name, qty);
            std::cout << "Added successfully.\n";
        }

        else if (choice == 2) {
            std::string name;
            int qty;

            std::cout << "Enter product name: ";
            std::cin >> name;

            std::cout << "Enter quantity: ";
            std::cin >> qty;

            try {
                farm.removeProduct(name, qty);
                std::cout << "Removed successfully.\n";
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        }

        else if (choice == 3) {
            farm.showInventory();
        }

        else if (choice == 4) {
            farm.save();
            std::cout << "Saved.\n";
        }

        else if (choice == 0) {
            farm.save();
            std::cout << "Exiting...\n";
        }

        else {
            std::cout << "Unknown option!\n";
        }

    } while (choice != 0);

    return 0;
}