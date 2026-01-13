#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string>

int main()
{
	int server_fd;
	struct sockaddr_in address;
	int opt = 1;
	int port = 8080;

	//create socket file descriptor
	if((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0 )
	{
		perror("socket failed");
		exit(EXIT_FAILURE);

	}

	//forcefully attach socket to the port
	if( setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
	{
		perror("setsockopt failed");
		exit(EXIT_FAILURE);

	}
	address.sin_family	= AF_INET;
	address.sin_addr.s_addr	= INADDR_ANY;
	address.sin_port	= htons(port);

	//bind the socket to the port
	if( bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0 )
	{
		perror("bind failed");
		exit(EXIT_FAILURE);

	}
	if( listen(server_fd, 3) <0 )
	{
		perror("listen failed");
		exit(EXIT_FAILURE);

	}

	while(true)
	{
		int new_socket;
		int addrlen = sizeof(address);
		if(( new_socket = accept(server_fd, (struct sockaddr *)&address,  (socklen_t*)&addrlen)) < 0 )
		{
			perror("accept failed");
			exit(EXIT_FAILURE);

		}

		//send HTTP response
		std::string http_response = "HTTP/1.1 200 OK\nContent-Type: text/plain\nContent-Length: 42\n\nYour basic microservice RestAPI is working";
		send( new_socket, http_response.c_str(), http_response.length(), 0 );

		//close the socket
		close(new_socket);

	}

	return 0;
}
