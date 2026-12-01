#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <thread>
#include <netinet/in.h>

using namespace std;

void senderFunction(int sockDesc, sockaddr_in sockAddr)
{
	cout<<"void senderFunction(int sockDesc, sockaddr_in sockDesc)\n";
	
	socklen_t  sizee = sizeof(sockAddr);
	int clientDesc = connect(sockDesc, (struct sockaddr *)&sockAddr, sizeof(sockAddr));
	if(clientDesc<0)
	{
		cout<<"accept failed \n";
	}

	while(true)
	{
		auto startTime =  std::chrono::system_clock::now();

		// string_view  avoid heal allocation and uses compile time allocation 
		constexpr std::string_view strr = "DATA PASSED"; 
		int buffSize = send(sockDesc, strr.data(), sizeof(strr), 0);
		cout<<"[DEBUG] message sent = "<< strr << std::endl;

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
	// socketAddr.sin_addr.s_addr = INADDR_ANY;
	inet_pton(AF_INET, "127.0.0.1", &socketAddr.sin_addr.s_addr);
		
	

	std::thread t1 = std::thread(senderFunction, socketDes, socketAddr);
	if(t1.joinable())
	{
		t1.join();
	}

}