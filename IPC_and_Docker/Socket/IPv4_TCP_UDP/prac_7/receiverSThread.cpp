#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <thread>
#include <netinet/in.h>

using namespace std;

void receiverFunction(int sockDesc, sockaddr_in sockAddr)
{
	cout<<"void receiverFunction(int sockDesc, sockaddr_in sockDesc)\n";
	
	socklen_t  sizee = sizeof(sockAddr);
	int clientDesc = accept(sockDesc, (struct sockaddr *)&sockAddr, &sizee);
	if(clientDesc<0)
	{
		cout<<"accept failed \n";
	}

	while(true)
	{
		auto startTime =  std::chrono::system_clock::now();

		char buffer[1024];
		int buffSize = recv(clientDesc, buffer, sizeof(buffer)-1, 0);
		std::cout<<"[DEBUG] size = " << buffSize << std::endl;
buffer[buffSize] = '\0';
		cout<<"[DEBUG] message = " << buffer << std::endl;

		std::this_thread::sleep_until(startTime+std::chrono::milliseconds(30));
	}
}

int main()
{
	cout<<"This is the code for the sender thread in cpp \n";

	int socketDes = socket(AF_INET, SOCK_STREAM, 0);

	sockaddr_in socketAddr ; 
	socketAddr.sin_port = htons(8080);
	socketAddr.sin_family = AF_INET;
	socketAddr.sin_addr.s_addr = INADDR_ANY;
		
	if(bind(socketDes, (struct sockaddr *)&socketAddr, sizeof(socketAddr) )<0)
	{
		cout<<"ERror on bind \n";
	}

	if(listen(socketDes, 10)<0)
	{
		cout<<"listen failed \n";
	}

	std::thread t1 = std::thread(receiverFunction, socketDes, socketAddr);
	if(t1.joinable())
	{
		t1.join();
	}

}