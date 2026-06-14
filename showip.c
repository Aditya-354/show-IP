#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char** argv) {
    struct addrinfo hints;
    struct addrinfo* res;
    struct addrinfo* p;
    int status;
    char ip_str[INET6_ADDRSTRLEN];

    if(argc != 2) {
        fprintf(stderr, "usage: showip hostname\n");
        return 1;
    }

    const char* hostname = argv[1];

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC; // Either ipv4 or ipv6
    hints.ai_socktype = SOCK_STREAM; // Use TCP

    if((status = getaddrinfo(hostname, NULL, &hints, &res)) != 0) {
        fprintf(stderr, "gai error: %s\n", gai_strerror(status));
        return 2;
    }

    printf("IP addresses for %s:\n\n", hostname);

    for(p = res; p != NULL; p = p->ai_next) {
        void* addr;
        char* ipver;
        struct sockaddr_in* ipv4;
        struct sockaddr_in6* ipv6;

        if(p->ai_family == AF_INET) {
            ipver = (char*) "IPv4";
            ipv4 = (struct sockaddr_in*) p->ai_addr;
            addr = &(ipv4->sin_addr);
        } else {
            ipver = (char*) "IPv6";
            ipv6 = (struct sockaddr_in6*) p->ai_addr;
            addr = &(ipv6->sin6_addr);
        }

        // convert the ip to a string and print it
        // "network" to "printable"
        inet_ntop(p->ai_family, addr, ip_str, sizeof ip_str);
        printf("  %s: %s\n", ipver, ip_str);
    }

    freeaddrinfo(res);

    // struct sockaddr sa;
    // struct sockaddr_in sa_in;
    // struct sockaddr_in6 sa_in6;
    // printf("size of struct sockaddr: %d\n", sizeof(sa.sa_data));
    // printf("size of struct sockaddr_in: %d\n", sizeof(sa_in.sin_addr));
    // printf("size of struct sockaddr_in6: %d\n", sizeof(sa_in6.sin6_addr));

    return 0;
}
