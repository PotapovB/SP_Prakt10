#include <iostream>
#include <windows.h>
#include <conio.h>

using namespace std;

volatile int iterations[4] = { 0 };

DWORD WINAPI CounterThread(LPVOID lpParam) {
    long long my_count = 0;
    while (true) {
        my_count++;
        iterations[0]++;
    }
    return 0;
}

DWORD WINAPI FibonacciThread() {
	long long current = 1;
	long long previous = 0;
	while (true) {
		current += previous;
		previous = current - previous;
		iterations[1]++;
	}
}

DWORD WINAPI FactorialThread() {
    long factorial = 0;
	while (true) {
		long memory_factorial = factorial;
		long answer = 1;
		while (memory_factorial >= 1) {
			answer *= memory_factorial;
			memory_factorial--;
			iterations[2]++;
		}
		factorial++;
	}
	return 0;
}

DWORD WINAPI LoaderThread(LPVOID lpParam) {
	long long counter = 0;
	long long multiplicator = 0;
	while (true) {
		counter++;
		multiplicator++;
		iterations[3]++;
	}
    return 0;
}


int main() {
    setlocale(LC_ALL, "RU-ru");

	HANDLE hThreads[4];
	DWORD IDThreads[4];

	hThreads[0] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)CounterThread, NULL, NULL, &IDThreads[0]);
	hThreads[1] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)FibonacciThread, NULL, NULL, &IDThreads[1]);
	hThreads[2] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)FactorialThread, NULL, NULL, &IDThreads[2]);

	if (hThreads[0] == NULL || hThreads[1] == NULL || hThreads[2] == NULL)
		return GetLastError();

	SetThreadPriority(hThreads[0], THREAD_PRIORITY_LOWEST);
	SetThreadPriority(hThreads[1], THREAD_PRIORITY_BELOW_NORMAL);
	SetThreadPriority(hThreads[2], THREAD_PRIORITY_HIGHEST);

	bool isPressedSwitch = false;
	int id = 0;
	long long memory[4] = { 0 };
	bool isLoaderStarted = false;
	int timeLoader = 0;

	bool running = true;
	while (running) {
		cout << "Счётчик - " << iterations[0] << endl << "Фибоначчи - " << iterations[1] << endl << "Факториал - " << iterations[2] << endl;

		if (isLoaderStarted) cout << "Нагрузчик - " << iterations[3] << endl;

		cout << "Приоритет счётчика - " << GetThreadPriority(hThreads[0]) << "; Итераций: " << iterations[0] - memory[0] << endl;
		cout << "Приоритет Фибоначчи - " << GetThreadPriority(hThreads[1]) << "; Итераций: " << iterations[1] - memory[1] << endl;
		cout << "Приоритет факториала - " << GetThreadPriority(hThreads[2]) << "; Итераций: " << iterations[2] - memory[2] << endl;

		if (isLoaderStarted) cout << "Приоритет нагрузчика - " << GetThreadPriority(hThreads[3]) << "; Итераций: " << iterations[3] - memory[3] << endl;

		memory[0] = iterations[0];
		memory[1] = iterations[1];
		memory[2] = iterations[2];
		memory[3] = iterations[3];

		cout << "-------------" << endl;

		if (isPressedSwitch == false) {
			cout << "[1] - Поменять Приоритет счётчика" << endl;
			cout << "[2] - Поменять Приоритет Фибоначчи" << endl;
			cout << "[3] - Поменять Приоритет факториала" << endl;
			cout << "[X] - Выход" << endl;
			if (isLoaderStarted == false) cout << "[4] - Запустить нагрузчик" << endl;
		}
		if (isPressedSwitch) {
			if (id == 0) cout << "Приоритет счётчика - " << GetThreadPriority(hThreads[0]) << endl;
			else if (id == 1) cout << "Приоритет Фибоначчи - " << GetThreadPriority(hThreads[1]) << endl;
			else if (id == 2) cout << "Приоритет факториала - " << GetThreadPriority(hThreads[2]) << endl;
			cout << "[1] - Idle\n" << "[2] - Lowest\n" << "[3] - Below Normal\n" << "[4] - Normal\n" << "[5] - Above Normal\n" << "[6] - Highest\n" << "[7] - Time Critical\n" << "[8] - Back\n" << endl;
		}

		if (timeLoader == 10)
			SetThreadPriority(hThreads[3], THREAD_PRIORITY_NORMAL);

		if (_kbhit() != 0)
		{
			if (isPressedSwitch == false)
			{
				switch (_getch()) {
				case '1':
					id = 0;
					isPressedSwitch = true;
					break;
				case '2':
					id = 1;
					isPressedSwitch = true;
					break;
				case '3':
					id = 2;
					isPressedSwitch = true;
					break;
				case '4':
					if (isLoaderStarted == false) {
						hThreads[3] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)LoaderThread, NULL, NULL, &IDThreads[3]);
						isLoaderStarted = true;
						SetThreadPriority(hThreads[3], THREAD_PRIORITY_TIME_CRITICAL);
					}
					break;
				case 'x': case 'X':
					running = false;
					break;
				}
			}
			else
			{
				switch (_getch()) {
				case '1':
					SetThreadPriority(hThreads[id], THREAD_PRIORITY_IDLE);
					break;
				case '2':
					SetThreadPriority(hThreads[id], THREAD_PRIORITY_LOWEST);
					break;
				case '3':
					SetThreadPriority(hThreads[id], THREAD_PRIORITY_BELOW_NORMAL);
					break;
				case '4':
					SetThreadPriority(hThreads[id], THREAD_PRIORITY_NORMAL);
					break;
				case '5':
					SetThreadPriority(hThreads[id], THREAD_PRIORITY_ABOVE_NORMAL);
					break;
				case '6':
					SetThreadPriority(hThreads[id], THREAD_PRIORITY_HIGHEST);
					break;
				case '7':
					SetThreadPriority(hThreads[id], THREAD_PRIORITY_TIME_CRITICAL);
					break;
				case '8':
					isPressedSwitch = false;
					id = 0;
					break;
				}
			}
		}


		if (isLoaderStarted)
			timeLoader++;

		Sleep(500);
		system("cls");
	}

	for (int i = 0; i < 4; ++i) {
		if (hThreads[i] != NULL) {
			TerminateThread(hThreads[i], 0);
		}
		CloseHandle(hThreads[i]);
	}

	return 0;
}