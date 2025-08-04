#include <iostream>
#include <future>
#include <thread>

using namespace std;

#define THREAD

void minIndexFunction(int* ar, int length, int startIndex, std::promise<int> pr) {
    int indexMinData{ 0 };
    int minData{ 2147483647 };
    for (int k = startIndex; k < length; k++)
    {
        if (minData > ar[k]) {
            minData = ar[k];
            indexMinData = k;
        }
    }
    pr.set_value(indexMinData);
}

void sort(int* ar, int length) {
    
    for (size_t i = 0; i < length; i++)
    {
        std::promise<int> pr;
        std::future<int> fu = pr.get_future();

        int minIndex{ 0 };

#ifdef THREAD
        std::thread t(minIndexFunction, ref(ar), length, i, move(pr));
        fu.wait();
        minIndex = fu.get();
        t.join();
#endif // THREAD

#ifndef THREAD
        std::future<void> res = std::async(minIndexFunction, ref(ar), length, i,  move(pr));
        fu.wait();
        minIndex = fu.get();
#endif // !THREAD

        if (minIndex != i) {
            int debugData{ 0 };
            debugData = ar[i];
            ar[i] = ar[minIndex];
            ar[minIndex] = debugData;
        }

    }

}


void printArray(int* ar, int length) {
    for (size_t i = 0; i < length; i++)
    {
        std::cout << ar[i] << " ";
    }std::cout << std::endl;
};


void fillArrayWithRandom(int* arr, size_t size, int minValue, int maxValue) {
    for (size_t i = 0; i < size; ++i) {
        arr[i] = minValue + rand() % (maxValue - minValue + 1);
    }
}

int main()
{
    int sizeAr = 10;
    int* ar = new int[sizeAr] {};

    fillArrayWithRandom(ar, sizeAr, -100, 100);
    std::cout << " Initial array: " << std::endl;
    printArray(ar, sizeAr);

    sort(ar, sizeAr);
    std::cout << " sorted array: " << std::endl;
    printArray(ar, sizeAr);



    delete[] ar;
}