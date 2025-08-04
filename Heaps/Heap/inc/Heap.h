#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <vector>

template<typename T>
class Heap {
    T *array;
    int arraySize{0};
    int currentIndex{0};
public:
    Heap<T>(int size);
    void printArray();
    void insert(T value);
    void remove();
private:
    void bubbleUp();
    int parentIndex(int index);
    void swap(int first, int second);
    static void swap(std::vector<T> *array, int first, int second);
    static void heapify(std::vector<T> *array, int index);
    void bubbleDown();
    bool isValidParent(int index);
    int findLargerChildIndex(int index);
    int leftChildIndex(int index);
    int rightChildIndex(int index);
    T leftChild(int index);
    T rightChild(int index);
    bool hasLeftChild(int index);
    bool hasRightChild(int index);
public:
    static void heapify(std::vector<T> *array);
    static void demoHeap();
    static void printVector(std::vector<T> array);
};

template<typename T>
Heap<T>::Heap(int size) : arraySize(size) {
    array = new T[size];
}

template<typename T>
void Heap<T>::printArray() {
    for(int i = 0; i < currentIndex; i++) {
        std::cout << array[i] <<std::endl;
    }
}

template<typename T>
void Heap<T>::insert(T value) {
    if(currentIndex == arraySize) {
        std::cout << "Tree already full" << std::endl;
        return;
    }
    array[currentIndex++] = value; // insert at currentIndex
    bubbleUp();
}

template<typename T>
void Heap<T>::bubbleUp() {
    int index = currentIndex - 1;
    while((index > 0) && (array[index] > array[parentIndex(index)])) {
        swap(index, parentIndex(index));
        index = parentIndex(index);
    }
}

template<typename T>
int Heap<T>::parentIndex(int index) {
    return (index - 1) / 2;
}

template<typename T>
void Heap<T>::swap(int first, int second) {
    T temp = array[first];
    array[first] = array[second];
    array[second] = temp;
}

template<typename T>
void Heap<T>::remove() {
    if(currentIndex == 0) {
        std::cout << "Empty Tree" <<std::endl;
        return;
    }
    std::cout << "Removed Item: " << array[0] << std::endl;
    array[0] = array[--currentIndex]; // insert at currentIndex
    bubbleDown();
}

template<typename T>
void Heap<T>::bubbleDown() {
    int index = 0;
    while(index < currentIndex && !isValidParent(index)) {
        int largerChildIndex = findLargerChildIndex(index);
        swap(index, largerChildIndex);
        index = largerChildIndex;
    }
}

template<typename T>
bool Heap<T>::isValidParent(int index) {
    if(!leftChild(index))
        return true;
    if(!rightChild(index))
        return array[index] >= leftChild(index);
    return array[index] >= leftChild(index) && array[index] >= rightChild(index);
}

template<typename T>
int Heap<T>::findLargerChildIndex(int index) {
    if(!hasLeftChild(index))
        return index;

    if(!hasRightChild(index))
        return leftChildIndex(index);

    return (leftChild(index) > rightChild(index)) ?
                            leftChildIndex(index) :
                            rightChildIndex(index);
}

template<typename T>
bool Heap<T>::hasLeftChild(int index) {
    return leftChildIndex(index) <= currentIndex;
}

template<typename T>
bool Heap<T>::hasRightChild(int index) {
    return rightChildIndex(index) <= currentIndex;
}

template<typename T>
T Heap<T>::leftChild(int index) {
    return array[leftChildIndex(index)];
}

template<typename T>
T Heap<T>::rightChild(int index) {
    return array[rightChildIndex(index)];
}

template<typename T>
int Heap<T>::leftChildIndex(int index) {
    return (index * 2 + 1);
}

template<typename T>
int Heap<T>::rightChildIndex(int index) {
    return (index * 2 + 2);
}

template<typename T>
void Heap<T>::swap(std::vector<T> *array, int first, int second) {
    T temp = array->at(first);
    array->at(first) = array->at(second);
    array->at(second) = temp;
}

template<typename T>
void Heap<T>::heapify(std::vector<T> *array) {
   int lastParentIndex = array->size();
   for(int i = lastParentIndex; i>=0; i--)
        heapify(array, i);
}

template<typename T>
void Heap<T>::heapify(std::vector<T> *array, int index) {
    int largerIndex = index;

    int leftIndex = index * 2 + 1;
    if(leftIndex < array->size() && array->at(leftIndex) > array->at(largerIndex))
        largerIndex = leftIndex;

    int rightIndex = index * 2 + 2;
    if(rightIndex < array->size() && array->at(rightIndex) > array->at(largerIndex))
        largerIndex = rightIndex;

    if(index == largerIndex)
        return;

    swap(array, index, largerIndex);
    heapify(array, largerIndex);
}

template<typename T>
void Heap<T>::printVector(std::vector<T> array) {
    for(auto arr : array)
        std::cout << arr << std::endl;
}

template<typename T>
void Heap<T>::demoHeap() {
    Heap<T> a(10);
    a.printArray();

    a.insert(42);
    a.insert(62);
    a.insert(12);
    a.insert(54);
    a.insert(11);
    a.insert(100);

    a.printArray();
    std::cout << std::endl;

    a.remove();
    a.printArray();

    a.remove();
    a.printArray();

    a.remove();
    a.printArray();

    a.remove();
    a.printArray();

    a.remove();
    a.printArray();

    a.remove();
    a.printArray();

    a.remove();
    a.printArray();

    std::vector<int> aVector = {5, 3, 8, 4, 1, 2};
    Heap<int>::heapify(&aVector);
    Heap<int>::printVector(aVector);
}


#endif
