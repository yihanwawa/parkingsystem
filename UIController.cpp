#define _CRT_SECURE_NO_WARNINGS

#include "UIController.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <cctype>
#include <algorithm>
#include <Windows.h>
#include <locale>
#include <codecvt>

using namespace std;

// 辅助函数：将std::string转换为wstring
wstring StringToWString(const string& str) {
    int len = MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);
    wchar_t* wstr = new wchar_t[len];
    MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, wstr, len);
    wstring result(wstr);
    delete[] wstr;
    return result;
}

UIController::UIController() :
    currentState(STATE_IDLE),
    running(true),
    fromNorthSelected(true),
    dialogX(0),
    dialogY(0),
    dialogWidth(400),
    dialogHeight(200),
    showOkButton(false)
{
    srand(static_cast<unsigned>(time(NULL)));
    currentMessage = "欢迎使用停车场管理系统！请按数字键1-6或点击按钮进行操作";
}

UIController::~UIController() {
    // 析构函数
}

void UIController::initialize() {
    // 初始化图形界面
    initgraph(SCREEN_WIDTH, SCREEN_HEIGHT);
    setbkcolor(WHITE);
    cleardevice();

    // 绘制初始界面
    updateDisplay();
}

void UIController::run() {
    BeginBatchDraw();

    while (running) {
        // 检查鼠标事件
        if (MouseHit()) {
            MOUSEMSG msg = GetMouseMsg();
            handleMouseEvent(msg);
        }

        // 检查键盘事件
        if (_kbhit()) {
            int key = _getch();
            handleKeyboardEvent(key);
        }

        // 更新显示
        updateDisplay();

        // 短暂延时
        Sleep(10);
    }

    EndBatchDraw();
    closegraph();
}

void UIController::handleKeyboardEvent(int key) {
    if (currentState == STATE_INPUT_PLATE) {
        processInputChar(static_cast<char>(key));
        return;
    }

    if (currentState == STATE_SHOW_MESSAGE) {
        if (key == 13 || key == 27 || key == ' ') { // Enter、ESC或空格返回
            returnToIdle();
        }
        return;
    }

    // 只有在空闲状态才响应快捷键
    if (currentState == STATE_IDLE) {
        char ch = static_cast<char>(key);

        switch (ch) {
        case '1':  // 人工进车
            currentOperation = "manual_arrival";
            startEntranceSelection();
            break;
        case '2':  // 随机进车
            handleRandomInput();
            break;
        case '3':  // 文件读取
            handleFileInput();
            break;
        case '4':  // 车辆离开
            currentOperation = "car_exit";
            startInputDialog();
            break;
        case '5':  // 北口急事离开
            currentOperation = "north_exit";
            startInputDialog();
            break;
        case '6':  // 南口急事离开
            currentOperation = "south_exit";
            startInputDialog();
            break;
        case 'r':  // 重置系统
        case 'R':
            resetSystem();
            break;
        case 27:   // ESC键退出
            running = false;
            break;
        }
    }
}

void UIController::handleMouseEvent(const MOUSEMSG& msg) {
    if (msg.uMsg == WM_LBUTTONDOWN) {
        int x = msg.x;
        int y = msg.y;

        // 处理对话框中的按钮点击
        if (currentState == STATE_SELECT_ENTRANCE) {
            // 北口按钮
            if (isPointInButton(x, y, dialogX + 50, dialogY + 100, 120, 40)) {
                fromNorthSelected = true;
                if (currentOperation == "manual_arrival") {
                    startInputDialog();
                }
            }
            // 南口按钮
            else if (isPointInButton(x, y, dialogX + 230, dialogY + 100, 120, 40)) {
                fromNorthSelected = false;
                if (currentOperation == "manual_arrival") {
                    startInputDialog();
                }
            }
            // 返回按钮
            else if (isPointInButton(x, y, dialogX + 150, dialogY + 150, 100, 40)) {
                returnToIdle();
            }
        }
        else if (currentState == STATE_INPUT_PLATE) {
            // 确认按钮
            if (isPointInButton(x, y, dialogX + 100, dialogY + 120, 80, 40)) {
                finishInputDialog();
            }
            // 返回按钮
            else if (isPointInButton(x, y, dialogX + 220, dialogY + 120, 80, 40)) {
                returnToIdle();
            }
        }
        else if (currentState == STATE_SHOW_MESSAGE) {
            // 确定按钮（如果有）
            if (showOkButton && isPointInButton(x, y, dialogX + 160, dialogY + 150, 80, 40)) {
                returnToIdle();
            }
        }
        else if (currentState == STATE_IDLE) {
            // 检查主界面按钮点击
            int buttonX = BUTTON_PANEL_X;
            int buttonY = BUTTON_PANEL_Y;
            int buttonWidth = 180;
            int buttonHeight = 55;
            int buttonSpacing = 15;

            // 对应数字键和字母键
            vector<pair<string, int>> buttons = {
                {"人工进车", '1'},
                {"随机进车", '2'},
                {"文件读取", '3'},
                {"车辆离开", '4'},
                {"北口急事离开", '5'},
                {"南口急事离开", '6'},
                {"重置系统", 'R'},
                {"退出程序", 27}
            };

            for (size_t i = 0; i < buttons.size(); i++) {
                int btnY = buttonY + i * (buttonHeight + buttonSpacing);
                if (x >= buttonX && x <= buttonX + buttonWidth &&
                    y >= btnY && y <= btnY + buttonHeight) {
                    // 发送对应的字符键
                    handleKeyboardEvent(buttons[i].second);
                    break;
                }
            }
        }
    }
}

void UIController::startEntranceSelection() {
    currentState = STATE_SELECT_ENTRANCE;
    dialogX = (SCREEN_WIDTH - dialogWidth) / 2;
    dialogY = (SCREEN_HEIGHT - dialogHeight) / 2;
}

void UIController::startInputDialog() {
    currentState = STATE_INPUT_PLATE;
    inputBuffer.clear();
    dialogX = (SCREEN_WIDTH - dialogWidth) / 2;
    dialogY = (SCREEN_HEIGHT - dialogHeight) / 2;
}

void UIController::processManualCarArrival() {
    if (inputBuffer.empty()) {
        showDialogMessage("车牌号不能为空！", true);
        return;
    }

    // 格式化车牌：添加"辽A-"前缀
    std::string formattedPlate = formatPlate(inputBuffer);

    // 获取当前时间作为到达时间
    Time currentTime = getCurrentTime();

    // 创建车辆
    Car newCar;
    newCar.setCar(formattedPlate.c_str(), currentTime.day, currentTime.hour, currentTime.minute);

    // 处理车辆到达
    bool success = parkingSystem.processCarArrival(newCar, fromNorthSelected);

    if (success) {
        stringstream ss;
        ss << "车辆 " << formattedPlate << " 已成功进入停车场\n";

        // 获取当前统计信息
        int groundCount = parkingSystem.getGroundOccupiedCount();
        int undergroundCount = parkingSystem.getUndergroundOccupiedCount();

        // 判断停放位置
        if (groundCount < GROUND_SPOTS_COUNT) {
            ss << "停放在地上停车场 " << groundCount << "/" << GROUND_SPOTS_COUNT << " 辆";
        }
        else if (undergroundCount < UNDERGROUND_SPOTS_COUNT) {
            ss << "地上停车场已满\n自动停入地下停车场 " << undergroundCount << "/" << UNDERGROUND_SPOTS_COUNT << " 辆";
        }
        else {
            ss << "地上、地下停车场已满\n";
            if (fromNorthSelected) {
                ss << "自动进入北口等待";
            }
            else {
                ss << "自动进入南口等待";
            }
        }

        showDialogMessage(ss.str(), true);
    }
    else {
        showDialogMessage("车辆 " + formattedPlate + " 进入失败，可能已存在相同车牌", true);
    }

    // 同步数据
    syncDataToGUI();
}

void UIController::handleRandomInput() {
    // 随机选择入口
    fromNorthSelected = (rand() % 2 == 0);

    // 生成随机车辆
    Car newCar = InputManager::generateRandomCar();

    // 处理车辆到达
    bool success = parkingSystem.processCarArrival(newCar, fromNorthSelected);

    if (success) {
        stringstream ss;
        ss << "随机车辆 " << string(newCar.plate) << " 已进入停车场\n";
        ss << (fromNorthSelected ? "从北口进入\n" : "从南口进入\n");

        // 获取当前统计信息
        int groundCount = parkingSystem.getGroundOccupiedCount();
        int undergroundCount = parkingSystem.getUndergroundOccupiedCount();

        // 判断停放位置
        if (groundCount <= GROUND_SPOTS_COUNT) {
            ss << "停放在地上停车场 " << groundCount << "/" << GROUND_SPOTS_COUNT << " 辆";
        }
        else if (undergroundCount <= UNDERGROUND_SPOTS_COUNT) {
            ss << "地上停车场已满\n自动停入地下停车场 " << undergroundCount << "/" << UNDERGROUND_SPOTS_COUNT << " 辆";
        }
        else {
            ss << "地上、地下停车场已满\n";
            if (fromNorthSelected) {
                ss << "自动进入北口等待";
            }
            else {
                ss << "自动进入南口等待";
            }
        }

        showDialogMessage(ss.str(), true);
    }
    else {
        showDialogMessage("随机车辆进入失败，停车场可能已满", true);
    }

    // 同步数据
    syncDataToGUI();
}

void UIController::handleFileInput() {
    ifstream inputFile("data.txt");
    if (!inputFile.is_open()) {
        showDialogMessage("无法打开文件 data.txt", true);
        return;
    }

    int count = 0;
    int successCount = 0;

    while (!inputFile.eof()) {
        Car newCar;
        if (InputManager::readCarFromFile(inputFile, newCar)) {
            count++;

            // 检查是否已满
            if (parkingSystem.getGroundOccupiedCount() >= GROUND_SPOTS_COUNT &&
                parkingSystem.getUndergroundOccupiedCount() >= UNDERGROUND_SPOTS_COUNT &&
                parkingSystem.getNorthQueueCount() > 5 &&
                parkingSystem.getSouthQueueCount() > 5) {
                break; // 停车场已满且队列较长，停止读取
            }

            // 随机选择入口
            bool fromNorth = (rand() % 2 == 0);

            if (parkingSystem.processCarArrival(newCar, fromNorth)) {
                successCount++;

                // 同步数据并更新显示
                syncDataToGUI();
                updateDisplay();
                FlushBatchDraw();

                // 短暂延时，可以看到逐辆车进入的效果
                Sleep(300);
            }
        }
    }

    inputFile.close();

    stringstream ss;
    ss << "从文件读取了 " << count << " 辆车\n";
    ss << "成功停入 " << successCount << " 辆";
    showDialogMessage(ss.str(), true);
}

void UIController::handleCarExit() {
    if (inputBuffer.empty()) {
        showDialogMessage("车牌号不能为空！", true);
        return;
    }

    // 格式化车牌
    std::string formattedPlate = formatPlate(inputBuffer);

    // 获取当前时间作为离开时间
    Time exitTime = getCurrentTime();

    // 处理车辆离开
    Car outCar;
    bool success = parkingSystem.processCarExit(formattedPlate, exitTime, outCar);

    if (success) {
        stringstream ss;
        ss << "车辆 " << formattedPlate << " 已离开\n";
        ss << "停车费用：" << outCar.cost << " 元\n";
        ss << "入场时间：" << outCar.arriveTime.day << "天 "
            << outCar.arriveTime.hour << ":" << outCar.arriveTime.minute << "\n";
        ss << "出场时间：" << outCar.leaveTime.day << "天 "
            << outCar.leaveTime.hour << ":" << outCar.leaveTime.minute;

        showDialogMessage(ss.str(), true);
    }
    else {
        showDialogMessage("未找到车牌号为 " + inputBuffer + " 的车辆", true);
    }

    // 同步数据
    syncDataToGUI();
}

void UIController::handleQueueExit(bool northEntrance) {
    if (inputBuffer.empty()) {
        showDialogMessage("车牌号不能为空！", true);
        return;
    }

    // 格式化车牌
    std::string formattedPlate = formatPlate(inputBuffer);

    // 从队列中移除
    bool success = parkingSystem.removeFromQueue(formattedPlate, northEntrance);

    if (success) {
        showDialogMessage("车辆 " + formattedPlate + " 已从" +
            (northEntrance ? "北入口" : "南入口") + "队列中移除", true);
    }
    else {
        showDialogMessage("未找到车牌号为 " + inputBuffer + " 的车辆", true);
    }

    // 同步数据
    syncDataToGUI();
}

void UIController::resetSystem() {
    parkingSystem.reset();
    syncDataToGUI();
    showDialogMessage("系统已重置\n所有车辆已清空", true);
}

void UIController::updateDisplay() {
    // 清除整个屏幕
    cleardevice();

    // 同步数据到GUI
    syncDataToGUI();

    // 重新绘制所有静态内容
    parkingGUI.drawParkingLayout();
    parkingGUI.drawStaticText();
    parkingGUI.drawButtonPanel();

    // 绘制车辆
    parkingGUI.drawVehicles();

    // 绘制动态文本（统计数据）
    parkingGUI.drawDynamicText();

    // 绘制当前对话框（如果有）
    if (currentState != STATE_IDLE) {
        drawCurrentDialog();
    }

    // 在左下角显示当前消息
    settextcolor(BLACK);
    setbkmode(TRANSPARENT);

    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 16;
    wcscpy_s(lf.lfFaceName, L"宋体");
    settextstyle(&lf);

    wstring wmsg = StringToWString(currentMessage);
    outtextxy(20, SCREEN_HEIGHT - 30, wmsg.c_str());

    FlushBatchDraw();
}

void UIController::showDialogMessage(const std::string& message, bool showOkBtn) {
    currentState = STATE_SHOW_MESSAGE;
    messageToShow = message;
    showOkButton = showOkBtn;
    dialogX = (SCREEN_WIDTH - dialogWidth) / 2;
    dialogY = (SCREEN_HEIGHT - dialogHeight) / 2;
}

void UIController::processInputChar(char ch) {
    if (ch == 13) { // Enter键
        finishInputDialog();
    }
    else if (ch == 8) { // Backspace键
        if (!inputBuffer.empty()) {
            inputBuffer.pop_back();
        }
    }
    else if (ch == 27) { // ESC键
        returnToIdle();
    }
    else if (isprint(ch) || ch < 0) { // 可打印字符或中文字符
        if (inputBuffer.length() < 20) { // 限制输入长度
            inputBuffer.push_back(ch);
        }
    }
}

void UIController::finishInputDialog() {
    if (currentState != STATE_INPUT_PLATE) return;

    if (inputBuffer.empty()) {
        showDialogMessage("请输入内容！", true);
        return;
    }

    if (currentOperation == "manual_arrival") {
        processManualCarArrival();
    }
    else if (currentOperation == "car_exit") {
        handleCarExit();
    }
    else if (currentOperation == "north_exit") {
        handleQueueExit(true);
    }
    else if (currentOperation == "south_exit") {
        handleQueueExit(false);
    }
}

void UIController::returnToIdle() {
    currentState = STATE_IDLE;
    inputBuffer.clear();
    currentOperation.clear();
    showOkButton = false;
    currentMessage = "欢迎使用停车场管理系统！请按数字键1-6或点击按钮进行操作";
}

Time UIController::getCurrentTime() const {
    // 模拟时间，使用0天和当前时间
    time_t now = time(0);
    tm* localTime = localtime(&now);
    return Time(0, localTime->tm_hour, localTime->tm_min);
}

void UIController::syncDataToGUI() {
    // 从ParkingSystem获取数据
    vector<Car> groundCars = parkingSystem.getGroundCars();
    vector<Car> undergroundCars = parkingSystem.getUndergroundCars();
    vector<Car> northQueueCars = parkingSystem.getNorthQueueCars();
    vector<Car> southQueueCars = parkingSystem.getSouthQueueCars();

    // 设置到GUI
    parkingGUI.setGroundCars(groundCars);
    parkingGUI.setUndergroundCars(undergroundCars);
    parkingGUI.setNorthQueueCars(northQueueCars);
    parkingGUI.setSouthQueueCars(southQueueCars);

    // 设置统计信息
    int groundCount = parkingSystem.getGroundOccupiedCount();
    int undergroundCount = parkingSystem.getUndergroundOccupiedCount();
    int northQueueCount = parkingSystem.getNorthQueueCount();
    int southQueueCount = parkingSystem.getSouthQueueCount();
    int totalCount = parkingSystem.getTotalVehicleCount();

    parkingGUI.setStats(groundCount, undergroundCount, northQueueCount, southQueueCount, totalCount);
}

void UIController::drawCurrentDialog() {
    if (currentState == STATE_SELECT_ENTRANCE) {
        drawEntranceSelectionDialog();
    }
    else if (currentState == STATE_INPUT_PLATE) {
        drawPlateInputDialog();
    }
    else if (currentState == STATE_SHOW_MESSAGE) {
        drawMessageDialog();
    }
}

void UIController::drawEntranceSelectionDialog() {
    // 绘制对话框阴影
    setfillcolor(RGB(200, 200, 200));
    fillrectangle(dialogX + 8, dialogY + 8, dialogX + dialogWidth + 8, dialogY + dialogHeight + 8);

    // 绘制对话框背景
    setfillcolor(RGB(245, 245, 255));
    setlinecolor(RGB(70, 70, 140));
    setlinestyle(PS_SOLID, 2);
    fillrectangle(dialogX, dialogY, dialogX + dialogWidth, dialogY + dialogHeight);
    rectangle(dialogX, dialogY, dialogX + dialogWidth, dialogY + dialogHeight);

    settextcolor(BLACK);
    setbkmode(TRANSPARENT);

    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 20;
    lf.lfWeight = FW_BOLD;
    wcscpy_s(lf.lfFaceName, L"宋体");
    settextstyle(&lf);

    // 标题
    wstring title = L"选择入口方向";
    int titleWidth = textwidth(title.c_str());
    outtextxy(dialogX + (dialogWidth - titleWidth) / 2, dialogY + 20, title.c_str());

    // 提示文字
    lf.lfHeight = 16;
    lf.lfWeight = FW_NORMAL;
    settextstyle(&lf);

    wstring prompt = L"请选择车辆进入的入口：";
    outtextxy(dialogX + 20, dialogY + 60, prompt.c_str());

    // 绘制按钮
    drawButton(dialogX + 50, dialogY + 100, 120, 40, "北口", fromNorthSelected);
    drawButton(dialogX + 230, dialogY + 100, 120, 40, "南口", !fromNorthSelected);
    drawButton(dialogX + 150, dialogY + 150, 100, 40, "返回");
}

void UIController::drawPlateInputDialog() {
    // 绘制对话框阴影
    setfillcolor(RGB(200, 200, 200));
    fillrectangle(dialogX + 8, dialogY + 8, dialogX + dialogWidth + 8, dialogY + dialogHeight + 8);

    // 绘制对话框背景
    setfillcolor(RGB(245, 245, 255));
    setlinecolor(RGB(70, 70, 140));
    setlinestyle(PS_SOLID, 2);
    fillrectangle(dialogX, dialogY, dialogX + dialogWidth, dialogY + dialogHeight);
    rectangle(dialogX, dialogY, dialogX + dialogWidth, dialogY + dialogHeight);

    settextcolor(BLACK);
    setbkmode(TRANSPARENT);

    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 20;
    lf.lfWeight = FW_BOLD;
    wcscpy_s(lf.lfFaceName, L"宋体");
    settextstyle(&lf);

    // 标题
    wstring title;
    if (currentOperation == "manual_arrival") {
        title = L"输入车牌号";
    }
    else if (currentOperation == "car_exit") {
        title = L"车辆离开";
    }
    else if (currentOperation == "north_exit") {
        title = L"北口急事离开";
    }
    else if (currentOperation == "south_exit") {
        title = L"南口急事离开";
    }

    int titleWidth = textwidth(title.c_str());
    outtextxy(dialogX + (dialogWidth - titleWidth) / 2, dialogY + 20, title.c_str());

    // 提示文字
    lf.lfHeight = 16;
    lf.lfWeight = FW_NORMAL;
    settextstyle(&lf);

    wstring prompt;
    if (currentOperation == "manual_arrival") {
        prompt = L"请输入车牌号（只需后5位，如88888）：";
    }
    else {
        prompt = L"请输入要离开的车牌号（只需后5位，如88888）：";
    }
    outtextxy(dialogX + 20, dialogY + 60, prompt.c_str());

    // 输入框
    setfillcolor(WHITE);
    setlinecolor(RGB(100, 100, 150));
    fillrectangle(dialogX + 20, dialogY + 85, dialogX + dialogWidth - 20, dialogY + 115);
    rectangle(dialogX + 20, dialogY + 85, dialogX + dialogWidth - 20, dialogY + 115);

    // 输入内容
    wstring winput = StringToWString(inputBuffer + "_");
    outtextxy(dialogX + 25, dialogY + 90, winput.c_str());

    // 绘制按钮
    drawButton(dialogX + 100, dialogY + 120, 80, 40, "确认");
    drawButton(dialogX + 220, dialogY + 120, 80, 40, "返回");
}

void UIController::drawMessageDialog() {
    // 绘制对话框阴影
    setfillcolor(RGB(200, 200, 200));
    fillrectangle(dialogX + 8, dialogY + 8, dialogX + dialogWidth + 8, dialogY + dialogHeight + 8);

    // 绘制对话框背景
    setfillcolor(RGB(245, 245, 255));
    setlinecolor(RGB(70, 70, 140));
    setlinestyle(PS_SOLID, 2);
    fillrectangle(dialogX, dialogY, dialogX + dialogWidth, dialogY + dialogHeight);
    rectangle(dialogX, dialogY, dialogX + dialogWidth, dialogY + dialogHeight);

    settextcolor(BLACK);
    setbkmode(TRANSPARENT);

    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 18;
    lf.lfWeight = FW_NORMAL;
    wcscpy_s(lf.lfFaceName, L"宋体");
    settextstyle(&lf);

    // 显示消息（支持多行）
    wstring wmessage = StringToWString(messageToShow);

    // 分割多行文本
    vector<wstring> lines;
    size_t start = 0;
    size_t end = wmessage.find(L'\n');

    while (end != wstring::npos) {
        lines.push_back(wmessage.substr(start, end - start));
        start = end + 1;
        end = wmessage.find(L'\n', start);
    }
    lines.push_back(wmessage.substr(start));

    // 绘制每一行
    for (size_t i = 0; i < lines.size(); i++) {
        int lineY = dialogY + 30 + static_cast<int>(i) * 25;
        outtextxy(dialogX + 20, lineY, lines[i].c_str());
    }

    // 绘制确定按钮（如果需要）
    if (showOkButton) {
        drawButton(dialogX + 160, dialogY + 150, 80, 40, "确定");
    }
}

void UIController::drawButton(int x, int y, int width, int height, const std::string& text, bool highlight) {
    // 按钮背景
    if (highlight) {
        setfillcolor(RGB(100, 150, 255));
        setlinecolor(RGB(50, 100, 200));
    }
    else {
        setfillcolor(RGB(200, 220, 255));
        setlinecolor(RGB(80, 120, 200));
    }

    setlinestyle(PS_SOLID, 2);
    fillrectangle(x, y, x + width, y + height);
    rectangle(x, y, x + width, y + height);

    // 按钮文字
    settextcolor(highlight ? WHITE : RGB(30, 60, 150));
    setbkmode(TRANSPARENT);

    LOGFONTW lf;
    gettextstyle(&lf);
    lf.lfHeight = 16;
    lf.lfWeight = FW_BOLD;
    wcscpy_s(lf.lfFaceName, L"宋体");
    settextstyle(&lf);

    wstring wtext = StringToWString(text);
    int textWidth = textwidth(wtext.c_str());
    int textHeight = textheight(wtext.c_str());

    outtextxy(x + (width - textWidth) / 2, y + (height - textHeight) / 2, wtext.c_str());
}

bool UIController::isPointInButton(int px, int py, int bx, int by, int bw, int bh) {
    return (px >= bx && px <= bx + bw && py >= by && py <= by + bh);
}

//车牌处理函数
// 将用户输入格式化为完整车牌
std::string UIController::formatPlate(const std::string& input) {
    std::string result = input;

    // 如果输入不是以"辽A-"开头，添加前缀
    if (input.find("辽A-") != 0) {
        // 检查是否已经是5位字符
        if (input.length() <= 5) {
            result = "辽A-" + input;
        }
        else {
            // 如果已经包含前缀，保持原样
            result = input;
        }
    }

    // 确保总长度不超过9个字符（辽A- + 5位）
    if (result.length() > 9) {
        result = result.substr(0, 9);
    }

    return result;
}

// 从完整车牌中提取后缀（后5位）
std::string UIController::getPlateSuffix(const std::string& fullPlate) {
    if (fullPlate.length() <= 4) {  // "辽A-"是4个字符
        return fullPlate;
    }

    // 返回"辽A-"之后的部分
    return fullPlate.substr(4);
}

// 比较两个车牌是否匹配（只比较后缀）
bool UIController::isPlateMatch(const std::string& inputPlate, const std::string& storedPlate) {
    std::string inputSuffix = getPlateSuffix(formatPlate(inputPlate));
    std::string storedSuffix = getPlateSuffix(storedPlate);

    // 不区分大小写比较
    if (inputSuffix.length() != storedSuffix.length()) {
        return false;
    }

    for (size_t i = 0; i < inputSuffix.length(); i++) {
        char inputChar = toupper(inputSuffix[i]);
        char storedChar = toupper(storedSuffix[i]);
        if (inputChar != storedChar) {
            return false;
        }
    }

    return true;
}