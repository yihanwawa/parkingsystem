//main.cpp
#define _CRT_SECURE_NO_WARNINGS 
#include "UIController.h"
#include <ctime>
#include <windows.h>

using namespace std;



int main() {
	// 设置随机种子
	srand(static_cast<unsigned>(time(NULL)));

	try {
		// 创建UI控制器
		UIController uiController;

		// 初始化图形界面
		uiController.initialize();

		// 运行主循环
		uiController.run();
	}
	catch (const exception& e) {
		// 使用宽字符版本的MessageBox
		wstring errorMsg = L"程序错误: " + wstring(e.what(), e.what() + strlen(e.what()));
		MessageBoxW(NULL, errorMsg.c_str(), L"程序错误", MB_ICONERROR | MB_OK);
		return 1;
	}

	return 0;
}



/*#define _CRT_SECURE_NO_WARNINGS 
#include <iostream>
#include <ctime>
#include <fstream>
#include <iomanip>

#include "ParkingSystem.h"
#include "Input.h" 

using namespace std;

/* 目前还没解决的问题：
	1.异常数据处理
	2.功能3文件读取失败
*/ 

/*
int main() {
	srand((unsigned)time(NULL)); // 初始化随机数种子

	// 初始化对象
	GroundLayer ground;
	UndergroundLayer underground;
	WaitingQueue northQueue, southQueue;

	// 打开文件
	ifstream inputFile;
	char filename[50] = "data.txt";

	int choice;

	while (true) {
		cout << "\n================ 立体化停车场管理系统 ================";
		cout << "\n1.人工输入车辆\t  2.随机生成车辆\t  3.文件读取车辆\t";
		cout << "\n4.车辆离开\t  5.查询状态\t  6.自动模拟\t  0.退出\t";
		cout << "\n请选择: ";
		cin >> choice;

		// 退出
		if (choice == 0) break;

		switch (choice) {

		case 1: { // 人工输入
			while (true) {
				Car newCar = InputManager::manualInputCar();
				ParkingSystem::parkSingleCar(newCar, ground, underground, northQueue, southQueue);
				cout << ">> 是否继续输入? (1:是 / 0:否): ";
				int c;
				cin >> c;
				if (c == 0) break;
			}
			break;
		}

		case 2: { // 随机生成
			int count = 0;
			cout << ">> 请输入需要生成的数量: ";
			cin >> count;

			if (count > 0) {
				for (int i = 0; i < count; i++) {
					Car newCar = InputManager::generateRandomCar();
					ParkingSystem::parkSingleCar(newCar, ground, underground, northQueue, southQueue);
				}
				cout << ">> 批量生成完成，共 " << count << " 辆。" << endl;
			}
			break;
		}

		case 3: { // 文件读取
			// 文件已打开
			if (inputFile.is_open()) {
				cout << ">> 当前已打开文件：" << filename << endl;
				if (inputFile.eof()) {
					cout << ">> 【提示】该文件上次已读完。" << endl;
				}
				cout << ">> 1.继续读取该文件  2.关闭并切换新文件" << endl;
				cout << ">> 请选择: ";
				int sub;
				cin >> sub;

				if (sub == 2) {
					inputFile.close();
					cout << ">> 文件已关闭。" << endl;
				}
			}

			// 打开文件
			if (!inputFile.is_open()) {
				cout << ">> 请输入文件名 (输入 0 取消): ";
				cin >> filename;

				if (strcmp(filename, "0") == 0) {
					cout << ">> 操作已取消。" << endl;
					break;
				}

				inputFile.clear();
				inputFile.open(filename);
				if (!inputFile.is_open()) {
					cout << ">> error: 无法打开文件，请检查路径。" << endl;
					break;
				}
				cout << ">> 文件打开成功！" << endl;
			}

			int count = 0;
			cout << ">> 请输入读取数量 (-1:读取剩余全部 / 0:取消): ";
			cin >> count;

			// 取消
			if (count == 0) {
				cout << ">> 操作已取消。" << endl;
				break;
			}

			int successCount = 0;
			Car newCar;

			// 读全部
			if (count == -1) {
				while (InputManager::readCarFromFile(inputFile, newCar)) {
					ParkingSystem::parkSingleCar(newCar, ground, underground, northQueue, southQueue);
					successCount++;
				}
				// 读完直接自动关闭
				cout << ">> 已读完文件所有内容，文件自动关闭。" << endl;
				inputFile.close();
			}
			// 读指定数量
			else if (count > 0) {
				for (int i = 0; i < count; i++) {
					if (InputManager::readCarFromFile(inputFile, newCar)) {
						ParkingSystem::parkSingleCar(newCar, ground, underground, northQueue, southQueue);
						successCount++;
					}
					else {
						cout << ">> 文件已读完 (不足 " << count << " 辆)。" << endl;
						inputFile.close();
						break;
					}
				}
			}
			else {
				cout << ">> error: 输入数量无效。" << endl;
			}

			cout << ">> 本次成功读取并处理 " << successCount << " 辆车。" << endl;
			break;
		}

		case 4: { // 车辆离开
			char leavePlate[20];
			int d, h, m;
			cout << "输入离开车牌: "; cin >> leavePlate;
			cout << "输入离开时间 (天 时 分): "; cin >> d >> h >> m;
			Time exitTime(d, h, m);

			Car tempCar;
			bool foundInPark = false;  // 在停车场里找到：需要缴费
			bool foundInQueue = false; // 在队列里找到

			// 在地上
			if (ground.removeCar(leavePlate, tempCar)) {
				foundInPark = true;
			}
			// 在地下
			else if (underground.popCar(leavePlate, tempCar)) {
				foundInPark = true;
			}
			// 在北口排队
			else if (northQueue.leaveQueue(leavePlate)) {
				foundInQueue = true;
				cout << ">> 车辆从【北口】队列中离开，未产生费用。" << endl;
			}
			// 在南口排队
			else if (southQueue.leaveQueue(leavePlate)) {
				foundInQueue = true;
				cout << ">> 车辆从【南口】队列中离开，未产生费用。" << endl;
			}

			if (foundInPark) {
				// 算钱
				ParkingSystem::processPayment(tempCar, exitTime);
				// 补位
				ParkingSystem::tryMoveFromQueue(ground, underground, northQueue, southQueue);
			}
			else if (!foundInQueue) {
				cout << ">> 未找到该车辆。" << endl;
			}
			break;
		}

		case 5: { // 查询状态
			cout << "\n------- 当前状态 -------" << endl;
			cout << "地上停车场: " << ground.getCount() << " / " << MAX_GROUND << endl;
			cout << "地下停车场: " << underground.getCount() << " / " << MAX_UNDERGROUND << endl;
			cout << "北口等待数: " << northQueue.getLength() << endl;
			cout << "南口等待数: " << southQueue.getLength() << endl;
			cout << "------------------------" << endl;
			break;
		}

		case 6: { // 自动模拟
			ParkingSystem::runDemoMode(ground, underground, northQueue, southQueue);
			break;
		}

		default:
			cout << ">> 输入无效指令。" << endl;
		}
	}

	return 0;
}

*/