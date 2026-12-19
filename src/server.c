/*
    stream - A simple HTTP/TCP server written in C.
    Copyright (C) 2026  KaoKsn

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#define _POSIX_C_SOURCE 200809L

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <limits.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "../include/helper.h"
#include "../include/metadata.h"

void print_usage(char *name) {
    printf("Usage: %s port hostname\n", name);
    return;
}

int parse_port(char *str, uint16_t *port) {
    /*
     Use the helper function to parse the user input to an unsigned long. If
     successful, validate and assign the value.
     */
    unsigned long value = 0;
    enum parse_status status = convert(str, 10, &value);

    if (status != PARSE_OK) {
        return 2;
    }
    // Validate port number.
    if (value < 1 || value > 65535)
        return 1;
    *port = (uint16_t)value;
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 3) {
        print_usage(argv[0]);
        return 1;
    }

    char *bind_addr = "127.0.0.1";
    if (argc > 2)
        bind_addr = argv[2];

    uint16_t port;
    if (parse_port(argv[1], &port)) {
        fprintf(stderr, "Invalid Port Number\n");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server;
    socklen_t server_socklen = sizeof(server);
    memset(&server, 0, server_socklen);

    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    // 1 => valid, 0 => invalid addr for AF, -1 => error
    int result = inet_pton(AF_INET, bind_addr, &server.sin_addr);

    if (result == 0) {
        fprintf(stderr, "Invalid IPv4 Address: %s\n", bind_addr);
        return EXIT_FAILURE;
    } else if (result == -1) {
        perror("inet_pton");
        return 2;
    }

    printf("`%s` Copyright (C) %d  `%s`\n", PROGRAM_NAME, YEAR, AUTHOR);

    int s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (s < 0) {
        perror("socket");
        return 2;
    }

    int reuse = 1;
    if (setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof reuse) < 0) {
        perror("setsockopt");
        close(s);
        return 3;
    }

    if (bind(s, (struct sockaddr *)&server, server_socklen) < 0) {
        perror("bind");
        close(s);
        return 4;
    }

    int backlog = 10;
    if (listen(s, backlog) == -1) {
        perror("listen");
        close(s);
        return 5;
    }

    printf("Accepting connections at %s:%" PRIu16 "..\n", bind_addr, port);
    while (1) {
        struct sockaddr_in client;
        socklen_t client_socklen = sizeof(client);

        int c = accept(s, (struct sockaddr *)&client, &client_socklen);

        if (c < 0) {
            if (errno == EINTR)
                continue;
            perror("accept");
            continue;
        }

        char ip[INET_ADDRSTRLEN] = {0};

        if (inet_ntop(AF_INET, &client.sin_addr, ip, sizeof(ip)) == NULL) {
            perror("inet_ntop");
            close(c);
            continue;
        }

        printf("%s:%" PRIu16 "\n", ip, ntohs(client.sin_port));

        size_t buf_size = 2048;
        char *buf = calloc(buf_size, sizeof(char));

        if (buf == NULL) {
            perror("calloc");
            close(c);
            continue;
        }

        // Process the request.
        // Currently the we will read only until we encounter a newline char.
        char request[2048] = {0};
        size_t request_len = 0;
        int request_complete = 0;
        while (request_len < sizeof(request) - 1) {
            size_t available = sizeof(request) - request_len - 1;

            ssize_t bytes_read = recv(c, request + request_len, available, 0);

            if (bytes_read == 0) {
                fprintf(stderr, "Peer closed its sending direction\n");
                break;
            } else if (bytes_read < 0) {
                if (errno == EINTR)
                    continue;
                perror("recv");
                break;
            }
            request_len += (size_t)bytes_read;
            request[request_len] = '\0';

            if (strstr(request, "\r\n\r\n") != NULL) {
                request_complete = 1;
                break;
            }
        }
        if (request_complete == 0) {
            fprintf(stderr, "Incomplete or oversized request headers\n");
            close(c);
            free(buf);
            continue;
        }

        // Construct the response.
        char *response_message = "Hello, nothing's better than 127.0.0.1";

        int len = snprintf(buf, buf_size,
                           "HTTP/1.1 200 OK\r\nContent-Length: "
                           "%zu\r\nConnection: close\r\n\r\n%s",
                           strlen(response_message), response_message);

        if (len < 0 || (size_t)len >= buf_size) {
            fprintf(stderr, "Response construction failed\n");
            free(buf);
            close(c);
            continue;
        }

        // TCP isn't obliged to sent all the bytes at once, data can be
        // segmented as it likes.
        size_t total_sent = 0, response_len = (size_t)len;
        while (total_sent < response_len) {
            ssize_t bytes_sent = send(c, buf + total_sent,
                                      response_len - total_sent, MSG_NOSIGNAL);

            if (bytes_sent < 0) {
                if (errno == EINTR)
                    continue;
                perror("send");
                break;
            } else if (bytes_sent == 0) {
                fprintf(stderr, "[ERROR] Connection closed by Peer\n");
                break;
            }
            total_sent += (size_t)bytes_sent;
        }
        free(buf);
        close(c);
    }

    close(s);
    printf("Bye\n");
    return 0;
}
