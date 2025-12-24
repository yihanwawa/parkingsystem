//Underground.h
#ifndef UNDERGROUND_LAYER_H
#define UNDERGROUND_LAYER_H

#include "Struct.h"

// 栈模拟单出口单入口的地下停车场
class CarStack {
private:
	Car data[MAX_UNDERGROUND];
	int top; // 栈顶指针，-1表示空

public:
	CarStack() { top = -1; }

	bool push(Car c) {
		if (isFull()) return false; // 栈满
		data[++top] = c;
		return true;
	}

	bool pop(Car& c) {
		if (isEmpty()) return false; // 栈空
		c = data[top--];
		return true;
	}

	// 查看栈顶元素
	const Car* peek() const {
		if (top == -1) return nullptr; // 栈空
		return &data[top];
	}

	bool isEmpty() const { return top == -1; }
	bool isFull() const { return top == MAX_UNDERGROUND - 1; }
	
	// 获取当前栈内车的数量
	int getCount() const { return top + 1; }

	// 获取栈中第i个位置的车
	Car getCar(int index) const {
		if (index >= 0 && index <= top) return data[index];
		return Car(); // 返回空车
	}
};

class UndergroundLayer {
private:
	CarStack parkingStack; // 用于停车
	CarStack tempStack;    // 临时栈，用于挪车

public:
	UndergroundLayer();

	bool pushCar(const Car& car);
	bool popCar(const char* plate, Car& outCar);

	bool isFull() const;
	bool isEmpty() const;
	bool hasCar(const char* plate) const;

	int getCount() const;
	Car getCar(int index) const;

	//UI
	Car getCarByIndex(int index) const;
};

#endif