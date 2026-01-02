#include "headers.h"

void iMan(int n, char *args[])
{
    if (n == 0)
    {
        printf("Invalid command!\n");
        return;
    }
    char command[MAX_L];
    strcpy(command, args[1]);
    struct addrinfo address;
    struct addrinfo *info;
    int sockfd;
    char buffer[16384];
    int bytes;
    memset(&address, 0, sizeof(address));
    address.ai_family = AF_UNSPEC;
    address.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(HOST, "http", &address, &info) != 0)
    {
        perror("Error resolving DNS!");
        exit(1);
    }
    sockfd = socket(info->ai_family, info->ai_socktype, info->ai_protocol);
    if (sockfd == -1)
    {
        perror("Error creating socket!");
        exit(1);
    }
    if (connect(sockfd, info->ai_addr, info->ai_addrlen) != 0)
    {
        perror("Error connecting to server!");
        exit(1);
    }
    snprintf(buffer, sizeof(buffer),
             "GET /?topic=%s&section=all HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n",
             command, HOST);

    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("Error sending GET request!");
        close(sockfd);
        freeaddrinfo(info);
        exit(1);
    }
    char html[16384];
    while ((bytes = recv(sockfd, buffer, sizeof(buffer) - 1, 0)) > 0)
    {
        buffer[bytes] = '\0';
        strcat(html, buffer);
    }
    if (strstr(html, "No matches for "))
    {
        printf("ERROR : No such command!\n");
        close(sockfd);
        freeaddrinfo(info);
        return;
    }
    if (!strstr(html, "NAME"))
    {
        printf("Connection Error : Please try again!\n");
        close(sockfd);
        freeaddrinfo(info);
        return;
    }
    int tag_1 = 0;
    int tag_2 = 0;
    char temp[512];
    char result[16384];
    for (int i = 0; i < strlen(html); i++)
    {
        temp[strlen(temp)] = html[i];
        if (html[i] == '<')
        {
            tag_1 = 1;
        }
        if (html[i] == '>')
        {
            tag_2 = 1;
        }
        if (html[i] == '\n' || i == strlen(html) - 1)
        {
            if (strstr(temp, "</html>"))
            {
                break;
            }
            if (!(tag_1 && tag_2) || strstr(temp, "HTTP") || strstr(temp, "Date") || strstr(temp, "Server") || strstr(temp, "Last-Modified") || strstr(temp, "Content-Length") || strstr(temp, "Content-Type"))
            {
                strcat(result, temp);
            }
            tag_1 = 0;
            tag_2 = 0;
            memset(temp, 0, sizeof(temp));
        }
    }
    printf("%s", result);
    close(sockfd);
    freeaddrinfo(info);
    return;
}