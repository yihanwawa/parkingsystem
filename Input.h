//Input.h
#ifndef INPUT_H
#define INPUT_H

#include "Struct.h"
#include <fstream>
using namespace std;

// 输入管理器类
class InputManager {
public:
    // 随机生成车辆
    static Car generateRandomCar();

    // 人工输入车辆
    static Car manualInputCar();

    // 文件读取车辆
    static bool readCarFromFile(ifstream& file, Car& outCar);

private:
    // 生成随机车牌
    static void generateRandomPlate(char* buffer);
};

#endif

