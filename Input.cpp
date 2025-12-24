//Input.cpp
#define _CRT_SECURE_NO_WARNINGS 
#include "Input.h"
#include <iostream>
#include <cstdlib>
#include <cstdio>

//UI
void InputManager::generateRandomPlate(char* buffer) {
	const char chars[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

	// 统一格式：辽A-xxxxx
	strcpy(buffer, "辽A-");

	// 生成5位随机字符
	for (int i = 4; i < 9; i++) 
	{  // buffer[0-3]是"辽A-"，从buffer[4]开始
		buffer[i] = chars[rand() % 36];  // 36 = 10数字 + 26字母
	}
	buffer[9] = '\0';  // 确保以null结尾
}

//void InputManager::generateRandomPlate(char* buffer) {
//	const char chars[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
//	strcpy(buffer, "辽A-"); // 车牌为“辽A-” + 随机5位字符
//
//	for (int i = 3; i < 8; i++) {
//		buffer[i] = chars[rand() % 36];
//	}
//	buffer[8] = '\0'; 
//}

Car InputManager::generateRandomCar() {
	Car c;
	char plate[20];
	generateRandomPlate(plate);

	int day = 0;
	int hour = rand() % 24;
	int minute = rand() % 60;

	c.setCar(plate, day, hour, minute);
	return c;
}

//UI
Car InputManager::manualInputCar() {
	Car c;
	char plate[20];
	int d = 0, h, m;

	cout << ">> 请输入车牌号 (格式：后5位数字或字母，如 88888): ";

	// 只输入后5位
	char suffix[10];
	cin >> suffix;

	// 组合成完整车牌：辽A- + 后缀
	strcpy(plate, "辽A-");
	strcat(plate, suffix);

	while (true) {
		cout << ">> 请输入到达时间 (时 分，空格隔开): ";
		cin >> h >> m;

		if (h >= 0 && h < 24 && m >= 0 && m < 60) {
			break;
		}
		cout << "[错误] 时间格式不正确，请重新输入！" << endl;
	}

	c.setCar(plate, d, h, m);
	return c;
}

//Car InputManager::manualInputCar() {
//	Car c;
//	char plate[20];
//	int d = 0, h, m;
//
//	cout << ">> 请输入车牌号 (如 辽A-88888): ";
//	cin >> plate;
//	// 有空写一下异常输入处理
//
//	while (true) {
//		cout << ">> 请输入到达时间 (时 分，空格隔开): ";
//		cin >> h >> m;
//
//		if (h >= 0 && h < 24 && m >= 0 && m < 60) {
//			break;
//		}
//		cout << "[错误] 时间格式不正确，请重新输入！" << endl;
//	}
//
//	c.setCar(plate, d, h, m);
//	return c;
//}

bool InputManager::readCarFromFile(ifstream& file, Car& outCar) {
	if (!file.is_open()) return false;

	char suffix[20];  // 只读取后5位
	int h, m;

	// txt 文件格式为：车牌后缀 时 分
	if (file >> suffix >> h >> m) {
		// 组合成完整车牌
		char plate[20];
		strcpy(plate, "辽A-");
		strcat(plate, suffix);

		outCar.setCar(plate, 0, h, m);
		return true;
	}

	return false;
}

//bool InputManager::readCarFromFile(ifstream& file, Car& outCar) {
//	if (!file.is_open()) return false;
//
//	char plate[20];
//	int h, m;
//
//	// txt 文件格式为：车牌 时 分
//	if (file >> plate >>  h >> m) {
//		outCar.setCar(plate, 0, h, m);
//		return true;
//	}
//
//	return false;
//}