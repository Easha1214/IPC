#include <errno.h>
#include <fcntl.h>
#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define REQUEST_QUEUE "/echo_request"
#define RESPONSE_QUEUE "/echo_response"
#define MSG_SIZE 512
#define MAX_MSG 10

int main(void)
{
    struct mq_attr attr;
    mqd_t request_fd;
    mqd_t response_fd;
    char buffer[MSG_SIZE];

    attr.mq_flags = 0;
    attr.mq_maxmsg = MAX_MSG;
    attr.mq_msgsize = MSG_SIZE;
    attr.mq_curmsgs = 0;

    mq_unlink(REQUEST_QUEUE);
    mq_unlink(RESPONSE_QUEUE);

    request_fd = mq_open(REQUEST_QUEUE,
                         O_RDONLY | O_CREAT,
                         0660,
                         &attr);
    if (request_fd == (mqd_t)-1) {
        perror("Could not create request queue");
        exit(EXIT_FAILURE);
    }

    response_fd = mq_open(RESPONSE_QUEUE,
                          O_WRONLY | O_CREAT,
                          0660,
                          &attr);
    if (response_fd == (mqd_t)-1) {
        perror("Could not create response queue");
        mq_close(request_fd);
        mq_unlink(REQUEST_QUEUE);
        exit(EXIT_FAILURE);
    }

    printf("Echo server started. Waiting for messages...\n");

    while (1) {
        ssize_t received = mq_receive(request_fd, buffer, sizeof(buffer), NULL);

        if (received == -1) {
            perror("mq_receive");
            break;
        }

        printf("Request received: %.*s\n", (int)received, buffer);

        if (mq_send(response_fd, buffer, (size_t)received, 0) == -1) {
            perror("mq_send response");
            break;
        }

        if (received == 5 && strncmp(buffer, "exit", 4) == 0)
            break;
    }

    mq_close(request_fd);
    mq_close(response_fd);
    mq_unlink(REQUEST_QUEUE);
    mq_unlink(RESPONSE_QUEUE);

    return EXIT_SUCCESS;
}
