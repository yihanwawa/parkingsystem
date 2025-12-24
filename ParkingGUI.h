//ParkingGUI.h
#ifndef PARKINGGUI_H
#define PARKINGGUI_H

#include <vector>
#include <string>
#include "Struct.h"
#include <graphics.h>

// 屏幕尺寸
const int SCREEN_WIDTH = 1500;     
const int SCREEN_HEIGHT =900;   

// 车场位置和尺寸
const int GROUND_X = 100;         
const int GROUND_Y = 250;   
const int UNDERGROUND_X = 700;
const int UNDERGROUND_Y = 250;
const int PARK_WIDTH = 400;      
const int PARK_HEIGHT = 300;      

// 等待车道
const int WAITING_LANE_Y_OFFSET = 70;   
const int WAITING_LANE_HEIGHT = 45;      

// 车辆尺寸
const int CAR_WIDTH = 55;       
const int CAR_HEIGHT = 40;        

// 停车位尺寸
const int PARK_SPOT_WIDTH = 65;    
const int PARK_SPOT_HEIGHT = 55;   

// 停车位数量
const int GROUND_SPOTS_COUNT = 20;
const int UNDERGROUND_SPOTS_COUNT = 20;

// 按钮面板位置和间距
const int BUTTON_PANEL_X = 1200;   
const int BUTTON_PANEL_Y = 250;    

struct VehicleDisplay {
    int id = 0;
    COLORREF color = RGB(0, 0, 0);
    bool isWaiting = false;
    bool isExiting = false;
    int spotIndex = -1;
    int x = 0;
    int y = 0;
    std::string type;
    std::string plate;
    std::string displayPlate;
};

class ParkingGUI {
public:
    ParkingGUI();

    // 设置数据
    void setGroundCars(const std::vector<Car>& cars);
    void setUndergroundCars(const std::vector<Car>& cars);
    void setNorthQueueCars(const std::vector<Car>& cars);
    void setSouthQueueCars(const std::vector<Car>& cars);
    void setStats(int ground, int underground, int northQueue, int southQueue, int total);

    // 绘制函数
    void drawParkingLayout();
    void drawVehicles();
    void drawStaticText();
    void drawDynamicText();
    void drawButtonPanel();
    void drawPaymentInfo(const Car& car);
    void clearMessageArea();

private:
    // 车辆显示数据
    std::vector<VehicleDisplay> groundVehicles;
    std::vector<VehicleDisplay> undergroundVehicles;
    std::vector<VehicleDisplay> waitingNorthVehicles;
    std::vector<VehicleDisplay> waitingSouthVehicles;

    // 统计数据
    int groundCount;
    int undergroundCount;
    int northQueueCount;
    int southQueueCount;
    int totalVehicles;

    // 辅助变量
    int vehicleCounter;

    // 辅助函数
    void calculateSpotPosition(int spotIndex, bool isUnderground, int& x, int& y) const;
    std::string getShortPlate(const std::string& plate) const;
    void drawSingleVehicle(const VehicleDisplay& v);
};

#endif