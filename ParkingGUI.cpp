//ParkingGUI.cpp
#define _CRT_SECURE_NO_WARNINGS
#include "ParkingGUI.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// 辅助函数：将std::string转换为LPCWSTR
LPCWSTR StringToLPCWSTR(const std::string& str) {
    int len = MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);
    wchar_t* wstr = new wchar_t[len];
    MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, wstr, len);
    return wstr;
}

// 辅助函数：获取文本宽度（宽字符版本）
int GetTextWidthW(const wchar_t* text, int height, const wchar_t* fontName) {
    LOGFONTW lf;
    memset(&lf, 0, sizeof(LOGFONTW));
    lf.lfHeight = height;
    wcscpy_s(lf.lfFaceName, fontName);
    HFONT hFont = CreateFontIndirectW(&lf);

    HWND hWnd = GetHWnd();
    HDC hDC = GetDC(hWnd);
    HFONT oldFont = (HFONT)SelectObject(hDC, hFont);

    SIZE size;
    GetTextExtentPoint32W(hDC, text, (int)wcslen(text), &size);

    SelectObject(hDC, oldFont);
    ReleaseDC(hWnd, hDC);
    DeleteObject(hFont);

    return size.cx;
}

// 辅助函数：获取文本高度
int GetTextHeightW(const wchar_t* text, int height, const wchar_t* fontName) {
    LOGFONTW lf;
    memset(&lf, 0, sizeof(LOGFONTW));
    lf.lfHeight = height;
    wcscpy_s(lf.lfFaceName, fontName);
    HFONT hFont = CreateFontIndirectW(&lf);

    HWND hWnd = GetHWnd();
    HDC hDC = GetDC(hWnd);
    HFONT oldFont = (HFONT)SelectObject(hDC, hFont);

    TEXTMETRIC tm;
    GetTextMetricsW(hDC, &tm);

    SelectObject(hDC, oldFont);
    ReleaseDC(hWnd, hDC);
    DeleteObject(hFont);

    return tm.tmHeight;
}

ParkingGUI::ParkingGUI() :
    groundCount(0),
    undergroundCount(0),
    northQueueCount(0),
    southQueueCount(0),
    totalVehicles(0),
    vehicleCounter(0)
{
    // 构造函数
}

//地上停车场的车辆显示数据
void ParkingGUI::setGroundCars(const std::vector<Car>& cars) {
    groundVehicles.clear();
    groundCount = static_cast<int>(cars.size());

    for (const auto& car : cars) {
        VehicleDisplay vd;
        vd.id = ++vehicleCounter;
        vd.color = RGB(50, 100, 150);
        vd.isWaiting = false;
        vd.isExiting = false;
        vd.type = "ground";
        vd.spotIndex = car.spotNumber;
        vd.plate = car.plate;
        vd.displayPlate = getShortPlate(car.plate);

        calculateSpotPosition(car.spotNumber, false, vd.x, vd.y);
        groundVehicles.push_back(vd);
    }
}

//地下停车场的车辆显示数据
void ParkingGUI::setUndergroundCars(const std::vector<Car>& cars) {
    undergroundVehicles.clear();
    undergroundCount = static_cast<int>(cars.size());

    for (size_t i = 0; i < cars.size(); i++) {
        VehicleDisplay vd;
        vd.id = ++vehicleCounter;
        vd.color = RGB(0, 0, 139); // 深蓝色
        vd.isWaiting = false;
        vd.isExiting = false;
        vd.type = "underground";
        vd.spotIndex = static_cast<int>(i);
        vd.plate = cars[i].plate;
        vd.displayPlate = getShortPlate(cars[i].plate);

        calculateSpotPosition(static_cast<int>(i), true, vd.x, vd.y);
        undergroundVehicles.push_back(vd);
    }
}

//北入口等待队列的车辆显示数据
void ParkingGUI::setNorthQueueCars(const std::vector<Car>& cars) {
    waitingNorthVehicles.clear();
    northQueueCount = static_cast<int>(cars.size());

    int laneX = GROUND_X + 50;
    int laneY = GROUND_Y - WAITING_LANE_Y_OFFSET;
    int laneWidth = PARK_WIDTH - 100;
    int maxCarsInLane = laneWidth / (CAR_WIDTH + 5);

    for (size_t i = 0; i < cars.size(); i++) {
        VehicleDisplay vd;
        vd.id = ++vehicleCounter;
        vd.color = RGB(100, 100, 200); // 蓝色
        vd.isWaiting = true;
        vd.isExiting = false;
        vd.type = "north_queue";
        vd.spotIndex = -1;
        vd.plate = cars[i].plate;
        vd.displayPlate = getShortPlate(cars[i].plate);

        if (i < static_cast<size_t>(maxCarsInLane)) {
            vd.x = laneX + (static_cast<int>(i) * (CAR_WIDTH + 5)) + CAR_WIDTH / 2;
        }
        else {
            vd.x = laneX + laneWidth - CAR_WIDTH / 2;
        }
        vd.y = laneY + WAITING_LANE_HEIGHT / 2;

        waitingNorthVehicles.push_back(vd);
    }
}

//南入口等待队列的车辆显示数据
void ParkingGUI::setSouthQueueCars(const std::vector<Car>& cars) {
    waitingSouthVehicles.clear();
    southQueueCount = static_cast<int>(cars.size());

    int laneX = GROUND_X + 50;
    int laneY = GROUND_Y + PARK_HEIGHT + WAITING_LANE_Y_OFFSET - WAITING_LANE_HEIGHT;
    int laneWidth = PARK_WIDTH - 100;
    int maxCarsInLane = laneWidth / (CAR_WIDTH + 5);

    for (size_t i = 0; i < cars.size(); i++) {
        VehicleDisplay vd;
        vd.id = ++vehicleCounter;
        vd.color = RGB(100, 100, 200); // 蓝色
        vd.isWaiting = true;
        vd.isExiting = false;
        vd.type = "south_queue";
        vd.spotIndex = -1;
        vd.plate = cars[i].plate;
        vd.displayPlate = getShortPlate(cars[i].plate);

        if (i < static_cast<size_t>(maxCarsInLane)) {
            vd.x = laneX + (static_cast<int>(i) * (CAR_WIDTH + 5)) + CAR_WIDTH / 2;
        }
        else {
            vd.x = laneX + laneWidth - CAR_WIDTH / 2;
        }
        vd.y = laneY + WAITING_LANE_HEIGHT / 2;

        waitingSouthVehicles.push_back(vd);
    }
}

//停车场统计信息
void ParkingGUI::setStats(int ground, int underground, int northQueue, int southQueue, int total) {
    groundCount = ground;
    undergroundCount = underground;
    northQueueCount = northQueue;
    southQueueCount = southQueue;
    totalVehicles = total;
}

//停车位的显示坐标
void ParkingGUI::calculateSpotPosition(int spotIndex, bool isUnderground, int& x, int& y) const {
    if (isUnderground) {
        int row = spotIndex / 5;
        int col = spotIndex % 5;
        int totalGridWidth = 5 * 75 - 15;    
        int totalGridHeight = 4 * 65 - 15;  
        int startX = UNDERGROUND_X + (PARK_WIDTH - totalGridWidth) / 2;
        int startY = UNDERGROUND_Y + (PARK_HEIGHT - totalGridHeight) / 2;
        x = startX + col * 75 + PARK_SPOT_WIDTH / 2;     
        y = startY + row * 65 + PARK_SPOT_HEIGHT / 2;    
    }
    else {
        int row = spotIndex / 5;
        int col = spotIndex % 5;
        int totalGridWidth = 5 * 75 - 15;   
        int totalGridHeight = 4 * 65 - 15;   
        int startX = GROUND_X + (PARK_WIDTH - totalGridWidth) / 2;
        int startY = GROUND_Y + (PARK_HEIGHT - totalGridHeight) / 2;
        x = startX + col * 75 + PARK_SPOT_WIDTH / 2;    
        y = startY + row * 65 + PARK_SPOT_HEIGHT / 2;    
    }
}

//车牌的简短显示形式
std::string ParkingGUI::getShortPlate(const std::string& plate) const {
    if (plate.length() <= 5) return plate;
    return plate.substr(plate.length() - 5); // 取后5位
}

//绘制停车场静态布局
void ParkingGUI::drawParkingLayout() {
    // 绘制地上停车场边框
    setfillcolor(RGB(240, 240, 240));
    setlinecolor(RGB(100, 100, 100));
    setlinestyle(PS_SOLID, 2); 
    fillrectangle(GROUND_X, GROUND_Y, GROUND_X + PARK_WIDTH, GROUND_Y + PARK_HEIGHT);
    rectangle(GROUND_X, GROUND_Y, GROUND_X + PARK_WIDTH, GROUND_Y + PARK_HEIGHT);

    // 绘制地上停车位网格
    setlinecolor(RGB(200, 200, 200));
    setlinestyle(PS_SOLID, 1);
    int totalGridWidth = 5 * 75 - 15;     
    int totalGridHeight = 4 * 65 - 15;   
    int startX = GROUND_X + (PARK_WIDTH - totalGridWidth) / 2;
    int startY = GROUND_Y + (PARK_HEIGHT - totalGridHeight) / 2;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 4; j++) {
            int x = startX + i * 75;      
            int y = startY + j * 65;      
            rectangle(x, y, x + PARK_SPOT_WIDTH, y + PARK_SPOT_HEIGHT);
        }
    }

    // 绘制地下停车场
    setfillcolor(RGB(220, 220, 240));
    setlinecolor(RGB(80, 80, 120));
    setlinestyle(PS_SOLID, 2);
    fillrectangle(UNDERGROUND_X, UNDERGROUND_Y, UNDERGROUND_X + PARK_WIDTH, UNDERGROUND_Y + PARK_HEIGHT);
    rectangle(UNDERGROUND_X, UNDERGROUND_Y, UNDERGROUND_X + PARK_WIDTH, UNDERGROUND_Y + PARK_HEIGHT);

    // 绘制地下停车位网格
    setlinecolor(RGB(150, 150, 190));
    setlinestyle(PS_SOLID, 1);
    int undergroundTotalGridWidth = 5 * 75 - 15;
    int undergroundTotalGridHeight = 4 * 65 - 15;
    int undergroundStartX = UNDERGROUND_X + (PARK_WIDTH - undergroundTotalGridWidth) / 2;
    int undergroundStartY = UNDERGROUND_Y + (PARK_HEIGHT - undergroundTotalGridHeight) / 2;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 4; j++) {
            int x = undergroundStartX + i * 75;
            int y = undergroundStartY + j * 65;
            rectangle(x, y, x + PARK_SPOT_WIDTH, y + PARK_SPOT_HEIGHT);
        }
    }
}

// 绘制所有车辆
void ParkingGUI::drawVehicles() {
    // 绘制等待中的车辆
    for (const auto& v : waitingNorthVehicles) {
        drawSingleVehicle(v);
    }
    for (const auto& v : waitingSouthVehicles) {
        drawSingleVehicle(v);
    }

    // 绘制已停放的车辆
    for (const auto& v : groundVehicles) {
        drawSingleVehicle(v);
    }
    for (const auto& v : undergroundVehicles) {
        drawSingleVehicle(v);
    }
}

//绘制单个车辆图标
void ParkingGUI::drawSingleVehicle(const VehicleDisplay& v) {
    // 设置车辆颜色
    COLORREF fillColor;
    COLORREF borderColor = BLACK;

    if (v.isWaiting) {
        fillColor = RGB(100, 200, 255);
        borderColor = RGB(0, 120, 200);
    }
    else if (v.isExiting) {
        fillColor = RGB(255, 150, 150);
        borderColor = RGB(200, 50, 50);
    }
    else if (v.type == "ground") {
        fillColor = RGB(120, 220, 120);
        borderColor = RGB(30, 120, 30);
    }
    else if (v.type == "underground") {
        fillColor = RGB(220, 170, 120);
        borderColor = RGB(180, 100, 30);
    }
    else {
        fillColor = RGB(220, 220, 220);
    }

    setfillcolor(fillColor);
    setlinecolor(borderColor);
    setlinestyle(PS_SOLID, 3);

    // 绘制车辆主体
    fillrectangle(v.x - CAR_WIDTH / 2, v.y - CAR_HEIGHT / 2,
        v.x + CAR_WIDTH / 2, v.y + CAR_HEIGHT / 2);
    rectangle(v.x - CAR_WIDTH / 2, v.y - CAR_HEIGHT / 2,
        v.x + CAR_WIDTH / 2, v.y + CAR_HEIGHT / 2);

    // 绘制车牌号 - 修正DC获取逻辑
    setbkmode(TRANSPARENT);
    settextcolor(BLACK);

    // 转换为宽字符
    wstring wplate = wstring(v.displayPlate.begin(), v.displayPlate.end());

    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 18;  // 字体放大到18，可按需调整
    wcscpy_s(lf.lfFaceName, L"宋体");
    lf.lfWeight = FW_BOLD;  // 加粗
    settextstyle(&lf);

    HWND hWnd = GetHWnd(); // 获取EasyX窗口句柄
    HDC hdc = GetDC(hWnd); // 通过窗口句柄获取DC
    HFONT hFont = CreateFontIndirectW(&lf);
    HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);

    // 精准获取文本尺寸
    SIZE textSize;
    GetTextExtentPoint32W(hdc, wplate.c_str(), (int)wplate.length(), &textSize);

    // 计算绝对居中坐标
    int textX = v.x - textSize.cx / 2;
    int textY = v.y - textSize.cy / 2;

    // 绘制车牌号
    outtextxy(textX, textY, wplate.c_str());

    // 还原资源，避免内存泄漏
    SelectObject(hdc, hOldFont);
    DeleteObject(hFont);
    ReleaseDC(hWnd, hdc); // 释放DC
}

//绘制固定不变的文本
void ParkingGUI::drawStaticText() {
    settextcolor(BLACK);
    setbkmode(TRANSPARENT);

    // 停车场标题：竖排，显示在图标左侧
    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 22;
    lf.lfWeight = FW_BOLD;
    wcscpy_s(lf.lfFaceName, L"宋体");
    settextstyle(&lf);

    // 地上停车场标题
    wstring groundTitle = L"地上停车场";
    int groundTitleX = GROUND_X - 60; 
    int groundTitleY = GROUND_Y + (PARK_HEIGHT - (groundTitle.size() * 25)) / 2;  

    // 逐个字符竖排绘制
    for (size_t i = 0; i < groundTitle.size(); i++) {
        wchar_t ch[2] = { groundTitle[i], L'\0' };
        outtextxy(groundTitleX, groundTitleY + i * 25, ch);
    }

    // 地下停车场标题
    wstring undergroundTitle = L"地下停车场";
    int undergroundTitleX = UNDERGROUND_X - 60;  
    int undergroundTitleY = UNDERGROUND_Y + (PARK_HEIGHT - (undergroundTitle.size() * 25)) / 2;  

    for (size_t i = 0; i < undergroundTitle.size(); i++) {
        wchar_t ch[2] = { undergroundTitle[i], L'\0' };
        outtextxy(undergroundTitleX, undergroundTitleY + i * 25, ch);
    }
}

//绘制动态更新的统计信息
void ParkingGUI::drawDynamicText() {
    settextcolor(BLACK);
    setbkmode(TRANSPARENT);

    // 设置文本样式
    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 18;
    wcscpy_s(lf.lfFaceName, L"宋体");
    settextstyle(&lf);

    // 清空动态文本区域
    setfillcolor(WHITE);

    // 北入口等待数量 
    int northTextX = GROUND_X - 40;  
    int northTextY = GROUND_Y -100;  

    wchar_t northText[50];
    swprintf_s(northText, L"北入口等待：%d 辆", northQueueCount);
    outtextxy(northTextX, northTextY, northText);

    // 南入口等待数量 
    int southTextX = GROUND_X - 40; 
    int southTextY = GROUND_Y + PARK_HEIGHT + 80;  

    wchar_t southText[50];
    swprintf_s(southText, L"南入口等待：%d 辆", southQueueCount);
    outtextxy(southTextX, southTextY, southText);

    // 操作说明右侧的停车数量显示 
    int infoRightX = 450;
    int infoRightY = SCREEN_HEIGHT - 180;  

    // 地上停车数量
    wchar_t groundText[50];
    swprintf_s(groundText, L"地上停车：%d / %d 辆", groundCount, GROUND_SPOTS_COUNT);

    outtextxy(infoRightX, infoRightY, groundText);

    // 地下停车数量 
    wchar_t undergroundText[50];
    swprintf_s(undergroundText, L"地下停车：%d / %d 辆", undergroundCount, UNDERGROUND_SPOTS_COUNT);
    outtextxy(infoRightX, infoRightY + 40, undergroundText);  

    // 显示总车辆数 
    lf.lfHeight = 22;
    lf.lfWeight = FW_BOLD;
    settextstyle(&lf);

    wchar_t totalText[50];
    swprintf_s(totalText, L"总车辆数：%d", totalVehicles);

    // 总车辆数
    int totalBoxX = SCREEN_WIDTH - 260;  
    int totalBoxY = 50; 

    // 居中显示
    int textWidth = GetTextWidthW(totalText, 22, L"宋体");
    outtextxy(totalBoxX + (220 - textWidth) / 2, totalBoxY + 10, totalText);
}

//绘制操作按钮面板
void ParkingGUI::drawButtonPanel() {
    int buttonX = BUTTON_PANEL_X;
    int buttonY = BUTTON_PANEL_Y;
    int buttonWidth = 180;    
    int buttonHeight = 55;     
    int buttonSpacing = 15;    

    // 修改按钮文字
    vector<pair<wstring, wstring>> buttons = {
        {L"人工进车", L"(按 1)"},
        {L"随机进车", L"(按 2)"},
        {L"文件读取", L"(按 3)"},
        {L"车辆离开", L"(按 4)"},
        {L"北口急事离开", L"(按 5)"},
        {L"南口急事离开", L"(按 6)"},
        {L"重置系统", L"(按 R)"},
        {L"退出程序", L"(按 ESC)"}
    };

    for (size_t i = 0; i < buttons.size(); i++) {
        int y = buttonY + i * (buttonHeight + buttonSpacing);

        // 按钮背景
        setfillcolor(RGB(235, 245, 255));
        setlinecolor(RGB(80, 120, 200));
        setlinestyle(PS_SOLID, 2);
        fillrectangle(buttonX, y, buttonX + buttonWidth, y + buttonHeight);
        rectangle(buttonX, y, buttonX + buttonWidth, y + buttonHeight);

        // 按钮文字
        settextcolor(RGB(30, 60, 150));

        LOGFONTW lf;
        gettextstyle(&lf);
        lf.lfHeight = 16;  
        lf.lfWeight = FW_BOLD; 
        wcscpy_s(lf.lfFaceName, L"宋体");
        settextstyle(&lf);

        setbkmode(TRANSPARENT);

        wstring buttonText = buttons[i].first + L"\n" + buttons[i].second;  
        int textWidth = GetTextWidthW(buttonText.c_str(), 16, L"宋体");

        // 计算多行文本的高度
        int lines = 2;  
        int lineHeight = 25;  

        // 绘制多行文本
        size_t pos = buttonText.find(L'\n');
        wstring line1 = buttonText.substr(0, pos);
        wstring line2 = buttonText.substr(pos + 1);

        int line1Width = GetTextWidthW(line1.c_str(), 16, L"宋体");
        int line2Width = GetTextWidthW(line2.c_str(), 16, L"宋体");

        // 居中显示每行文本
        outtextxy(buttonX + (buttonWidth - line1Width) / 2, y + 8, line1.c_str());
        outtextxy(buttonX + (buttonWidth - line2Width) / 2, y + 8 + lineHeight, line2.c_str());
    }
}

//弹出缴费信息窗口
void ParkingGUI::drawPaymentInfo(const Car& car) {
    // 绘制缴费信息窗口
    int windowX = 300;
    int windowY = 300;
    int windowWidth = 600;
    int windowHeight = 200;

    // 窗口背景
    setfillcolor(RGB(255, 255, 240));
    setlinecolor(RGB(100, 100, 100));
    fillrectangle(windowX, windowY, windowX + windowWidth, windowY + windowHeight);
    rectangle(windowX, windowY, windowX + windowWidth, windowY + windowHeight);

    settextcolor(BLACK);

    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 16;
    wcscpy_s(lf.lfFaceName, L"宋体");
    settextstyle(&lf);

    // 标题
    outtextxy(windowX + 50, windowY + 20, L"========== 缴费通知单 ==========");

    // 车牌号
    wchar_t plateText[100];
    swprintf_s(plateText, L"车牌号码: %hs", car.plate);
    outtextxy(windowX + 50, windowY + 50, plateText);

    // 停放位置
    wchar_t spotText[100];
    if (car.spotNumber == STATE_UNDERGROUND) {
        swprintf_s(spotText, L"停放位置: 地下停车场");
    }
    else {
        swprintf_s(spotText, L"停放位置: 地上停车场 %d 号位", car.spotNumber);
    }
    outtextxy(windowX + 50, windowY + 80, spotText);

    // 到达时间
    wchar_t arriveTime[100];
    swprintf_s(arriveTime, L"入场时间: 第%d天 %02d:%02d",
        car.arriveTime.day, car.arriveTime.hour, car.arriveTime.minute);
    outtextxy(windowX + 50, windowY + 110, arriveTime);

    // 离开时间
    wchar_t leaveTime[100];
    swprintf_s(leaveTime, L"出场时间: 第%d天 %02d:%02d",
        car.leaveTime.day, car.leaveTime.hour, car.leaveTime.minute);
    outtextxy(windowX + 50, windowY + 140, leaveTime);

    // 费用
    wchar_t costText[100];
    swprintf_s(costText, L"应付金额: %.2f 元", car.cost);
    outtextxy(windowX + 50, windowY + 170, costText);
}

//清空消息显示区域
void ParkingGUI::clearMessageArea() {
    setfillcolor(WHITE);
    fillrectangle(50, SCREEN_HEIGHT - 50, SCREEN_WIDTH - 50, SCREEN_HEIGHT - 20);
}