//Struct.h
#ifndef STRUCT_H
#define STRUCT_H
#define _CRT_SECURE_NO_WARNINGS 

#include <iostream>
#include <cstring>
#include <cstdio>


// 定义最大容量常量
const int MAX_GROUND = 20;      // 地上车位数量
const int MAX_UNDERGROUND = 20;  // 地下车位数量
const int PRICE_PER_HOUR = 5;    // 停车费每小时单价

// 位置状态
const int STATE_UNDERGROUND = -1; // 在地下
const int STATE_WAITING_NORTH = -2; // 在北口排队
const int STATE_WAITING_SOUTH = -3; // 在南口排队

// 时间类
struct Time {
	int day;     // 0-
	int hour;    // 0-23
	int minute;  // 0-59

	Time(int d = 0, int h = 0, int m = 0) : day(d), hour(h), minute(m) {}

	// 计算停车小时数（向上取整）
	int getDurationHours(Time leaveTime) const {
		// 计算整小时差
		int d_diff = leaveTime.day - this->day;
		int h_diff = leaveTime.hour - this->hour;
		int totalHours = d_diff * 24 + h_diff;

		// 分钟向上取整
		// 只要离开的分钟数比到达的分钟数大，说明多占用了下一个小时的时间
		if (leaveTime.minute > this->minute) {
			totalHours++;
		}

		// 异常数据处理
		if (totalHours < 0) return 0;

		return totalHours;
	}
};

// 车辆类
struct Car {
	char plate[20];    // 车牌号 
	Time arriveTime;   // 到达时间
	Time leaveTime;    // 离开时间
	int spotNumber;    // 车位（地上记录数组下标，地下-1，排队-2）
	float cost;        // 停车费

	// 构造函数
	Car() {
		spotNumber = STATE_WAITING_NORTH; // 初始化为在北口排队，在主函数中随机分配实际排队口
		cost = 0.0;
		strcpy(plate, "");
	}


	void setCar(const char* p, int d, int h, int m) {
		strcpy(plate, p);
		arriveTime = Time(d, h, m);
	}
};

#endif