// Sequential Server
// One connection accepted at a time

# include <stdio.h>
# include <stdint.h>
# include <stdlib.h>
# include <string.h>
# include <sys/socket.h>
# include <sys/types.h>
# include <unistd.h>

# include "utils.h"

// define the states for the server
typedef enum {WAIT_FOR_MSG, IN_MSG} Processing_State;

void serve_connection(int sockfd) {
    // This is for the server to respond by a *
    // it shows that the connection has been acknowledged by the server and acts
    // as a green light signalling client to procees with sending data
    if(send(sockfd, "*", 1, 0) < 1) {
        perror_die("send");
    }

    Processing_State state = WAIT_FOR_MSG;

    while(1) {
        uint8_t buf[1024];
        int len = recv(sockfd, buf, sizeof buf, 0);
        if(len < 0) {
            perror_die("recv");
        } else if(len == 0) {
            break;
        }

        for(int i = 0; i < len; i++) {
            switch(state) {
                case WAIT_FOR_MSG:
                    if(buf[i] == '^') {
                        state = IN_MSG;
                    }
                    break;
                case IN_MSG:
                    if(buf[i] == '$') {
                        state = WAIT_FOR_MSG;
                    } else {
                        buf[i] += 1;
                        if(send(sockfd, &buf[i], 1, 0) < 1) {
                            perror_die("send error");
                            close(sockfd);
                            return;
                        }
                    }
                break;
            }
        }
    }
    close(sockfd);
}

int main(int argc, char** argv) {
    setvbuf(stdout, NULL, _IONBF, 0);

    int port = 14400;
    if(argc >= 2) {
        port = atoi(argv[1]);
    }
    printf("Server started on port %d\n", port);

    int sockfd = listen_inet_socket(port);

    while(1) {
        struct sockaddr_in peer_addr;
        socklen_t peer_addr_len = sizeof(peer_addr);

        int new_sock_fd =
            accept(sockfd, (struct sockaddr*)& peer_addr, &peer_addr_len);

        if(new_sock_fd < 0) {
            perror_die("error in accept");
        }

        report_peer_connected(&peer_addr, peer_addr_len);
        serve_connection(new_sock_fd);
        printf("peer done\n");
    }

    return 0;
}
