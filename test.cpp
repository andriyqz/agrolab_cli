#include "FarmService.h"
#include "MockStorage.h"
#include <cassert>

void test_add_product() {
    auto mock = std::make_shared<MockStorage>();
    FarmService farm(mock);

    farm.addProduct("Wheat", 10);
    farm.save();

    assert(mock->fakeData["Wheat"] == 10);
}

void test_remove_product_success() {
    auto mock = std::make_shared<MockStorage>();
    mock->fakeData["Corn"] = 20;

    FarmService farm(mock);
    farm.removeProduct("Corn", 10);
    farm.save();

    assert(mock->fakeData["Corn"] == 10);
}

void test_remove_product_fail() {
    auto mock = std::make_shared<MockStorage>();
    mock->fakeData["Corn"] = 5;

    FarmService farm(mock);

    bool exceptionThrown = false;

    try {
        farm.removeProduct("Corn", 10);
    } catch (...) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
}

int main() {
    test_add_product();
    test_remove_product_success();
    test_remove_product_fail();

    return 0;
}