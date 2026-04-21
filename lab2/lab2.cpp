#include<iostream>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<queue>
#include<chrono>

std::recursive_mutex rmtx;
std::queue<int> buffer;
std::mutex mtx;
std::mutex mtx2;
std::condition_variable cv;

const unsigned int maxBufferSize = 5;
bool finished = false;
int counter1 = 0;
int counter2 = 0;

void counter(int i) {
	if (i == 1) {
		counter1+=1;
	}
	if (i == 2) {
		counter2 += 1;
	}
}
void producer() {
	for (int i = 0; i < 20; ++i) {
		std::unique_lock<std::mutex>lock(mtx);
		cv.wait(lock, [] { return buffer.size() < maxBufferSize; });
		buffer.push(i);
		std::cout << "Производитель добавил: " << i << std::endl;
		lock.unlock();
		cv.notify_one();
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	{
		std::lock_guard<std::mutex>lock(mtx);
		finished = true;
	}
	cv.notify_all();
}
void consumer(int id) {
	while (true) {
		std::unique_lock<std::mutex>lock(mtx);
		cv.wait(lock, [] { return !buffer.empty() || finished; });
		if (!buffer.empty()) {
			int value = buffer.front();
			buffer.pop();
			std::cout << "Потребитель " << id << " получил: " << value << std::endl;
			std::cout << "Квадрат " << value << " равен: " << value*value << std::endl;
			if (id == 1) {
				counter1 += 1;
			}
			if (id == 2) {
				counter2 += 1;
			}
			lock.unlock();
			cv.notify_one();
			std::this_thread::sleep_for(std::chrono::milliseconds(150));
		} else if(finished) {
			break;
		}
	}
}

void recursiveFunction(int depth) {
	if (depth <= 0) return;
	std::lock_guard<std::recursive_mutex> lock(rmtx);
	std::cout << "Depth: " << depth << "\n";
	recursiveFunction(depth - 1);
}

/*void recursiveFunctionNo(int depth) {
	if (depth <= 0) return;
	mtx2.lock();
	std::cout << "Depth: " << depth << "\n";
	recursiveFunction(depth - 1);
	mtx.unlock();
}
*/

int main() {
	setlocale(LC_ALL, "");
	std::thread prod(producer);
	std::thread cons1(consumer, 1);
	std::thread cons2(consumer, 2);
	prod.join();
	cons1.join();
	cons2.join();
	std::cout << "Первый поток обработал " << counter1 << " задач" << std::endl;
	std::cout << "Второй поток обработал " << counter2 << " задач" << std::endl;
	recursiveFunction(3);
	
}