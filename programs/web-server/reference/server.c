#define _POSIX_C_SOURCE 200809L
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

int main(void) {
    int server,client,yes=1;
    struct sockaddr_in addr;
    char request[512];
    ssize_t n;
    static const char ok[]="HTTP/1.0 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 6\r\nConnection: close\r\n\r\nMINI!\n";
    static const char no[]="HTTP/1.0 404 Not Found\r\nContent-Length: 10\r\nConnection: close\r\n\r\nNOT FOUND\n";
    server=socket(AF_INET,SOCK_STREAM,0);if(server<0)return 1;
    setsockopt(server,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof yes);
    memset(&addr,0,sizeof addr);addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);addr.sin_port=htons(8080);
    if(bind(server,(struct sockaddr*)&addr,sizeof addr)<0||listen(server,1)<0){close(server);return 1;}
    client=accept(server,NULL,NULL);if(client<0){close(server);return 1;}
    n=read(client,request,sizeof request-1);
    if(n>0) {
        request[n]=0;
        if(!strncmp(request,"GET / HTTP/1.",13)) write(client,ok,sizeof ok-1);
        else write(client,no,sizeof no-1);
    }
    close(client);close(server);return 0;
}
