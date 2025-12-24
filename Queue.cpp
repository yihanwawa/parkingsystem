//Queue.cpp
#define _CRT_SECURE_NO_WARNINGS
#include "Queue.h"
#include <iostream>
#include <cstring>

using namespace std;


// 构造函数
WaitingQueue::WaitingQueue() {
    front = nullptr;
    rear = nullptr;
    length = 0;
}

// 析构函数
WaitingQueue::~WaitingQueue() {
    Car temp;
    // 不断出队直到队列为空
    while (!isEmpty()) {
        dequeue(temp);
    }
}

// 入队
void WaitingQueue::enqueue(Car car) {
    // 检查是否已在队列中
    Node* p = front;
    while (p != nullptr) {
        if (strcmp(p->data.plate, car.plate) == 0) {
            return; // 已在队列中，直接返回，忽略这次入队
        }
        p = p->next;
    }

    Node* newNode = new Node;
    newNode->data = car;
    newNode->next = nullptr;

    if (isEmpty()) {
        // 如果是空队列，头尾都指向新节点
        front = rear = newNode;
    }
    else {
        // 否则接在尾部，并更新尾指针
        rear->next = newNode;
        rear = newNode;
    }
    length++;
}

// 出队
bool WaitingQueue::dequeue(Car& outCar) {
    if (isEmpty()) return false;

    Node* temp = front;
    outCar = temp->data; // 将数据传出
    front = front->next; // 头指针后移

    delete temp; // 释放原头节点内存
    length--;

    // 如果队列变空，将rear置空
    if (front == nullptr) {
        rear = nullptr;
    }
    return true;
}

// 中途离开
bool WaitingQueue::leaveQueue(const char* plate) {
    if (isEmpty()) return false;

    // 情况1：如果要离开的是头节点
    if (strcmp(front->data.plate, plate) == 0) {
        Car temp;
        return dequeue(temp); // 直接调用出队逻辑
    }

    // 情况2：查找中间或尾节点
    Node* prev = front;
    Node* current = front->next;

    while (current != nullptr) {
        if (strcmp(current->data.plate, plate) == 0) {
            // 找到目标节点，将前一个节点的next指向当前节点的next
            prev->next = current->next;

            // 特殊处理：如果删除的是尾节点，需要更新rear指针指向prev
            if (current == rear) {
                rear = prev;
            }

            delete current;
            length--;
            return true;
        }
        // 继续向后遍历
        prev = current;
        current = current->next;
    }

    // 遍历结束仍未找到车辆
    return false;
}

// 获取队列长度
int WaitingQueue::getLength() const {
    return length;
}

// 判断队列是否为空
bool WaitingQueue::isEmpty() const {
    return length == 0;
}

// 检查某车是否在队列内
bool WaitingQueue::hasCar(const char* plate) const {
    Node* p = front;
    while (p != nullptr) {
        if (strcmp(p->data.plate, plate) == 0) return true;
        p = p->next;
    }
    return false;
}

// 获取第i个节点的数据
Car WaitingQueue::getCar(int index) const {
    if (index < 0 || index >= length) {
        return Car(); // 返回空Car
    }

    Node* current = front;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
}