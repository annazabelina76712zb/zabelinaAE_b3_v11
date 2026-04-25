// Zabelina_b3_v11.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
int money = 1000;
CRITICAL_SECTION cs;
using namespace std;
int arr = 0;
DWORD WINAPI Func1(LPVOID)
{
	EnterCriticalSection(&cs);
	for (int i = 0; i < 50; i++)
	{
		money += 100;
		cout << "Пополнение счета (+100) " << money << endl;
		arr++;
	
	}
	LeaveCriticalSection(&cs);
    return 0;
}
DWORD WINAPI Func2(LPVOID)
{
	
	EnterCriticalSection(&cs);
	for (int i = 0; i < 50; i++)
	{
		if (money >= 100)
		{
			money -= 100;
			cout << "Снятие со счета (-100) " << money << endl;
			arr++;
		

		}
	
	}
	if (money == 0)
	{
		cout << "Счет равен нулю" << endl;
	}
	LeaveCriticalSection(&cs);
	return 0;
}
int main()
{
	setlocale(LC_ALL, "RU");
	InitializeCriticalSection(&cs);
	HANDLE thread1 = CreateThread(NULL, 0, Func1, NULL, 0, NULL);
	HANDLE thread2 = CreateThread(NULL, 0, Func2, NULL, 0, NULL);

	WaitForSingleObject(thread1, INFINITE);
	WaitForSingleObject(thread2, INFINITE);

	cout << "Итоговый баланс 100 операций: " << money << endl;
	cout << "Всего операций за программу: " << arr << endl;

	DeleteCriticalSection(&cs);
	CloseHandle(thread1);
	CloseHandle(thread2);

   
}


