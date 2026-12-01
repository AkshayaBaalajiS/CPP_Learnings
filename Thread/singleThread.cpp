#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

void threadFunc()
{
	std::cout<<"void thread() \n";
	while(true)
	{
		std::cout<<"void thread() on while true \n";
		std::this_thread::sleep_for(std::chrono::milliseconds(30));
	}
}

int main()
{
	cout<<"This is the code to understand thread in cpp \n";
	std::thread t1 = std::thread(threadFunc);
	if(t1.joinable())
	{
		cout<<"JOin done for the thread \n";
		t1.join();
	}
}