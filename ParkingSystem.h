//ParkingSystem.h
#ifndef PARKINGSYSTEM_H
#define PARKINGSYSTEM_H

#include "Ground.h"
#include "Underground.h"
#include "Queue.h"
#include "Struct.h"
#include <vector>
#include <string>

class ParkingSystem {
private:
    // 停车场组件
    GroundLayer ground;
    UndergroundLayer underground;
    WaitingQueue northQueue;
    WaitingQueue southQueue;

public:
    ParkingSystem();

    // 核心功能
    bool processCarArrival(Car& newCar, bool fromNorth);
    bool processCarExit(const std::string& plate, const Time& exitTime, Car& outCar);
    bool removeFromQueue(const std::string& plate, bool northEntrance);

    // 数据获取
    std::vector<Car> getGroundCars() const;
    std::vector<Car> getUndergroundCars() const;
    std::vector<Car> getNorthQueueCars() const;
    std::vector<Car> getSouthQueueCars() const;

    // 统计数据
    int getGroundOccupiedCount() const;
    int getUndergroundOccupiedCount() const;
    int getNorthQueueCount() const;
    int getSouthQueueCount() const;
    int getTotalVehicleCount() const;

    // 系统控制
    void reset();

    // 辅助功能
    void tryMoveFromQueue();
    void processPayment(Car& car, const Time& exitTime);

    // 可选：演示功能
    void getRandomParkedPlate(char* outPlate);
    void runDemoMode();

private:
    // 内部辅助函数
    void parkSingleCar(Car& newCar, bool fromNorth);
};

#endif

/*#ifndef PARKING_SYSTEM_H
#define PARKING_SYSTEM_H

#include "Struct.h"
#include "Ground.h"
#include "Underground.h"
#include "Queue.h"
#include <vector>
#include <string>

// 停车费用
const int PRICE_PER_HOUR = 5;

class ParkingSystem {


	//UI
private:
	// 停车场组件（修改：从局部变量改为成员变量）
	GroundLayer ground;
	UndergroundLayer underground;
	WaitingQueue northQueue;
	WaitingQueue southQueue;
	//UI

public:

	//UI
    ParkingSystem();

    // 核心功能
    bool processCarArrival(Car& newCar, bool fromNorth);
    bool processCarExit(const std::string& plate, const Time& exitTime, Car& outCar);
    bool removeFromQueue(const std::string& plate, bool northEntrance);

    // 数据获取
    std::vector<Car> getGroundCars() const;
    std::vector<Car> getUndergroundCars() const;
    std::vector<Car> getNorthQueueCars() const;
    std::vector<Car> getSouthQueueCars() const;

    // 统计数据
    int getGroundOccupiedCount() const;
    int getUndergroundOccupiedCount() const;
    int getNorthQueueCount() const;
    int getSouthQueueCount() const;
    int getTotalVehicleCount() const;

    // 系统控制
    void reset();

    // 辅助功能
    void tryMoveFromQueue();
    void processPayment(Car& car, const Time& exitTime);

private:
    // 内部辅助函数
    void parkSingleCar(Car& newCar, bool fromNorth);
	//UI

	// 计算停车费
	static void processPayment(Car& car, Time exitTime);

	// 排队补位
	static void tryMoveFromQueue(GroundLayer& ground, UndergroundLayer& underground,
		WaitingQueue& northQ, WaitingQueue& southQ);

	// 处理新来车辆
	static void parkSingleCar(Car& newCar, GroundLayer& ground, UndergroundLayer& underground,
		WaitingQueue& northQueue, WaitingQueue& southQueue);
	
	// 获取随机车牌
	static void getRandomParkedPlate(const GroundLayer& ground, const UndergroundLayer& underground, char* outPlate);
	
	// 自动模拟
	static void runDemoMode(GroundLayer& ground, UndergroundLayer& underground,
		WaitingQueue& northQ, WaitingQueue& southQ);
};

#endif
*/