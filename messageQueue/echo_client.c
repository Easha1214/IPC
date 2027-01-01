#include <errno.h>
#include <fcntl.h>
#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REQUEST_QUEUE "/echo_request"
#define RESPONSE_QUEUE "/echo_response"
#define MSG_SIZE 512

int main(void)
{
    mqd_t request_fd;
    mqd_t response_fd;
    char buffer[MSG_SIZE];

    request_fd = mq_open(REQUEST_QUEUE, O_WRONLY);
    if (request_fd == (mqd_t)-1) {
        perror("Could not open request queue; start the server first");
        exit(EXIT_FAILURE);
    }

    response_fd = mq_open(RESPONSE_QUEUE, O_RDONLY);
    if (response_fd == (mqd_t)-1) {
        perror("Could not open response queue; start the server first");
        mq_close(request_fd);
        exit(EXIT_FAILURE);
    }

    printf("Enter a message: ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        mq_close(request_fd);
        mq_close(response_fd);
        exit(EXIT_FAILURE);
    }

    buffer[strcspn(buffer, "\r\n")] = '\0';

    if (mq_send(request_fd, buffer, strlen(buffer) + 1, 0) == -1) {
        perror("mq_send");
        mq_close(request_fd);
        mq_close(response_fd);
        exit(EXIT_FAILURE);
    }

    memset(buffer, 0, sizeof(buffer));
    if (mq_receive(response_fd, buffer, sizeof(buffer), NULL) == -1) {
        perror("mq_receive");
        mq_close(request_fd);
        mq_close(response_fd);
        exit(EXIT_FAILURE);
    }

    printf("Echo received: %s\n", buffer);

    mq_close(request_fd);
    mq_close(response_fd);
    return EXIT_SUCCESS;
}
