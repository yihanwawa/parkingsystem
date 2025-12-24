//Underground.cpp
#define _CRT_SECURE_NO_WARNINGS 
#include "Underground.h"
#include <cstring>
#include <iostream>

using namespace std;

UndergroundLayer::UndergroundLayer() {
    // 自动调用 parkingStack 和 tempStack 的默认构造函数
}

// 停车
bool UndergroundLayer::pushCar(const Car& car) {
    Car temp = car;
    temp.spotNumber = STATE_UNDERGROUND;
    return parkingStack.push(temp);
}

// 取车
bool UndergroundLayer::popCar(const char* plate, Car& outCar) {
    bool found = false; // 标记是否找到目标出栈车辆

    // 将车移动至临时栈，直到找到目标或者栈空
    while (!parkingStack.isEmpty()) {
        Car tempC; // 临时存放出栈车辆
        parkingStack.pop(tempC);

        if (strcmp(tempC.plate, plate) == 0) {
            outCar = tempC;
            found = true;
            break;
        }
        else {
            tempStack.push(tempC);
        }
    }

    // 复原停车栈
    while (!tempStack.isEmpty()) {
        Car tempC;
        tempStack.pop(tempC);
        parkingStack.push(tempC);
    }

    return found;
}


bool UndergroundLayer::isFull() const {
    return parkingStack.isFull();
}

bool UndergroundLayer::isEmpty() const {
    return parkingStack.isEmpty();
}

bool UndergroundLayer::hasCar(const char* plate) const {
    int count = parkingStack.getCount();
    for (int i = 0; i < count; i++) {
        Car c = parkingStack.getCar(i);
        if (strcmp(c.plate, plate) == 0) return true;
    }
    return false;
}

int UndergroundLayer::getCount() const {
    return parkingStack.getCount();
}

Car UndergroundLayer::getCar(int index) const {
    return parkingStack.getCar(index);
}

//UI
Car UndergroundLayer::getCarByIndex(int index) const
{
    return parkingStack.getCar(index);
}
