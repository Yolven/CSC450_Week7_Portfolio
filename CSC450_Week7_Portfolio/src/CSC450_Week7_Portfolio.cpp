//============================================================================
// Name        : CSC450_Week7_Portfolio.cpp
// Author      : Jacob Sullivan
//============================================================================

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
using namespace std;

//variables used by both threads
int number = 0;

//mutex
mutex thread_control;
condition_variable condition;

//function for increasing number
int increase_number(int& number) {

	thread_control.lock();

	if (number < 20) {

		while (number < 20) {

			number = number + 1;

			cout << number << endl;

		}

	}

	thread_control.unlock();

	condition.notify_all();

	return number;

}

//function for decreasing number
int decrease_number(int& number) {

	unique_lock<mutex> lock(thread_control);
	condition.wait(lock, [&]() { return number >= 20; });

	if (number >= 20) {

		while (number > 0) {

		number = number - 1;

		cout << number << endl;

	    }

	}

	return number;

}

int main() {

	//create and start thread for increasing number
	thread increase_thread(increase_number, ref(number));
	thread decrease_thread(decrease_number, ref(number));
	increase_thread.join();
	decrease_thread.join();

}
