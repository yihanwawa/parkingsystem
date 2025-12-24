//Ground.h
#ifndef GROUND_LAYER_H
#define GROUND_LAYER_H

#include "Struct.h"

class GroundLayer {
private:
	Car spots[MAX_GROUND];       // 使用数组模拟地上停车位
	bool isOccupied[MAX_GROUND]; // 标记某个位置是否有车，true=有车
	int currentCount;            // 当前停了多少辆车
    
    int findBestSpot(bool fromNorth) const; // 寻找最佳车位

public:
	GroundLayer(); // 构造函数：初始化isOccupied全为false

    int addCar(Car car, bool fromNorth = true);     // 停车
    bool removeCar(const char* plate, Car& outCar); // 取车

    bool isFull() const; // 检查车位是否满
	bool hasCar(const char* plate) const; // 检查某车是否在停车场内

	Car getCar(int index) const;      // 获取某个车位的车辆信息
	bool getStatus(int index) const;  // 获取某个车位是否被占用
	int getCount() const;			  // 获取当前停车数量

    void getAvailableSpots(bool fromNorth, int* spots, int& count) const; // 获取空闲列表
	bool hasCarBySuffix(const char* plateSuffix) const;
	bool removeCarBySuffix(const char* plateSuffix, Car& outCar);
};

#endif

