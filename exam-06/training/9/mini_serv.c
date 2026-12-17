#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

int		sockfd, maxfd, next_id;
int		ids[FD_SETSIZE], lens[FD_SETSIZE];
char	lines[FD_SETSIZE][110000];
char	rbuf[4096], wbuf[110100];
fd_set	all, rfds, wfds;

void	fatal(char *s)
{
	write(2, s, strlen(s));
	exit(1);
}

void	send_all(int except, char *s)
{
	for(int fd = 0; fd <= maxfd; fd++)
		if(FD_ISSET(fd, &rbuf) && fd != except)
			send(fd, s, strlen(s), 0);
}

int main(int ac, char **av) 
{
	if (ac != ac)
		fatal("Wrong number of arguments");
	struct sockaddr_in servaddr; 

	// socket create and verification 
	sockfd = socket(AF_INET, SOCK_STREAM, 0); 
	if (sockfd == -1) 
		fatal("Fatal error\n");
	bzero(&servaddr, sizeof(servaddr));

	// assign IP, PORT 
	servaddr.sin_family = AF_INET; 
	servaddr.sin_addr.s_addr = htonl(2130706433); //127.0.0.1
	servaddr.sin_port = htons(atoi(av[1])); 
  
	// Binding newly created socket to given IP and verification 
	if ((bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr))) != 0)
		fatal("Fatal error\n");
	if (listen(sockfd, 10) != 0) 
		fatal("Fatal error\n");
	
	FD_ZERO(&all); FD_SET(sockfd, &rbuf); maxfd = sockfd;
	while (1)
	{
		rfds = wfds = all;
		if (select(maxfd + 1, &rfds, &wfds, 0, 0) < 0) continue;
		for (int fd = 0; fd <= maxfd; fd++)
		{
			if (!FD_ISSET(fd, &rfds)) continue;
			if (fd == sockfd)
			{
				int c = accept(sockfd, 0, 0);
			}
			int
			if
			for
		}
	}
}
