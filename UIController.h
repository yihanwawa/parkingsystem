#ifndef UICONTROLLER_H
#define UICONTROLLER_H

#include <string>
#include "ParkingSystem.h"
#include "ParkingGUI.h"
#include "Input.h"
#include <graphics.h>
#include <conio.h>
#include <Windows.h>

class UIController {
public:
    UIController();
    ~UIController();

    void initialize();
    void run();

private:
    // 核心组件
    ParkingSystem parkingSystem;
    ParkingGUI parkingGUI;

    // 状态枚举
    enum InputState {
        STATE_IDLE,
        STATE_SELECT_ENTRANCE,      // 选择入口状态
        STATE_INPUT_PLATE,          // 输入车牌状态
        STATE_SHOW_MESSAGE          // 显示消息状态
    };

    // 状态变量
    InputState currentState;
    bool running;
    std::string inputBuffer;
    std::string currentMessage;
    bool fromNorthSelected;         // 选择的入口方向
    std::string currentOperation;   // 当前操作类型
    std::string messageToShow;      // 要显示的消息
    bool showOkButton;              // 是否显示确定按钮

    // 对话框位置
    int dialogX, dialogY, dialogWidth, dialogHeight;

    // 事件处理
    void handleKeyboardEvent(int key);
    void handleMouseEvent(const MOUSEMSG& msg);

    // 功能处理
    void handleManualInput();
    void handleRandomInput();
    void handleFileInput();
    void handleCarExit();
    void handleQueueExit(bool northEntrance);
    void resetSystem();
    void processCarArrivalWithEntrance(bool fromNorth);
    void processManualCarArrival();

    // 辅助函数
    void updateDisplay();
    void showDialogMessage(const std::string& message, bool showOkBtn = false);
    void startInputDialog();
    void startEntranceSelection();
    void processInputChar(char ch);
    void finishInputDialog();
    void drawCurrentDialog();
    Time getCurrentTime() const;
    void returnToIdle();
    

    // 数据同步
    void syncDataToGUI();

    // 绘制函数
    void drawEntranceSelectionDialog();
    void drawPlateInputDialog();
    void drawMessageDialog();
    void drawDialogFrame();
    void drawButton(int x, int y, int width, int height, const std::string& text, bool highlight = false);
    bool isPointInButton(int px, int py, int bx, int by, int bw, int bh);
    
    // 车牌处理函数
    std::string formatPlate(const std::string& input);
    std::string getPlateSuffix(const std::string& fullPlate);
    bool isPlateMatch(const std::string& inputPlate, const std::string& storedPlate);

};

#endif