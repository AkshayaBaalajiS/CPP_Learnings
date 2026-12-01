#include <iostream>
#include <sys/socket.h>
#include <thread>
#include <chrono>
#include <netinet/in.h>

using namespace std;

char buffer[1024];

void threadFunc(int sockDes, sockaddr_in sockAddr)	
{
	std::cout<<"void thread() \n";
	socklen_t addrLen = sizeof(sockAddr);
	int clientDes = accept(sockDes, (struct sockaddr *)&sockAddr, &addrLen);

	if(clientDes<0)
	{
		cout<<"CLient des accept failed \n";
	}

	while(true)
	{
		std::cout<<"void thread() on while true \n";

		int sizeOfData =  recv(clientDes, buffer, sizeof(buffer), 0); // syncronous so it waits here undefinitely 
		std::cout<<"[DATA] buffer = " <<  buffer << std::endl;
		std::this_thread::sleep_for(std::chrono::milliseconds(3000));
	}
}

int main()
{
	cout<<"This is the code to understand thread in cpp \n";

	int sockDes = socket(AF_INET, SOCK_STREAM, 0);


	if(sockDes<0)
	{
		cout<<"Error on the socket creation \n";
	}

	sockaddr_in sockAddr;
	sockAddr.sin_port = htons(8080);
	sockAddr.sin_family = AF_INET;
	sockAddr.sin_addr.s_addr = INADDR_ANY;

	if(bind(sockDes, (struct sockaddr *)&sockAddr, sizeof(sockAddr)) < 0 )
	{
		cout<<"Socket bind failed \n";
	}

	if(listen(sockDes, 10)<0)
	{
		cout<<"Listen failed \n";
	}



	std::thread t1 = std::thread(threadFunc, sockDes, sockAddr);
	if(t1.joinable())
	{
		cout<<"JOin done for the thread \n";
		t1.join();
	}
}