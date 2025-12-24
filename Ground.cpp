//Ground.cpp
#define _CRT_SECURE_NO_WARNINGS
#include "Ground.h"
#include <cstring>

// 构造函数
GroundLayer::GroundLayer() {
	currentCount = 0;

	for (int i = 0; i < MAX_GROUND; i++) {
		isOccupied[i] = false;
	}
}


// 根据入口寻找最佳车位
int GroundLayer::findBestSpot(bool fromNorth) const {
	if (isFull()) return -1;

	// 找离进口最近的空车位
	if (fromNorth) {
		for (int i = 0; i < MAX_GROUND; i++) {
			if (!isOccupied[i]) {
				return i;
			}
		}
	}
	else {
		for (int i = MAX_GROUND - 1; i >= 0; i--) {
			if (!isOccupied[i]) {
				return i;
			}
		}
	}

	return -1;
}

// 停车：返回车位，失败返回-1
int GroundLayer::addCar(Car car, bool fromNorth) {
	// 检查车牌有效性：后续需要使用车牌号查找车辆
	if (car.plate[0] == '\0') {
		return -1;
	}

	// 重复车牌检查
	for (int i = 0; i < MAX_GROUND; ++i) {
		if (isOccupied[i] && strcmp(spots[i].plate, car.plate) == 0) {
			return -1; // 已存在同车牌车辆，拒绝再次停入
		}
	}

	int spot = findBestSpot(fromNorth);
	if (spot == -1) return -1;

	// 停放车辆
	spots[spot] = car;
	spots[spot].spotNumber = spot;
	isOccupied[spot] = true;
	currentCount++;

	return spot;
}

// 取车：根据车牌号查找并移除
bool GroundLayer::removeCar(const char* plate, Car& outCar) {
	if (!plate || plate[0] == '\0') {
		return false;
	}

	// 遍历所有车位
	for (int i = 0; i < MAX_GROUND; i++) {
		// 检查车位是否被占用且车牌匹配
		if (isOccupied[i] && strcmp(spots[i].plate, plate) == 0) {
			outCar = spots[i]; // 复制车辆信息
			isOccupied[i] = false; // 释放车位
			currentCount--;
			spots[i] = Car(); // 重置车位
			return true;
		}
	}
	return false;
}

// 检查地上车位是否已满
bool GroundLayer::isFull() const {
	return currentCount >= MAX_GROUND;
}

//  检查某车是否在停车场内
bool GroundLayer::hasCar(const char* plate) const {
	if (!plate) return false;
	for (int i = 0; i < MAX_GROUND; ++i) {
		if (isOccupied[i] && strcmp(spots[i].plate, plate) == 0) {
			return true;
		}
	}
	return false;
}

// 获取某个位置的车辆信息
Car GroundLayer::getCar(int index) const {
	if (index >= 0 && index < MAX_GROUND && isOccupied[index]) {
		return spots[index];
	}
	return Car(); // 返回空车
}

// 获取某个位置是否被占用
bool GroundLayer::getStatus(int index) const {
	if (index >= 0 && index < MAX_GROUND) {
		return isOccupied[index];
	}
	return false;
}

// 获取当前车辆数，方便界面显示"剩余车位"
int GroundLayer::getCount() const {
	return currentCount;
}

// 获取空闲列表
// 传入的数组大小要大于等于MAX_GROUND
void GroundLayer::getAvailableSpots(bool fromNorth, int* spots, int& count) const {
	count = 0;
	if (fromNorth) {
		for (int i = 0; i < MAX_GROUND; i++) {
			if (!isOccupied[i]) spots[count++] = i;
		}
	}
	else {
		for (int i = MAX_GROUND - 1; i >= 0; i--) {
			if (!isOccupied[i]) spots[count++] = i;
		}
	}
}

//UI(hascar和removecar的重写)
bool GroundLayer::hasCarBySuffix(const char* plateSuffix) const {
	if (!plateSuffix) return false;

	std::string suffix(plateSuffix);
	if (suffix.find("辽A-") == 0) {
		suffix = suffix.substr(4);  // 去掉前缀
	}

	for (int i = 0; i < MAX_GROUND; ++i) {
		if (isOccupied[i]) {
			std::string storedPlate(spots[i].plate);
			std::string storedSuffix;
			if (storedPlate.find("辽A-") == 0) {
				storedSuffix = storedPlate.substr(4);
			}
			else {
				storedSuffix = storedPlate;
			}

			// 比较后缀
			if (storedSuffix.length() == suffix.length()) {
				bool match = true;
				for (size_t j = 0; j < suffix.length(); j++) {
					if (toupper(storedSuffix[j]) != toupper(suffix[j])) {
						match = false;
						break;
					}
				}
				if (match) return true;
			}
		}
	}
	return false;
}

bool GroundLayer::removeCarBySuffix(const char* plateSuffix, Car& outCar) {
	if (!plateSuffix || plateSuffix[0] == '\0') {
		return false;
	}

	std::string suffix(plateSuffix);
	if (suffix.find("辽A-") == 0) {
		suffix = suffix.substr(4);
	}

	// 遍历所有车位
	for (int i = 0; i < MAX_GROUND; i++) {
		// 检查车位是否被占用且车牌后缀匹配
		if (isOccupied[i]) {
			std::string storedPlate(spots[i].plate);
			std::string storedSuffix;
			if (storedPlate.find("辽A-") == 0) {
				storedSuffix = storedPlate.substr(4);
			}
			else {
				storedSuffix = storedPlate;
			}

			// 比较后缀
			if (storedSuffix.length() == suffix.length()) {
				bool match = true;
				for (size_t j = 0; j < suffix.length(); j++) {
					if (toupper(storedSuffix[j]) != toupper(suffix[j])) {
						match = false;
						break;
					}
				}

				if (match) {
					outCar = spots[i]; // 复制车辆信息
					isOccupied[i] = false; // 释放车位
					currentCount--;
					spots[i] = Car(); // 重置车位
					return true;
				}
			}
		}
	}
	return false;
}