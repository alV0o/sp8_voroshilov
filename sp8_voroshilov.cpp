// sp8_voroshilov.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <random>

int GenerateRandom() {
    std::random_device rd;   // non-deterministic generator
    std::mt19937 gen(rd());
    int value = gen() % 10;
    if (value > 2) GenerateRandom();
    else return value;
}

volatile int array[50] = { 0 };
volatile int turtlesPlaces[10] = { 0 };

DWORD WINAPI Move(LPVOID turtleID) 
{
    int index = 0;


    while (true) {
        
        int value = GenerateRandom();

        if (array[index] == (int)turtleID) array[index] = 0;

        index += value;

        if (index >= 50) break;

        array[index] = (int)turtleID;

        Sleep(500);
    }

    for (int i = 0; i < 10; i++) {
        if (turtlesPlaces[i] == 0) {
            turtlesPlaces[i] = (int)turtleID;
            break;
        }
    }

    return 0;
}

int main()
{    
    HANDLE hThreads[10];
    DWORD IDThreads[10];

    for (int i = 0; i < 10; i++) {
        hThreads[i] = CreateThread(NULL, 0, Move, (void*)(i+1), 0, &IDThreads[i]);
        if (hThreads[i] == NULL) return GetLastError();
    }

    while (turtlesPlaces[9] ==0) {
        for (int i = 0; i < 50; i++) {
            std::cout << array[i] << " ";
        }

        Sleep(1000);
        system("cls");
    }

    for (int i = 0; i < 10; i++) {
        CloseHandle(hThreads[i]);
    }

    for (int i = 0; i < 10; i++) {
        std::cout << "place " << i+1 << " - turtle: " << turtlesPlaces[i] <<std::endl;
    }
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
