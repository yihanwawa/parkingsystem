//Queue.h
#ifndef WAITING_QUEUE_H
#define WAITING_QUEUE_H

#include "Struct.h"

// 链表节点定义
struct Node {
    Car data;
    Node* next;
};


class WaitingQueue {
private:
    Node* front; // 队头指针，用于出队
    Node* rear;  // 队尾指针，用于入队
    int length;  // 当前排队车辆数

public:
   
    WaitingQueue();  // 构造函数：初始化空队列
    ~WaitingQueue(); // 析构函数：释放链表内存

    void enqueue(Car car);      // 入队
    bool dequeue(Car& outCar);  // 出队

	bool leaveQueue(const char* plate); // 中途离开

    int getLength() const;  // 获取队列长度
	bool isEmpty() const;   // 检查是否为空
	bool hasCar(const char* plate) const;  // 检查某车是否在队列内

	Car getCar(int index) const; // 获取排在第index个车辆信息
};

#endif