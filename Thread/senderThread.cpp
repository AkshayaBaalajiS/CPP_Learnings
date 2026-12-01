#include <iostream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <thread>
#include <chrono>
#include <unistd.h>
#include <netinet/in.h>

using namespace std;

char buffer[1024];

void threadFunc(int sockDes, sockaddr_in sockAddr)	
{
	std::cout<<"void thread() \n";
	// int clientDes = accept(sockDes, (struct sockaddr *)&sockAddr, (socklen_t*)&sockAddr);
	if(connect(sockDes, (struct sockaddr *)&sockAddr, sizeof(sockAddr))<0)
	{
		cout<<"COnnect failed \n";
	}


	while(true)
	{
		std::cout<<"void thread() on while true \n";

		const std::string message = "Hello from the C++ sender socket!";
	    ssize_t bytesSent = send(sockDes, message.c_str(), message.length(), 0);
	    
	    if (bytesSent < 0) {
	        std::cerr << "Error: Failed to send data.\n";
	    } else {
	        std::cout << "Successfully sent " << bytesSent << " bytes to the server.\n";
	    }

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

	if (inet_pton(AF_INET, "127.0.0.1", &sockAddr.sin_addr) <= 0) {
        std::cerr << "Error: Invalid address or address not supported.\n";
        close(sockDes);
    }

	std::thread t1 = std::thread(threadFunc, sockDes, sockAddr);
	if(t1.joinable())
	{
		cout<<"JOin done for the thread \n";
		t1.join();
	}
}